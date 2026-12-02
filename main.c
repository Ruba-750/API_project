#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>


// LISTA AUTOMOBILI
typedef struct EL2 {
    int autonomia;
    struct EL2* next;
} t_nodo2;

typedef t_nodo2* ptr_auto;


// LISTA STAZIONI
typedef struct EL {
    int dist;
    ptr_auto lista_auto;
    struct EL* next;
    struct EL* prec;
} t_nodo;

typedef t_nodo* ptr_nodo;


// LISTA DISTANZE
typedef struct EL3 {
    int staz;
    struct EL3* next;
} t_nodo3;

typedef t_nodo3 * ptr_staz;




ptr_auto aggiungi_auto (ptr_nodo lista_stazioni, int km, bool solo_auto) {
    ptr_auto cur_auto, cur_auto2;

    cur_auto = lista_stazioni->lista_auto;

    if (cur_auto == NULL){
        // INSERIMENTO PRIMA AUTO IN TESTA
        cur_auto = (ptr_auto) malloc (sizeof(t_nodo2));
        cur_auto->autonomia = km;
        cur_auto -> next = NULL;
        if (solo_auto){
            printf ("aggiunta\n");
        }
        return cur_auto;
    }

    else {  // INSERIMENTO AUTO IN LISTA GIA CREATA

        if (km>cur_auto->autonomia){
            // INSERIMENTO IN TESTA
            cur_auto = (ptr_auto) malloc (sizeof(t_nodo2));
            cur_auto->autonomia = km;
            cur_auto->next = lista_stazioni->lista_auto;
            if (solo_auto){
                printf ("aggiunta\n");
            }
            return cur_auto;
        }
        else {
            // INSERIMENTO TRA AUTO E AUTO2
            cur_auto2 = cur_auto->next;
            while (cur_auto2 != NULL && cur_auto2->autonomia > km){
                cur_auto = cur_auto->next;
                cur_auto2=cur_auto2->next;
            }
            cur_auto->next = (ptr_auto) malloc (sizeof(t_nodo2));
            cur_auto = cur_auto->next;
            cur_auto->autonomia = km;
            cur_auto->next = cur_auto2;
            if (solo_auto){
                printf ("aggiunta\n");
            }
            return lista_stazioni -> lista_auto;
        }
    }
}





ptr_auto rottama_auto (ptr_nodo lista_stazioni, int km, bool solo_auto) {
    ptr_auto cur_auto, cur_auto2;

    if (km == lista_stazioni -> lista_auto -> autonomia){ // ELIMINAZIONE IN TESTA
        cur_auto2 = lista_stazioni -> lista_auto;
        lista_stazioni -> lista_auto = lista_stazioni -> lista_auto -> next;
        free(cur_auto2);
        if (solo_auto){
            printf ("rottamata\n");
        }
        return lista_stazioni -> lista_auto;
    }
    else { // ELIMINAZIONE NEL MEZZO (tra cur e cur2)
        cur_auto = lista_stazioni -> lista_auto;
        cur_auto2 = cur_auto -> next;
        while (cur_auto2 != NULL && cur_auto2 -> autonomia != km) {
            cur_auto = cur_auto -> next;
            cur_auto2 = cur_auto2 -> next;
        }
        if (cur_auto2 == NULL) { // LA MACCHINA DA ELIMINARE NON ESISTE
            if (solo_auto){
                printf("non rottamata\n");
            }
            return lista_stazioni -> lista_auto;
        }
        else {
            cur_auto->next = cur_auto2 -> next;
            free (cur_auto2);
            if (solo_auto){
                printf ("rottamata\n");
            }
            return lista_stazioni -> lista_auto;
        }
    }
}







