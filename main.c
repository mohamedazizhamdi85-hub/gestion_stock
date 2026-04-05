#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int verifexpfab(char dateexp[], char datefab[]);
int calcultaille();
//structure
struct infoprod{
    char nom[50];
    char reference[20];
    char datefab[10];
    char dateexp[10];
    float prix;
    int quantite;
};
void remplirlesproduits(struct infoprod *t,int n);
// calculer nombre de /
int calculsla(char ch[]){
    int s=0;
    int i;
    for (i=0;i<strlen(ch);i++){
        if(ch[i]=='/'){
            s++;
        }
    }
    return s;
}
//verification d'une date
int verifdate(char ch[]){

    int x;
    int n1, n2, n3;
    char ch1[3];
    char ch2[3];
    char ch3[5];
    x = calculsla(ch);
    strncpy(ch1,ch,2);
    strncpy(ch2,ch+3,2);
    strncpy(ch3,ch+6,4);
    ch1[2]='\0';
    ch2[2]='\0';
    ch3[4]='\0';
    n1=atoi(ch1);
    n2=atoi(ch2);
    n3=atoi(ch3);

    if(x==2 && (n1>=1 && n1<=31) && (n2>=1 && n2<=12) && (n3>=2026)){
        return 1;
    } else {
        return 0;
    }
}
// verification de reference (chaine alphanumerique)
int verifref(char ch[]){
    int i=0;

    while(i<strlen(ch) &&
         ((ch[i]>='a' && ch[i]<='z') ||
          (ch[i]>='A' && ch[i]<='Z') ||
          (ch[i]>='0' && ch[i]<='9')))
    {
        i++;
    }

    if(i == strlen(ch)){
        return 1;
    }
    else{
        return 0;
    }
}
// verification de nom (chaine alphabetique)
int verifnom(char ch[]){
    int i=0;
    while(i < strlen(ch) && ((ch[i]>= 'A' && ch[i]<='Z')||(ch[i]<='z' && ch[i]>='a'))){
        i++;
    }
    if(i==strlen(ch)){
        return 1;
    }
    else{
        return 0;
    }
}
//ajouter un produit et sauvegarder dans un fichier
void traitement1(){
    FILE *f = fopen("produit.bin", "ab");
    char nom[50];
    char reference[20];
    char datefab[10];
    char dateexp[10];
    float prix;
    int quantite;
    struct infoprod e1;
    printf("\n donner le nom de produit");
    scanf("%s",nom);
    while(verifnom(nom)==0){
        printf("\n redonner le nom de produit");
        scanf("%s",nom);
    }
    printf("\n donner la reference de produit");
    scanf("%s",reference);
    while (verifref(reference)==0){
        printf("\n redonner la reference de produit");
        scanf("%s",reference);
    }
    printf("\n donner la date de validation");
    scanf("%s",datefab);
    while(verifdate(datefab)==0){
        printf("\n redonner la date de validation");
        scanf("%s",datefab);
    }
    printf("\n donner la date dexpiration");
    scanf("%s",dateexp);
    while( verifdate(dateexp)!=1 || verifexpfab(dateexp,datefab)==0){
        printf("\n redonner la date dexpiration");
        scanf("%s",dateexp);
    }
    printf("\n donner le prix de produit");
    scanf("%f",&prix);
    while(prix<=0){
        printf("\n redonner le prix de produit");
        scanf("%f",&prix);
    }
    printf("\n donner la quantite de produit");
    scanf("%d",&quantite);
    while(quantite<=0){
        printf("\n redonner la quantite de produit");
        scanf("%d",&quantite);
    }
    strcpy(e1.nom,nom);
    strcpy(e1.reference,reference);
    strcpy(e1.datefab,datefab);
    strcpy(e1.dateexp,dateexp);
    e1.quantite=quantite;
    e1.prix=prix;
    fwrite(&e1,sizeof(struct infoprod),1,f);
    printf("produit ajout  avec succ s !\n");
    fclose(f);
}
// afficher la liste des produits disponible
void traitement2(){
    int n=calcultaille();
    if(n==0){
        printf("Aucun produit\n");
        return;
    }

    struct infoprod t[n];
    remplirlesproduits(t,n);

    for(int i=0;i<n;i++){
        printf("%s | %s | %.2f | %d\n | %s | %s \n",
        t[i].nom,t[i].reference,t[i].prix,t[i].quantite,t[i].datefab,t[i].dateexp);
    }
}
//remplir tableau des produits d'apres un fichier
void remplirlesproduits(struct infoprod *t,int n){
    int i;
    FILE *f=fopen("produit.bin","rb");
    struct infoprod e1;
    for (i=0;i<n;i++){
        fread(&e1,sizeof(struct infoprod),1,f);
        t[i].prix=e1.prix;
        t[i].quantite=e1.quantite;
        strcpy(t[i].nom,e1.nom);
        strcpy(t[i].datefab,e1.datefab);
        strcpy(t[i].dateexp,e1.dateexp);
    }
    }

