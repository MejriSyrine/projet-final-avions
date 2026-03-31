#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include"projet.h"
#include <string.h>
#include <ctype.h>
int est_alpha(const char chaine[])
 {
    int i = 0;
    while (chaine[i])
    {
        if (!isalpha(chaine[i]))
        {
            return 0;
        }
        i++;
    }
    return 1;
};

unsigned recherche_av1(struct liste l ,char id[6])
{
    struct noeud*tmp=l.premier;
    if (l.premier==NULL)
        return 0;
    while(tmp!=NULL && strcmp(tmp->cle->id,id)!=0)
    {
        tmp=tmp->suivant;
    }
    return (tmp!=NULL);
}

struct avion * saisir_avion(struct liste l)
{
    struct avion *a =malloc(sizeof(struct avion));
    struct compagnie * c =a->compagnie=(struct compagnie *)malloc(sizeof(struct compagnie ));
    a->compagnie->nom[10];



   // do {
         printf("Taper le nom de votre compagnie : ");
        scanf("%s", c->nom);
     //   }while(strlen(c->nom)!=6 //|| !est_alpha(c->nom));



    do {
        printf("Donnez l'acronyme de votre compagnie (3 caractères) : ");
        scanf("%3s", c->acronym);
    } while (strlen(c->acronym) != 3 || !est_alpha(c->acronym));

    a->compagnie = c;


    int n;
    do {
    do {
        printf("Donnez le numéro de vol de votre avion (3 chiffres) : ");
        scanf("%d", &n);
    } while (n < 0 || n > 999  );

    strcpy(a->id, a->compagnie->acronym);
    char num_vol[4];
    sprintf(num_vol, "%03d", n);
    strcat(a->id, num_vol);
    if (recherche_av(&l, a->id) != NULL) {
        printf("Cet identifiant existe déjà. Veuillez en choisir un autre.\n");
    }
    } while ((recherche_av(&l,a->id)!=NULL)) ;
    do {
        printf("Tapez le niveau de carburant : ");
        scanf("%d", &a->carburant);
    } while (a->carburant < 0);

    do {
        printf("Tapez la consommation de carburant par minute : ");
        scanf("%d", &a->consommation);
    } while (a->consommation < 0);

    char heure_decollage[6];
    do {
        printf("Heure de décollage prévue (format HH:MM) : ");
        scanf("%5s", heure_decollage);
    } while (!verifier_format_heure(heure_decollage));
    strcpy(a->heure_decollage, heure_decollage);



    return  a;
}


struct liste * creer_liste()
{
    struct liste *l =(struct liste*)malloc(sizeof(struct liste ));
    l->premier = NULL;
    l->dernier = NULL;
    return l;
}


unsigned liste_vide(struct liste *l)
{
    return (l->premier == NULL);
}

int taille_av(struct liste * l )
{
     int  taille=0;
     printf("%d",l->premier==NULL);
     struct noeud *tmp=l->premier ;
     while (tmp!=NULL)
        {
            taille++;
            tmp=tmp->suivant ;
        }
     return taille ;
}
struct avion  * recherche_av(struct liste * l, char idav [])
{
    struct noeud * tmp=l->premier;
    while (tmp)
    {
        if(strcmp(tmp->cle->id,idav)==0)
        {
            return tmp->cle;
        }
        tmp=tmp->suivant ;
    }
    return NULL;
}
struct avion  * recherche_av_heure(struct liste *  l, char heure_decollage [] )
{
    struct noeud * tmp=l->premier;
    while (tmp)
    {
        if(strcmp(tmp->cle->heure_decollage,heure_decollage)==0)
        {
            return tmp->cle;
        }
        tmp=tmp->suivant ;
    }
    return NULL;
}
struct avion  * recherche_av_comp(struct liste *  l, char nom [] )
{
    struct noeud * tmp=l->premier;
    while (tmp)
    {
        if(strcmp(tmp->cle->compagnie->nom,nom)==0)
        {
            return tmp->cle;
        }
        tmp=tmp->suivant ;
    }
    return NULL;
}
void inserer_tete_av(struct liste *l, struct avion *av) {

    struct noeud *newel = malloc(sizeof(struct noeud));

    newel->cle = av;
    newel->suivant = l->premier;
    l->premier = newel;

    if (l->dernier == NULL)
    {
        l->dernier = newel;
    }
}