ptr_nodo aggiungi_stazione (ptr_nodo lista_stazioni, FILE*fin) {
    bool gia_esistente = false;
    int numero_auto, km, distanza_da_inserire;
    ptr_nodo cur_staz, cur_staz2;

    if (lista_stazioni == NULL) { // SE NON CE ANCORA ALCUNA STAZIONE

        // CREO LISTA
        lista_stazioni = (ptr_nodo) malloc(sizeof(t_nodo));
        lista_stazioni->next = NULL;
        lista_stazioni->prec = NULL;
        lista_stazioni->lista_auto = NULL;

        // LEGGO DISTANZA
        if (fscanf(stdin, "%d", &lista_stazioni->dist)){};

        // LEGGO NUMERO AUTO
        if(fscanf(stdin, "%d", &numero_auto)){};

        for (int j=0; j<numero_auto; j++){
            if (fscanf(stdin, "%d", &km)){};
            lista_stazioni->lista_auto = aggiungi_auto(lista_stazioni, km, false);
        }



        gia_esistente = true;
        printf ("aggiunta\n");
    }

    else { // SE ESISTE GIA LA LISTA DELLE STAZIONI
        cur_staz = lista_stazioni;

        // LEGGO DISTANZA
        if (fscanf(stdin, "%d", &distanza_da_inserire)){};

        if (distanza_da_inserire < lista_stazioni -> dist) { // SE IN TESTA
            // INSERIMENTO IN TESTA
            lista_stazioni = (ptr_nodo) malloc(sizeof(t_nodo));
            lista_stazioni->next = cur_staz;
            lista_stazioni->prec = NULL;
            lista_stazioni->lista_auto = NULL;
            lista_stazioni->dist = distanza_da_inserire;
            cur_staz->prec = lista_stazioni;

            // LEGGO NUMERO AUTO
            if(fscanf(stdin, "%d", &numero_auto)){};

            for (int j = 0; j < numero_auto; j++) {
                if (fscanf(stdin, "%d", &km)){};
                lista_stazioni->lista_auto = aggiungi_auto(lista_stazioni, km, false);
            }
            gia_esistente = true;
            printf ("aggiunta\n");
        }
        else {  // SE NEL MEZZO
            while (cur_staz->dist <= distanza_da_inserire && !gia_esistente) {
                if (cur_staz -> dist == distanza_da_inserire) { // NON AGGIUNGO SE ESISTE GIA
                    gia_esistente = true;
                    printf ("non aggiunta\n");
                }
                else if (cur_staz -> next == NULL && !gia_esistente) { // METTO LA STAZIONE COME ULTIMA
                    cur_staz -> next = (ptr_nodo) malloc (sizeof (t_nodo));
                    cur_staz2 = cur_staz; // ultimo del vecchio
                    cur_staz = cur_staz -> next; // nuovo
                    cur_staz -> dist = distanza_da_inserire;
                    cur_staz -> next = NULL;
                    cur_staz -> prec = cur_staz2;
                    cur_staz ->lista_auto = NULL;
                    cur_staz2 = cur_staz;

                    // LEGGO NUMERO AUTO
                    if (fscanf(stdin, "%d", &numero_auto)){};

                    for (int j = 0; j < numero_auto; j++) {
                        if (fscanf(stdin, "%d", &km)){};
                        cur_staz->lista_auto = aggiungi_auto(cur_staz, km, false);
                    }
                    gia_esistente = true;
                    printf ("aggiunta\n");
                }
                else if (cur_staz -> next != NULL && !gia_esistente) {
                    cur_staz = cur_staz -> next;
                }
            }
        }

    }



    if (!gia_esistente) {
        cur_staz2 = cur_staz->prec;
        cur_staz2->next = (ptr_nodo) malloc(sizeof(t_nodo));

        cur_staz2 = cur_staz2->next;
        cur_staz2->dist = distanza_da_inserire;
        cur_staz2->lista_auto = NULL;
        cur_staz2->next = cur_staz;
        cur_staz2->prec = cur_staz->prec;
        cur_staz->prec = cur_staz2;
        cur_staz = cur_staz2;

        // LEGGO NUMERO AUTO
        if (fscanf(stdin, "%d", &numero_auto)){};

        for (int j = 0; j < numero_auto; j++) {
            if (fscanf(stdin, "%d", &km)){};
            cur_staz->lista_auto = aggiungi_auto(cur_staz, km, false);
        }
        gia_esistente = true;
        printf ("aggiunta\n");
    }

    return lista_stazioni;
}





