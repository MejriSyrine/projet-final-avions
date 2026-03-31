

#define NMAX 50

struct compagnie {
    char nom[NMAX];
    char acronym[3];

};
struct avion {
    char id[10];
    int carburant;
    int consommation;
    char heure_decollage[6];
    struct compagnie * compagnie ;
    };

struct noeud
{
    struct avion * cle  ;
    struct noeud * suivant ;
};
struct liste
{
    struct noeud * premier ;
    struct noeud * dernier ;
};
unsigned recherche_av1 (struct liste,char []);
struct avion * saisir_avion(struct liste);
struct liste * creer_liste(void);
unsigned liste_vide (struct liste  *);
int taille_av(struct liste * );
int verifier_identifiant_unique(struct liste * ,char [] );
void CREATION(struct liste*);
struct avion  * recherche_av(struct liste * , char [] );
struct avion  * recherche_av_comp(struct liste * , char  []);
struct avion  * recherche_av_heure(struct liste *  , char [] );
void inserer_tete_av(struct liste * ,struct avion * );
void inserer_queue_av(struct liste * , struct avion *);
void inserer_pos_av(struct liste ** , struct avion *  );
void supprimer_tete_av ( struct liste * );
void supprimer_queue_av(struct liste *  );
void suppression_pos_av (struct liste *);
void suppression_av_donne(struct liste *  , char [] );
void suppression_av_donne_comp(struct liste *  , char []);
void modifier_identifiant(struct liste *l , char[], char []);
void modifier_compagnie(struct liste *,char [], char [], char[] );
void afficher_info_avion(struct liste* , char [] );
void afficher_info_liste(struct liste * );
void echanger(struct avion *, struct avion *); 
int verifier_identifiant(char []);
unsigned identi(struct liste *, const char []);
void afficher_avion(struct avion *);
void trier_avions(struct noeud **);
void afficher_avions_apres_tri(struct liste *);
void enregistrement(struct liste *, char []);
void chargement(struct liste *, char []);
void afficher_menu_maj();
void afficher_menu_ajouter();
void afficher_menu_suppression();
void afficher_menu_modification();
void afficher_menu_recherche_affichage_tri();
void trier_par_consommation_decroissante(struct liste **) ;
void enregistrer_liste(struct liste * , char [] );
void afficher_menu_maj(void);
void afficher_menu_ajouter(void);
void afficher_menu_suppression(void);
void afficher_menu_modification(void);
void afficher_menu_recherche_affichage_tri(void);
unsigned verifier_format_heure(char []);