//rechercher sur un produit
void traitement3(){
    char ref[20];
    int n=calcultaille();
    struct infoprod t[n];
    remplirlesproduits(t,n);

    printf("Reference: ");
    scanf("%s",ref);
    while(verifref(ref)==0){
        scanf("%s",ref);
        
    }
    int trouve=0;
    for(int i=0;i<n;i++){
        if(strcmp(t[i].reference,ref)==0){
            trouve=1;
            break;
        }
    }

    if(trouve==1) printf("Existe\n");
    else printf("Non existe\n");
}
    /*
    //f=fopen("produit.bin","rb");
    //if(f==NULL){
        //printf("Aucun produit disponible\n");
        //return;
    //}

    printf("Donner la référence du produit à rechercher: ");
    scanf("%s",ref);
    while(verifref(ref)==0){
        printf("Redonner la reference: ");
        scanf("%s",ref);
    }

    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,ref)==0){
            p=1;
            break;
        }
    }*/
    //if(p==1){
        //printf("le produit avec la reference %s est disponible \n",ref);
    //}
    //else{
        //printf("le produit avec la reference %s n'est pas disponible \n"//,ref);
    //}
    //fclose(f);
// modification au niveau prix
void modifierprix(float prix, char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible \n");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            e1.prix=prix;
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
// modification au niveau de nom
void modifiernom(char nom[], char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible \n");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            strcpy(e1.nom,nom);
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
// modification au niveau de reference
void modifierreference(char ref[], char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            strcpy(e1.reference,ref);
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
// modification au niveau date d'expiration
void modifierdateexp(char dateexp[], char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible \n");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            strcpy(e1.dateexp,dateexp);
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
// modification au niveau date de fabrication
void modifierdatefab(char datefab[], char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible \n");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            strcpy(e1.datefab,datefab);
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
// modification au niveau quantite
void modifierquantite(int quantite, char reference[]){
    FILE *f = fopen("produit.bin", "rb+");
    if(f==NULL){
        printf("aucun produit disponible \n");
        return;}
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        if(strcmp(e1.reference,reference)==0){
            e1.quantite=quantite;
            fseek(f,-sizeof(struct infoprod),SEEK_CUR);
            fwrite(&e1,sizeof(struct infoprod),1,f);
            break;
        }
    }
    fclose(f);
}
//verifier si la date d'expiration est apres la date de fabrication
int verifexpfab(char dateexp[], char datefab[]){
    char annee1[5], annee2[5];
    char mois1[3], mois2[3];
    char jour1[3], jour2[3];
    int annee11, annee22, mois11, mois22, jour11, jour22;

    strncpy(jour1,datefab,2);
    strncpy(mois1,datefab+3,2);
    strncpy(annee1,datefab+6,4);

    strncpy(jour2,dateexp,2);
    strncpy(mois2,dateexp+3,2);
    strncpy(annee2,dateexp+6,4);

    jour1[2]='\0'; mois1[2]='\0'; annee1[4]='\0';
    jour2[2]='\0'; mois2[2]='\0'; annee2[4]='\0';

    jour11=atoi(jour1); jour22=atoi(jour2);
    mois11=atoi(mois1); mois22=atoi(mois2);
    annee11=atoi(annee1); annee22=atoi(annee2);
    if(annee22>annee11) return 1;
    else if(annee22<annee11) return 0;
    if(mois22>mois11) return 1;
    else if(mois22<mois11) return 0;
    if(jour22>jour11) return 1;
    else if(jour22<jour11){
        return 0;
    }
}
//modification d'un produit
void traitement4(){
    float prix;
    char dateexp[15];
    char datefab[15];
    int choix;
    char reference[50];
    char nom[20];
    char ref[50];
    FILE *f=fopen("produit.bin","rb");
    struct infoprod e1;
    if(f==NULL){
        printf("fichier n'existe pas \n");
        return;
    }
    printf("donner la reference de produit modifiee     ");
    scanf("%s",reference);
    while (verifref(reference)==0){
        printf("\n redonner la reference de produit modifiee");
        scanf("%s",reference);
    }
    printf("que ce que tu dois changer \n");
    printf("prix ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
        float prix;
        printf("donner le nouveau prix ");
        scanf("%f",&prix);
        while(prix<=0){
            printf("donner le nouveau prix \n");
            scanf("%f",&prix);
        }
        modifierprix(prix,reference);
        
    }
    printf("quantite ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
        int quantite;
        printf("donner la nouvelle quantite ");
        scanf("%d",&quantite);
        while(quantite<0){
            printf("redonner la nouvelle quantite \n");
            scanf("%d",&quantite);
        }
        modifierquantite(quantite,reference);
        
    }
    printf("date de fabrication ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
        char datefab[15];
        printf("donner la nouvelle date de fabrication ");
        scanf("%s",datefab);
        while(verifdate(datefab)==0){
            printf("donner la nouvelle date de fabrication \n");
            scanf("%s",datefab);
        }
        modifierdatefab(datefab,reference);
        
    }
    printf("dateexp ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
    char dateexp[15];
    printf("donner la nouvelle date d'expiration ");
    scanf("%s",dateexp);

    while(verifdate(dateexp)==0||verifexpfab(dateexp,datefab)==0){
        printf("redonner la nouvelle date d'expiration \n");
        scanf("%s",dateexp);
    }

    modifierdateexp(dateexp,reference);
}
    printf("nom ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
        char nom[20];
        printf("donner le nouveau nom ");
        scanf("%s",&nom);
        while(verifnom(nom)==0){
            printf("donner le nouveau nom \n");
            scanf("%s",nom);
        }
        modifiernom(nom,reference);
    }
    printf("reference ? \n");
    printf("1-oui \n");
    printf("2-non \n");
    printf("Votre choix  ");
    scanf("%d",&choix);
    while(choix<1 || choix>2){
        printf("\n Votre choix  ");
        scanf("%d",&choix);
    }
    if(choix==1){
        char ref[50];
        printf("donner la nouvelle reference ");
        scanf("%s",ref);
        while(verifref(ref)==0){
            printf("donner la nouvelle reference \n");
            scanf("%s",ref);
        }
        modifierreference(ref,reference);
    }
}
//calcul taille de fichier
int calcultaille(){
    FILE *f=fopen("produit.bin","rb");
    int i=0;
    struct infoprod e1;
    while(fread(&e1,sizeof(struct infoprod),1,f)==1){
        i++;
    }
    fclose(f);
    return i;
}
//sauvegarder dans un tableau tous elements sauf l'element a supprimer
void remplirprod(FILE *f , struct infoprod t[], int n, char ref[]){
    f=fopen("produit.bin","rb");
    int i;
    int j=0;
    struct infoprod e1;
    for(i=0;i<n;i++){
        fread(&e1,sizeof(struct infoprod),1,f);
        if(strcmp(e1.reference,ref)!=0){
            t[j].prix=e1.prix;
            t[j].quantite=e1.quantite;
            strcpy(t[j].nom,e1.nom);
            strcpy(t[j].datefab,e1.datefab);
            strcpy(t[j].dateexp,e1.dateexp);
            j++;
        }
    }
    fclose(f);
}
//char nom[50];
    //char reference[20];
    //char datefab[10];
    //char dateexp[10];
    //float prix;
    //int quantite;
    
//permet de supprimer un element dans le fichier
void traitement5(){
    int n=calcultaille();
    struct infoprod t[n];
    char ref[20];

    remplirlesproduits(t,n);

    printf("Reference a supprimer: ");
    scanf("%s",ref);

    FILE *f=fopen("produit.bin","wb");

    for(int i=0;i<n;i++){
        if(strcmp(t[i].reference,ref)!=0){
            fwrite(&t[i],sizeof(struct infoprod),1,f);
        }
    }

    fclose(f);
    printf("Supprime\n");
}
//programme principale
int main() {
    int nc;
    FILE *f;
    f=fopen("produit.bin","wb");
    printf("Bonjour Monsieur, bienvenue dans lapplication de gestion de stock. Comment puis-je vous aider ?");
    printf("\n 1 - Ajouter un produit au stock");
    printf("\n 2 - Afficher la liste des produits");
    printf("\n 3 - Rechercher un produit");
    printf("\n 4 - Modifier un produit");
    printf("\n 5 - Supprimer un produit");
    printf("\n 6 - Quitter l application");
    printf("\n votre choix");
    scanf("%d",&nc);
    while ((nc>=0 && nc<=5)&&nc!=6){
        if(nc==1){
            traitement1();
        }
        else if(nc==2){
            traitement2();
    }
        else if(nc==3){
            traitement3();
        }
        else if(nc==4){
            traitement4();
        }
        else{
            traitement5();
        }
        printf("\n redonner un choix");
        scanf("%d",&nc);
    }
    if(nc==6){
        printf("Merci d'avoir utilisé l'application de gestion des stocks. À bientôt !");
    }
    return 0;}