ptr_nodo demolisci_stazione(ptr_nodo lista_stazioni, FILE * fin) {
    int distanza_da_eliminare, km_eliminare;
    ptr_nodo cur_staz, cur_staz2;
    ptr_auto cur_auto;

    // LEGGO DISTANZA
    if (fscanf(stdin, "%d", &distanza_da_eliminare)){};

    cur_staz = lista_stazioni;
    while (cur_staz != NULL && cur_staz->dist != distanza_da_eliminare) {
        cur_staz = cur_staz->next;
    } // CUR STAZ PUNTA A QUELLA DA ELIMINARE

    if (cur_staz == NULL) { //SE NON ESISTE NULLA DA DEMOLIRE
        printf("non demolita\n");
        return lista_stazioni;
    } else if (cur_staz == lista_stazioni) { //elimino la testa
        lista_stazioni = lista_stazioni->next;
        cur_auto = cur_staz->lista_auto;
        while (cur_auto != NULL) {
            km_eliminare = cur_auto->autonomia;
            cur_staz->lista_auto = rottama_auto(cur_staz, km_eliminare, false);
            cur_auto = cur_staz->lista_auto;
        }
        free(cur_staz);
        printf("demolita\n");
        return lista_stazioni;
    } else { //elimino cur staz2 nel mezzo

        cur_staz2 = cur_staz;
        cur_staz = cur_staz->prec;
        cur_staz->next = cur_staz2->next;
        cur_staz = cur_staz2->next;
        if (cur_staz != NULL) {
            cur_staz->prec = cur_staz2->prec;
        }

        cur_auto = cur_staz2->lista_auto;
        while (cur_auto != NULL) {
            km_eliminare = cur_auto->autonomia;
            cur_staz2->lista_auto = rottama_auto(cur_staz2, km_eliminare, false);
            cur_auto = cur_staz2->lista_auto;
        }

        free(cur_staz2);
        printf("demolita\n");
        return lista_stazioni;
    }
    return lista_stazioni;

}