void inserer_queue_av(struct liste *l, struct avion *av) {

    struct noeud *newel = malloc(sizeof(struct noeud));
    newel->cle = av;
    newel->suivant = NULL;

    if ((l)->premier == NULL)
    {
        (l)->premier = newel;
        (l)->dernier = newel;
    }
    else
    {
        (l)->dernier->suivant = newel;
        (l)->dernier = newel;
    }

}
void inserer_pos_av(struct liste **l, struct avion *av) {

    if (recherche_av(*l, av->id) != NULL)
    {
        printf("L'avion avec l'identifiant %s existe déjà dans la liste.\n", av->id);
        return;
    }

    int pos = 0;
    int x;
    do {
        printf("donner la position désirée : ");
        scanf("%d", &x);
    } while (x < 1 || x > taille_av(*l) + 1);

    if (x == 1)
    {
        inserer_tete_av(*l, av);
        return;
    }

    struct noeud *tmp = (*l)->premier;
    pos++;

    while (pos != x - 1)
    {
        tmp = tmp->suivant;
        pos++;
    }

    struct noeud *newel = (struct noeud *)malloc(sizeof(struct noeud));
    if (newel == NULL)
    {
        printf("Erreur d'allocation de mémoire.\n");
        exit(EXIT_FAILURE);
    }
    newel->cle = av;
    newel->suivant = tmp->suivant;
    tmp->suivant = newel;
}




void supprimer_tete_av ( struct liste * l)
{
    assert(!(liste_vide(l)));
    struct noeud *asupprimer=(l)->premier ;
    (l)->premier=(l)->premier->suivant ;
    if (asupprimer==(l)->dernier )
        (l)->dernier=NULL;
    free(asupprimer);
}

void supprimer_queue_av(struct liste *  l)
{
    assert(!(liste_vide(l)));
     if (l->premier == l->dernier)
    {
        free(l->premier);
        l->premier = NULL;
        l->dernier = NULL;
        return;
    }
    struct noeud *asupprimer=(l)->dernier ;
    struct noeud  * tmp=(l)->premier;
    while (tmp->suivant !=(l)->dernier )
        tmp=tmp->suivant;
    (l)->dernier=tmp;
    free(asupprimer);
    tmp->suivant=NULL;
}
void suppression_pos_av (struct liste * l)
{
    assert(!liste_vide(l));
    int pos=0;
    int x;
    printf("donner la position   desirer " );
    scanf("%d",&x);
    while (x==1 || x==taille_av(l))
    {
        printf("donner la position   desirer " );
        scanf("%d",&x);
    }
    struct noeud * tmp=(l)->premier ;
    pos++;
    while (pos!=x-1)
    {
        tmp=tmp->suivant ;
        pos++;
    }
    struct noeud * asupprimer=tmp->suivant ;
    tmp->suivant=tmp->suivant ->suivant ;
    free(asupprimer);

}
void suppression_av_donne(struct liste * l , char idav[])
{
    assert(!(liste_vide(l)));
    struct noeud * tmp =(l)->premier;
    if(strcmp(tmp->cle->id,idav)==0)

    {
        printf("%s",l->premier->cle->id);
        supprimer_tete_av (l);
        return ;

    }
    while ( tmp->suivant!=NULL && strcmp(tmp->suivant ->cle->id,idav)!=0)
    {
        tmp=tmp->suivant  ;
    }
     if (tmp->suivant == NULL)
    {
        printf("L'avion avec l'identifiant %s n'existe pas dans la liste.\n", idav);
        return;
    }
    struct noeud * asupprimer=tmp->suivant ;
    tmp->suivant=tmp->suivant ->suivant ;
    free(asupprimer->cle);
    free(asupprimer);


}
void suppression_av_donne_comp(struct liste *l, char nom [])
{
    struct noeud *tmp = (l)->premier;
    if (strcmp(tmp->cle->compagnie->nom, nom) == 0)
    {
        supprimer_tete_av(l);
        return ;
    }
    while (tmp->suivant!=NULL && strcmp(tmp->suivant->cle->compagnie->nom,nom) != 0)
    {
        tmp = tmp->suivant;
    }
    if (tmp->suivant == NULL) {
        printf("Aucun avion de la compagnie %s n'existe pas dans la liste.\n", nom);
        return;
    }
    struct noeud *asupprimer = tmp->suivant;
    tmp->suivant = tmp->suivant->suivant;
    free(asupprimer->cle->compagnie);
    free(asupprimer->cle);
    free(asupprimer);
}
unsigned identi(struct liste * l , const char ch[] )
{
    struct noeud *tmp = l->premier;

    while (tmp != NULL) {
        if (strcmp(tmp->cle->id,ch) == 0) {
            return 1;
        }
        tmp = tmp->suivant;
    }

    return 0;
}
void modifier_identifiant(struct liste *l, char previd[], char newid[]) {
    struct noeud *tmp = l->premier;
    while (tmp != NULL) {
        if (strcmp(tmp->cle->id, previd) == 0) {
            strcpy(tmp->cle->id, newid);
            printf("L'identifiant de l'avion a été modifié avec succès.\n");
            break;
        }
        tmp = tmp->suivant;
    }
}


