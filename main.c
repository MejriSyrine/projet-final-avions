#include <stdio.h>
#include <stdlib.h>
#include "projet.h"
#include <string.h>
void main() {
    struct noeud * tmp ;
    struct avion  *a;
    struct liste *l = creer_liste();
    char fich [100];
    int choix;
    do {
        printf("\n------ MENU G�N�RAL ------\n");
        printf("1. Cr�ation du r�pertoire Avion\n");
        printf("2. Mise � jour des Avions\n");
        printf("3. Recherche et affichage et Tri \n");
        printf("4. Enregistrement et chargement dans un fichier\n");
        printf("0. Quitter\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                CREATION(l);
                break;
            case 2:
                afficher_menu_maj();
                scanf("%d", &choix);
                switch (choix) {
                    case 1:
                        afficher_menu_ajouter();
                        scanf("%d", &choix);
                        switch(choix){
                            case 1 :
                                a=saisir_avion(*l);
                                inserer_tete_av(l,a);
                                afficher_info_liste(l);
                                break;
                            case 2:
                                a=saisir_avion(*l);
                                inserer_queue_av(l,a);
                                afficher_info_liste(l);
                                break;
                            case 3:
                                a=saisir_avion(*l);
                                inserer_pos_av(&l,a);
                                printf("-----------\n l'ajout est effectu� avec succ� dans la position que vous avez demandez  !-----------------");
                                afficher_info_liste(l);
                                break;
                            case 4:
                                printf("\nRetour au menu g�n�ral\n");
                                break;
                            default:
                                printf("\nChoix invalide !\n");
                                break;
                        }
                        break;
                    case 2:
                        afficher_menu_suppression();
                        scanf("%d",&choix);
                        switch (choix){
                            case 1:
                                supprimer_tete_av(l);
                                printf("\n la suppression en tete est effectu�e avec sucess� !");
                                afficher_info_liste(l);
                                break;
                            case 2:
                                supprimer_queue_av(l);
                                printf("\n la suppression qu queue est effectu�e avec sucess� !");
                                afficher_info_liste(l);
                                break;
                            case 3:
                                suppression_pos_av(l);
                                afficher_info_liste(l);

                                break;
                            case 4:
                                {
                                    char id_asupprimer[7];
                                    do {
                                    printf("Entrez l'ID de l'avion � supprimer : ");
                                    scanf("%s", id_asupprimer);
                                    }while(! verifier_identifiant(id_asupprimer));

                                    suppression_av_donne(l,id_asupprimer);
                                    afficher_info_liste(l);
                                    break;
                                }
                            case 5:
                                {
                                    char comp_asupprimer[10];
                                    do {
                                    printf("Entrez le nom de la compagnie de l'avion � supprimer : ");
                                    scanf("%6s", comp_asupprimer);
                                    }while(strlen(comp_asupprimer)!=6);
                                    suppression_av_donne_comp(l,comp_asupprimer);
                                    afficher_info_liste(l);
                                    break;
                                }
                            case 6:
                                printf("\nRetour au menu g�n�ral\n");
                                break;
                            default:
                                printf("\nChoix invalide !\n");
                                break;
                        }
                        break;
                    case 3:
                        afficher_menu_modification();
                        scanf("%d",&choix);
                        switch(choix) {
                            case 1:
                                {
                                char previd[10], newid[10];
                                do {
                                    do{
                                        printf("Entrez l'ancien identifiant de l'avion : ");
                                        scanf("%s", previd);
                                        }
                                        while(!(identi(l,previd)));

                                        printf("Entrez le nouvel identifiant : ");
                                        scanf("%s", newid);
                                       // if (strncmp(newid, previd, 3) == 0) {
                                      //  printf("Entrez le nouvel identifiant avec le meme acronyme :\n");


                                    }while(  !verifier_identifiant(newid));
                                    modifier_identifiant(l, previd, newid);
                                    afficher_info_liste(l);
                                    break;
                                    }

                            case 2:
                                {


                                char prevnom[7], new_nom[7],new_acronym[4];
                                do {
                                printf("Entrez l'ancien nom de l'avion : ");
                                scanf("%6s", prevnom);
                                printf("Entrez le nouvel nom : ");
                                scanf("%6s", new_nom);
                                printf("Entrez le nouvel acronym : ");
                                scanf("%3s", new_acronym);
                                }while(strlen(prevnom)!=6 || strlen(new_nom)!=6 || strlen(new_acronym)!=3);
                                modifier_compagnie(l,prevnom, new_nom,new_acronym);
                                afficher_info_liste(l);
                                break;
                                }
                            case 3:
                                printf("\nRetour au menu g�n�ral\n");
                                break;
                            default:
                                printf("\nChoix invalide !\n");
                                break;
                        }
                        break;
                    case 4:
                        printf("\nRetour au menu g�n�ral\n");
                        break;
                    default:
                        printf("\nChoix invalide !\n");
                        break;
                }
                break;
            case 3:
                afficher_menu_recherche_affichage_tri();
                scanf("%d", &choix);
                switch (choix) {
                    case 1:
                        afficher_info_liste(l);
                        break;
                    case 2:
                        {
                        char id_rechercher[10];
                        do
                        {
                           printf("donner l'identifiant de l'avion que vous etes en train de chercher  :");
                          scanf("%s",id_rechercher);
                        }
                        while(! verifier_identifiant(id_rechercher));
                        struct avion * a ;
                        a=recherche_av(l,id_rechercher);
                        afficher_avion(a);
                        break;
                        }
                    case 3:
                        {
                        char nom_rechercher[10];
                        do {
                        printf("donner le nom de la compagnie de l'avion que vous etes en train de chercher  :");
                        scanf("%6s",nom_rechercher);
                        }while(strlen(nom_rechercher)!=6);
                        struct avion* a=malloc(sizeof(struct avion));
                        a=recherche_av_comp(l,nom_rechercher);
                        afficher_avion(a);
                        break;
                        }
                    case 4:
                        {

                        char av_heure_rechercher[10];
                        do {
                        printf("donner heure de l'avion que vous etes en train de chercher  :");
                        scanf("%s",av_heure_rechercher);
                        }while(!verifier_format_heure(av_heure_rechercher));
                        struct avion * a ;
                        a=recherche_av_heure(l,av_heure_rechercher);
                        afficher_avion(a);
                        break;
                        }
                    case 5:
                        trier_avions(&l->premier);
                        afficher_avions_apres_tri(l);
                        break;
                    case 6:
                        printf("\nRetour au menu g�n�ral\n");
                        break;
                    default:
                        printf("\nChoix invalide !\n");
                        break;
                }
                break;
            case 4:
                printf("\n--- Enregistrement et chargement dans un fichier ---\n");
                printf("1. Enregistrer le contenu de la liste dans un fichier\n");
                printf("2. Charger le contenu de la liste dans un fichier\n");
                printf("3. Retour au menu g�n�ral\n");
                printf("Entrez votre choix : ");
                scanf("%d", &choix);
                switch(choix) {
                    case 1:
                        printf("Dansquel fichier voullez vous enregistrer ? \n");
                        scanf("%s",fich);
                        enregistrement(l,fich);
                        break;
                    case 2:
                        printf("Veuillez saisir le fichier de lequel vous voullez charger le contenu de la liste :\n");
                        scanf("%s",fich);
                        chargement(l,fich);
                        printf("chargement effectue avec succees !\n");
                        break;
                    case 3:
                        printf("\nRetour au menu g�n�ral\n");
                        break;
                    default:
                        printf("\nChoix invalide !\n");
                        break;
                }
                break;
            case 0:
            printf("*******************************************");
            printf("\n    Exiting the program. Goodbye!\n");
            printf("*******************************************");
                break;
            default:
                printf("\nChoix invalide ! Veuillez entrer une option valide.\n");
                break;
        }
    } while (choix != 0);
}