void pianifica_percorso(ptr_nodo lista_stazioni, FILE* fin) {
    int partenza, arrivo;
    int distanza_da_raggiungere, prossima_tappa;
    ptr_nodo cur_staz, cur_salvato;
    cur_staz = lista_stazioni;
    bool trovato = false;
    bool nessun_percorso = false;
    int distanza_raggiungibile2, distanza_raggiungibile;
    ptr_nodo tappa_succ;



    ptr_staz percorso, cur_percorso, cur_percorso2;
    percorso = (ptr_staz) malloc(sizeof(t_nodo3));

    if (fscanf(stdin, "%d", &partenza)) {};
    if (fscanf(stdin, "%d", &arrivo)) {};

    if (partenza == arrivo) {
        printf("%d\n", partenza);
        free(percorso); //LIBERO MEMORIA
    }


    if (partenza < arrivo) { //VERSO DESTRA
        while (arrivo != cur_staz->dist) {
            cur_staz = cur_staz->next;
        }
        percorso->staz = cur_staz->dist; //scrivo il percorso
        percorso->next = NULL;
        cur_percorso = percorso;
        prossima_tappa = cur_staz->dist;
        cur_salvato = cur_staz;

        while (!trovato && !nessun_percorso) {
            cur_staz = cur_salvato;
            distanza_da_raggiungere = prossima_tappa;
            while (cur_staz->dist != partenza) {
                cur_staz = cur_staz->prec;
                if (cur_staz->lista_auto == NULL) {

                } else if (cur_staz->dist == partenza &&
                           cur_staz->lista_auto->autonomia >= (distanza_da_raggiungere - cur_staz->dist)) {
                    prossima_tappa = cur_staz->dist;
                    trovato = true;
                } else if (cur_staz->lista_auto->autonomia >= (distanza_da_raggiungere - cur_staz->dist)) {
                    prossima_tappa = cur_staz->dist;
                    cur_salvato = cur_staz;
                }
            }

            // printf ("2 ");

            if (cur_staz->dist == partenza && distanza_da_raggiungere == prossima_tappa) {
                printf("nessun percorso\n");
                nessun_percorso = true;
            } else {
                percorso = (ptr_staz) malloc(sizeof(t_nodo3));
                percorso->next = cur_percorso;
                //printf ("2 ");
                percorso->staz = prossima_tappa;
                //printf ("-%d", prossima_tappa); //SONO GIUSTE!!!!
                cur_percorso = percorso;
            }
        }


        if (!nessun_percorso) {
            cur_percorso = percorso;
            while (cur_percorso != NULL) { //STAMPA LISTA
                printf("%d", cur_percorso->staz);
                cur_percorso = cur_percorso->next;
                if (cur_percorso != NULL) {
                    printf (" ");
                }
            }
            printf("\n");
        }


        //LIBERO MEMORIA
        cur_percorso = percorso;
        while (cur_percorso != NULL) {
            cur_percorso = cur_percorso->next;
            free(percorso);
            percorso = cur_percorso;
        }
        free(percorso);
    }


    if (partenza > arrivo) {
        while (partenza != cur_staz->dist){
            cur_staz = cur_staz->next;
        }
        percorso -> staz = cur_staz -> dist; //scrivo il percorso
        percorso->next = NULL;
        cur_percorso = percorso;
        tappa_succ = cur_staz;
        cur_salvato = cur_staz;
        distanza_raggiungibile2 = INT_MAX;
        distanza_raggiungibile = 0;

        if (cur_staz ->lista_auto == NULL) {
            nessun_percorso = true;
        }
        else {
            distanza_raggiungibile = cur_staz->dist - cur_staz->lista_auto->autonomia;
        }
        if (arrivo >= distanza_raggiungibile) {
            trovato = true;
        }

        while (!trovato && !nessun_percorso){
            cur_staz = tappa_succ;
            distanza_raggiungibile2 = INT_MAX;
            distanza_raggiungibile = cur_staz->dist - cur_staz->lista_auto->autonomia;
            while (cur_staz != NULL && cur_staz -> dist >= distanza_raggiungibile && !trovato) {
                cur_staz = cur_staz -> prec;
                if (cur_staz != NULL && cur_staz -> dist >= distanza_raggiungibile) {
                    if (cur_staz -> lista_auto == NULL && distanza_raggiungibile2 == INT_MAX) {
                        nessun_percorso = true;
                        if (cur_staz->dist == arrivo) {
                            trovato = true;
                            distanza_raggiungibile2 = 2;
                            nessun_percorso = false;
                        }
                    }
                    else if (distanza_raggiungibile <= arrivo){
                        nessun_percorso = false;
                        trovato = true;
                        distanza_raggiungibile2 = 2;

                    }
                    else if (cur_staz->dist - cur_staz->lista_auto->autonomia <= distanza_raggiungibile2) {
                        nessun_percorso = false;
                        distanza_raggiungibile2 = cur_staz->dist - cur_staz->lista_auto->autonomia;
                        tappa_succ = cur_staz;

                    }
                }
            }

            if (!trovato && distanza_raggiungibile2 == INT_MAX){ // NON CE NESSUNA STAZIONE IN CUI POSSO ANDARE!
                nessun_percorso = true;
            }



            if (!trovato) {
                cur_percorso = percorso;
                while (cur_percorso->next != NULL){
                    cur_percorso = cur_percorso ->next;
                }
                cur_percorso -> next = (ptr_staz) malloc (sizeof (t_nodo3));
                cur_percorso = cur_percorso ->next;
                cur_percorso->next = NULL;
                cur_percorso -> staz = tappa_succ->dist;
                //printf ("-%d", prossima_tappa); //SONO GIUSTE!!!!
            } else {
                cur_percorso = percorso;
                while (cur_percorso->next != NULL){
                    cur_percorso = cur_percorso ->next;
                }
                cur_percorso -> next = (ptr_staz) malloc (sizeof (t_nodo3));
                cur_percorso = cur_percorso ->next;
                cur_percorso->next = NULL;
                cur_percorso -> staz = arrivo;
                cur_percorso = percorso;
            }
        }


if (!nessun_percorso){
    int j = 1;
        // CONTROLLO NON ESISTANO STAZIONI PIU VICINE
        cur_percorso = percorso;
        cur_percorso2 = percorso;


        while (cur_percorso ->next != NULL) {
            cur_percorso = cur_percorso->next;
            j++; //j è il numero di elementi presenti nella soluzione percorso
        }
        ptr_nodo cur_staz2, cur_staz3;
        while (j!=2) {
            cur_percorso = percorso;
            for (int p = j; p>2; p--){
                cur_percorso=cur_percorso->next;
                cur_percorso2 = cur_percorso->next;
            }
            j--;
            if (j==2) {
                cur_percorso = percorso;
                cur_percorso2 = cur_percorso->next;
            }



            if (cur_percorso2->staz != arrivo) {
                cur_staz = lista_stazioni;
                cur_staz2 = lista_stazioni;
                while (cur_staz ->dist != cur_percorso->staz) { //ARRIVO ALLA STAZIONE PARTENZA
                    cur_staz = cur_staz->next;
                }
                while (cur_staz2 ->dist != cur_percorso2->staz) { // ARRIVO ALLA TAPPA SUCCESSIVA CON CUR 2
                    cur_staz2 = cur_staz2 ->next;
                }

                while (cur_staz2->dist != arrivo) {
                    cur_staz2 = cur_staz2->prec;
                    if (cur_percorso2->next != NULL) {
                        cur_staz3 = lista_stazioni;
                        while (cur_staz3->dist != cur_percorso2->next->staz) {
                            cur_staz3 = cur_staz3 ->next;
                        }
                        if (cur_staz2!=NULL && (cur_staz->dist - cur_staz2->dist)<= cur_staz->lista_auto->autonomia && (cur_staz2->dist - cur_staz3->dist)<= cur_staz2->lista_auto->autonomia) { //CAMBIO TAPPA!
                            cur_percorso2->staz = cur_staz2->dist; //CAMBIO TAPPA
                        }
                    }
                }
            }


        }

}






        if (!nessun_percorso){
            cur_percorso = percorso;
            while (cur_percorso != NULL) { //STAMPA LISTA
                printf("%d", cur_percorso->staz);
                cur_percorso = cur_percorso->next;
                if (cur_percorso != NULL) {
                    printf (" ");
                }
            }
            printf("\n");
        } else {
            printf ("nessun percorso\n");
        }

        //LIBERO MEMORIA
        cur_percorso = percorso;
        while (cur_percorso != NULL) {
            cur_percorso = cur_percorso ->next;
            free(percorso);
            percorso = cur_percorso;
        }
        free (percorso);

    }

}