void modifier_compagnie(struct liste * l,char ancien_nom [], char nouveau_nom_compagnie [], char nouveau_acronyme[])
 {
    struct noeud * tmp=l->premier ;
    int trouve = 0;


    while (tmp != NULL && !trouve) {
        if (strcmp(tmp->cle->compagnie->nom, ancien_nom ) == 0) {
            for (int i = 0; i < 3 ; ++i) {
        tmp->cle->id[i] = nouveau_acronyme[i];
    }
            strcpy(tmp->cle->compagnie->nom,  nouveau_nom_compagnie);
            strcpy(tmp->cle->compagnie->acronym, nouveau_acronyme);

            printf("Le nom de la compagnie ainsi que son acronyme ont éte modifier avec succes .\n");
            trouve = 1;
            break;
        }
        tmp = tmp->suivant;
    }

    if (!trouve)
    {
        printf("Aucun avion trouvé avec le nom de la compagnie  %s.\n", ancien_nom);
    }
}

void afficher_info_avion(struct liste* l, char identifiant [])
{
    struct noeud* tmp =(l)->premier;

    while (tmp != NULL) {
        if (strcmp(tmp->cle->id, identifiant) == 0) {
            printf("----->Informations de l'avion %s :\n", identifiant);
            printf("----->Carburant : %d\n", tmp->cle->carburant);
            printf("----->Consommation : %d\n", tmp->cle->consommation);
            printf("----->Heure de d�collage pr�vue : %s\n", tmp->cle->heure_decollage);
            printf("----->Compagnie de rattachement : %s\n", tmp->cle->compagnie->nom);
            return;
        }
        tmp = tmp->suivant;
    }

    printf("Malheureusement ! :( ;Aucun avion trouvé avec l'identifiant %s.\n", identifiant);
}
void afficher_info_liste(struct liste * l) {

    struct noeud* courant = l->premier;
    printf("\n----------<<affichage des avions>>---------  : :");
    while (courant != NULL) {
        printf("----->Identifiant : %s\n", courant->cle->id);
        printf("----->Carburant : %d\n", courant->cle->carburant);
        printf("----->Consommation : %d\n", courant->cle->consommation);
        printf("----->Heure de d écollage prévue : %s\n", courant->cle->heure_decollage);
        printf("----->Compagnie de rattachement : %s\n", courant->cle->compagnie->nom);
        printf("---------------------------------------\n");
        courant = courant->suivant;
    }
}
int verifier_identifiant_unique(struct liste *liste, char identifiant[]) {
    struct noeud *courant = liste->premier;
    while (courant != NULL) {
        if (strcmp(courant->cle->id, identifiant) == 0) {
            return 0;
        }
        courant = courant->suivant;
    }
    return 1;
}
int verifier_identifiant(char identifiant[]) {
    int i;


    if (strlen(identifiant) != 6) {
        return 0;
    }


    for (i = 0; i < 3; i++) {
        if (!isalpha(identifiant[i])) {
            return 0;
        }
    }
    for (i = 3; i < 6; i++)
        {
        if (!isdigit(identifiant[i])) {
            return 0;
        }
        }

    return 1;
}
unsigned verifier_format_heure(char heure[])
{
    if (strlen(heure) != 5 || heure[2] != ':')
    {
        return 0;
    }
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (heure[i] < '0' || heure[i] > '9') {
            return 0;
        }
    }
    int heures = ((heure[0] - '0')) * 10 + (heure[1] - '0');
    int minutes = (heure[3] - '0') * 10 + (heure[4] - '0');
    if (heures < 0 || heures > 23 || minutes < 0 || minutes > 59) {
        return 0;
    }

    return 1;
}