int main(int argc, char * argv[]) {
    char input[20];
    ptr_nodo lista_stazioni, cur_staz;
    lista_stazioni = NULL;
    int autonomia_da_inserire, distanza_da_inserire;


    // CICLO FINCHE NON FINISCE IL FILE
    while (!feof(stdin)) {
        input[0] = 'a';
        if (fscanf(stdin, "%s", input)){};
        // CONTROLLO QUALE COMANDO E STATO INSERITO

        // CASO 1
        if (strcmp(input, "aggiungi-stazione") == 0) {
            lista_stazioni = aggiungi_stazione(lista_stazioni, stdin);
        }


        // CASO 2
        else if (strcmp(input, "demolisci-stazione") == 0) {
            lista_stazioni = demolisci_stazione(lista_stazioni, stdin);
        }


        // CASO 3
        else if (strcmp(input, "aggiungi-auto") == 0) {
            if(fscanf (stdin, "%d", &distanza_da_inserire)){};
            if (fscanf (stdin, "%d", &autonomia_da_inserire)){};
            cur_staz = lista_stazioni;
            while (cur_staz != NULL && cur_staz->dist != distanza_da_inserire) {
                cur_staz = cur_staz->next;
            }

            if (cur_staz != NULL) {
                cur_staz -> lista_auto = aggiungi_auto(cur_staz, autonomia_da_inserire, true);
            }
            else {
                printf ("non aggiunta\n");
            }
        }


        // CASO 4
        else if (strcmp(input, "rottama-auto") == 0){
            if(fscanf (stdin, "%d", &distanza_da_inserire)){};
            if(fscanf (stdin, "%d", &autonomia_da_inserire)){};
            cur_staz = lista_stazioni;
            while (cur_staz != NULL && cur_staz->dist != distanza_da_inserire) {
                cur_staz = cur_staz->next;
            }

            if (cur_staz != NULL) {
                cur_staz -> lista_auto = rottama_auto(cur_staz, autonomia_da_inserire, true);
            }
            else {
                printf ("non rottamata\n");
            }
        }



        // CASO 5
        else if (strcmp(input, "pianifica-percorso") == 0){
            pianifica_percorso(lista_stazioni, stdin);
        }


    }
    return 0;
}