struct avion* creer_av(struct liste l) {
    struct avion *av = malloc(sizeof(struct avion));
    av->compagnie = malloc(sizeof(struct compagnie));

     do {
        printf("Donnez le nom de la compagnie (6 caractères) : ");
        scanf("%s", av->compagnie->nom);
    } while (strlen(av->compagnie->nom) != 6);

    do {
        printf("Donnez l'acronyme (3 caractères) : ");
        scanf("%s", av->compagnie->acronym);
    } while (strlen(av->compagnie->acronym) != 3);
    do {
        printf("Niveau de carburant : ");
        scanf("%d", &av->carburant);
    } while (av->carburant < 0);

    do {
        printf("Consommation de carburant par minute : ");
        scanf("%d", &av->consommation);
    } while (av->consommation < 0);

    char heure_decollage[6];
    do {
        printf("Heure de décollage prévue (format HH:MM) : ");
        scanf("%5s", heure_decollage);
    } while (!verifier_format_heure(heure_decollage));
    strcpy(av->heure_decollage, heure_decollage);

    do {
        int n;
        printf("Numéro de vol (3 chiffres) : ");
        scanf("%d", &n);
        sprintf(av->id, "%s%03d", av->compagnie->acronym, n);
    } while (strlen(av->id) != 6 || !verifier_identifiant_unique(&l, av->id));

    return av;
}

void CREATION(struct liste *l) {
    int choix1;
    do {
        struct avion *av = creer_av(*l);
        printf("%d",taille_av(l));
        if (taille_av(l)==0)
            {
                struct noeud * el=(struct noeud *)malloc(sizeof(struct noeud ));
            el->cle=av;
            el->suivant=NULL;
            (l)->dernier=el;
            (l)->premier=el ;
            afficher_info_liste(l);
            }


            else
            {
            inserer_pos_av(&l, av);
            afficher_info_liste(l);}


            printf("Voulez-vous ajouter un autre avion  , 0 pour Non , 1 pour Oui ? (O/N) : ");
            scanf(" %d", &choix1);
    } while (choix1==1 );
}


struct noeud* diviser(struct noeud *liste) {
    struct noeud *lent = liste;
    struct noeud *rapide = liste->suivant;

    while (rapide != NULL && rapide->suivant != NULL) {
        lent = lent->suivant;
        rapide = rapide->suivant->suivant;
    }

    struct noeud *milieu = lent->suivant;
    lent->suivant = NULL;
    return milieu;
}
struct noeud* fusion(struct noeud *gauche, struct noeud *droite) {
    if (gauche == NULL)
        return droite;
    if (droite == NULL)
        return gauche;

    if (gauche->cle->consommation >= droite->cle->consommation) {
        gauche->suivant = fusion(gauche->suivant, droite);
        return gauche;
    } else {
        droite->suivant = fusion(gauche, droite->suivant);
        return droite;
    }
}

void trier_avions(struct noeud **head) {
    if (*head == NULL || (*head)->suivant == NULL)
        return;

    struct noeud *gauche = *head;
    struct noeud *droite = diviser(*head);

    trier_avions(&gauche);
    trier_avions(&droite);

    *head = fusion(gauche, droite);
}

void afficher_avions_apres_tri(struct liste  * l) {
    struct noeud * tmp=l->premier ;
    printf("Liste des avions triés par consommation de carburant (décroissant) :\n");
    while (tmp != NULL) {
        printf("Avion ID: %s, Carburant: %d, Consommation: %d, Heure de décollage: %s, Compagnie: %s\n",
               tmp->cle->id, tmp->cle->carburant, tmp->cle->consommation, tmp->cle->heure_decollage,
               tmp->cle->compagnie->acronym);
        tmp = tmp->suivant;
    }
}


void afficher_menu_maj() {
    printf("\n--- MENU MAJ ---\n");
    printf("1. Ajouter un nouvel avion\n");
    printf("2. Supprimer un avion\n");
    printf("3. Modifier les donn�es d'un avion\n");
    printf("4. Retour Menu g�n�ral\n");
    printf("Entrez votre choix : ");
}


void afficher_menu_ajouter() {
    printf("\n--- Menu Ajouter ---\n");
    printf("1. Ajout en t�te\n");
    printf("2. Ajout en queue\n");
    printf("3. Ajout dans une position\n");
    printf("4. Retour au menu MAJ\n");
    printf("Entrez votre choix : ");
}


void afficher_menu_suppression() {
    printf("\n--- Menu Suppression ---\n");
    printf("1. Suppression en t�te\n");
    printf("2. Suppression en queue\n");
    printf("3. Suppression � partir d'une position\n");
    printf("4. Suppression d'un avion donn�\n");
    printf("5. Suppression des avions d'une compagnie donn�e\n");
    printf("6. Retour au menu MAJ\n");
    printf("Entrez votre choix : ");
}

void afficher_menu_modification() {
    printf("\n--- Menu Modification ---\n");
    printf("1. Identifiant\n");
    printf("2. Compagnie\n");
    printf("3. Retour au menu MAJ\n");
    printf("Entrez votre choix : ");
}

void  afficher_menu_recherche_affichage_tri(){
    printf("\n--- Menu Recherche et affichage ---\n");
    printf("1. Contenu de la liste des avions\n");
    printf("2. Recherche par identifiant avion\n");
    printf("3. Recherche par compagnie\n");
    printf("4. Recherche par heure de d�collage\n");
    printf("5. Tri 1\n");
    printf("6. Retour au menu g�n�ral\n");
    printf("Entrez votre choix : ");

}
void afficher_avion(struct avion *a) {
    printf("---------------------------Informations de l'avion :--------------------\n");
    printf("---->Compagnie : %s\n", a->compagnie->acronym);
    printf("---->Carburant : %d\n", a->carburant);
    printf("---->Consommation de carburant par minute : %d\n", a->consommation);
    printf("---->Heure de décollage prévue : %s\n", a->heure_decollage);
    printf("---->Identifiant de l'avion : %s\n", a->id);
}

void chargement(struct liste *l1,char fich[]) {
    FILE *fichier = fopen(fich, "r");
    if (fichier == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", fich);
        return;
    }
    char id[7];
    int carburant;
    int consommation;
    char heure_decollage[5];
    char nom_compagnie[17];
    char acronyme[4];

    while (fscanf(fichier, "Identifiant: %6s\t Niveau de carburant: %d\t Consommation de carburant: %u\t Heure de décollage: %5s\t Nom de compagnie: %16s\t Acronyme de compagnie: %3s\n",
                  id, &carburant, &consommation, heure_decollage, nom_compagnie, acronyme)!=EOF) {
        struct avion* nouvel_avion= (struct avion*)malloc(sizeof(struct avion));
        if (nouvel_avion == NULL)
        {
            fprintf(stderr, "Erreur d'allocation de mémoire\n");
            fclose(fichier);
            return;
        }
        nouvel_avion->compagnie = (struct compagnie*)malloc(sizeof(struct compagnie));
        if (nouvel_avion->compagnie == NULL)
        {
            fprintf(stderr, "Erreur d'allocation de mémoire pour la compagnie\n");
            fclose(fichier);
            free(nouvel_avion);
            return;
        }
        printf("%d",consommation);
        strcpy(nouvel_avion->id, id);
        nouvel_avion->carburant = carburant;
        nouvel_avion->consommation = consommation;
        strcpy(nouvel_avion->heure_decollage, heure_decollage);
        strcpy(nouvel_avion->compagnie->nom, nom_compagnie);
        strncpy(nouvel_avion->compagnie->acronym, id, 3);
        nouvel_avion->compagnie->acronym[3] = '\0';

        inserer_queue_av(l1,nouvel_avion);
        afficher_info_liste(l1);
    }
    fclose(fichier);
}

void enregistrement(struct liste *ll,char fich[]) {
    FILE *fichier = fopen(fich, "w");
    if (fichier == NULL) {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }
    struct noeud * tmp=ll->premier;
    while (tmp != NULL) {
        fprintf(fichier, "Identifiant: %s\t", tmp->cle->id);
        fprintf(fichier, "Niveau de carburant: %d\t", tmp->cle->carburant);
        fprintf(fichier, "Consommation de carburant: %d\t", tmp->cle->consommation);
        fprintf(fichier, "Heure de décollage: %s\t", tmp->cle->heure_decollage);
        fprintf(fichier, "Nom de compagnie: %s\t", tmp->cle->compagnie->nom);
        fprintf(fichier, "Acronyme de compagnie: %s\t", tmp->cle->compagnie->acronym);
        fprintf(fichier,"\n");

        tmp = tmp->suivant;
    }
    fclose(fichier);
    printf("Contenu de la liste enregistré dans le fichier %s.\n", fich);
}
