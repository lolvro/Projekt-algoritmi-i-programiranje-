#include <stdio.h>
#include <math.h>
#include <malloc.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    char ime[51];
    char zanr[21];
    char status[11];
    int brSezona;
    int brEpizoda;
    int godEmit;
} Show;

typedef struct Celija
{
    Show element;
    struct Celija* psljedeca;
} CelijaShow;

void upisiShow(Show* pshow);
CelijaShow* pronadjiZadnju(CelijaShow* ppolaznaCelija);
CelijaShow* pronadjiAdresu_ime(char ime[], CelijaShow* ppolaznaCelija);
void ubaci(Show noviElement, CelijaShow* pzadnjaCelija);
void ispisi(CelijaShow* ppolaznaCelija);
void obrisi(CelijaShow* pcelijaZaBrisanje, CelijaShow* ppolaznaCelija);
void izmijeni(Show izmijenjeniElement, CelijaShow* pcelijaZaIzmjenu);
void pretrazivanje(CelijaShow* ppolaznaCelija);

int main() {

    Show show;
    CelijaShow* ppolaznaCelija;
    ppolaznaCelija = (CelijaShow*)malloc(sizeof(CelijaShow));
    ppolaznaCelija->psljedeca = NULL;
    CelijaShow* pzadnjaCelija, * pcelijaObrisi, * pcelijaIme;

    int selector;
    char odgovor;
    char imemain[51];
    int duljina;

    printf("\n\n Dobrodosli u bazu podataka za pracenje statusa o TV showovima i emisijama!");
    printf("\n\n Da biste pristupili programu, molimo odaberite jednu od opcija u izborniku");
    printf("\n Odabir se izvrsava upisom znamenke pored opcije koju zelite odabrati");

    do {
    izbornik: // marker za go to naredbu vraca se iz petlje nazad na pocetak do; tako vracamo korisnika nazad na meni
        printf("\n\n\t\t -=- IZBORNIK -=- \t\t\n");
        printf("\n [0] Izlazak iz programa\n");
        printf("\n [1] Upis showa \n");
        printf("\n [2] Ispis showa \n");
        printf("\n [3] Izmjena showa \n");
        printf("\n [4] Brisanje showa \n");
        printf("\n [5] Pretrazivanje showa \n");

        scanf_s("%d", &selector);

        if (selector == 1) { // upis
            do {
                printf("\n\n\n -+- Upis Serija -+- ");
                upisiShow(&show);

                pzadnjaCelija = pronadjiZadnju(ppolaznaCelija);
                ubaci(show, pzadnjaCelija);

                printf("\n zelite li unijeti podatke za jos jedan show (d/n)? ");
                scanf_s(" %c", &odgovor, 1);

            } while (odgovor != 'n');
        }
        else if (selector == 2) { // ispis
            printf("\n\n\n -*- Ispis Serija -*- ");
            ispisi(ppolaznaCelija);
        }
        else if (selector == 3) { // izmjena
            printf("\n\n\n -*- Izmjena Serije -*- ");
            printf("\n -?- Upisite ime serije cije podatke zelite izmijeniti -?- ");
            printf("\n  Ime serije: ");
            scanf_s(" %[^\n]", imemain, 51);

            pcelijaIme = pronadjiAdresu_ime(imemain, ppolaznaCelija);

            if (pcelijaIme == NULL) {
                printf("\n Serija tog imena nije pronadena. ");
            }
            else {
                upisiShow(&show);
                izmijeni(show, pcelijaIme);
            }
        }
        else if (selector == 4) { // brisanje
            printf("\n\n\n -/- Brisanje Serija -/- ");
            printf("\n -/- Upisite ime serije koju zelite obrisati -/- ");
            scanf_s(" %[^\n]", imemain, 51);

            pcelijaObrisi = pronadjiAdresu_ime(imemain, ppolaznaCelija);
            if (pcelijaObrisi != NULL) {
                obrisi(pcelijaObrisi, ppolaznaCelija);
            }
            else {
                printf("\n Serija tog imena nije pronadena. ");
            }
        }
        else if (selector == 5) { // pretraga
            printf("\n\n\n -?- Pronalazak Serije -?- ");
            pretrazivanje(ppolaznaCelija);
        }
        else if (selector == 0) {
            printf("\n\n Hvala vam na koristenju nase baze podataka!");
            exit(100);
        }
        else {
            printf("\n\n Odabrani unos nije podrzan, molimo probajte ponovo izabrati iz izbornika!");
        }

    } while (selector != 0);
}

// Funkcije

CelijaShow* pronadjiZadnju(CelijaShow* ppolaznaCelija) {
    CelijaShow* pzadnjaCelija = ppolaznaCelija;

    while (pzadnjaCelija->psljedeca != NULL)
        pzadnjaCelija = pzadnjaCelija->psljedeca;

    return pzadnjaCelija;
}

void upisiShow(Show* pshow) {
    printf("\n Unesi naziv showa: ");
    scanf_s(" %50[^\n]", pshow->ime, 51);

    printf("\n Unesi zanr: ");
    scanf_s(" %20[^\n]", pshow->zanr, 21);

    printf("\n Unesi status: ");
    scanf_s(" %10[^\n]", pshow->status, 11);

    printf("\n Unesi broj sezona: ");
    scanf_s("%d", &pshow->brSezona);

    printf("\n Unesi broj epizoda: ");
    scanf_s("%d", &pshow->brEpizoda);

    printf("\n Unesi godinu emitiranja: ");
    scanf_s("%d", &pshow->godEmit);
}

void ubaci(Show noviElement, CelijaShow* pzadnjaCelija) {
    CelijaShow* novaCelija = (CelijaShow*)malloc(sizeof(CelijaShow));
    if (novaCelija == NULL) {
        printf("Neuspjesno alociranje memorije.\n");
        return;
    }
    novaCelija->element = noviElement;
    novaCelija->psljedeca = NULL;
    pzadnjaCelija->psljedeca = novaCelija;
}

void ispisi(CelijaShow* ppolaznaCelija) {
    CelijaShow* ptrenutnaCelija = ppolaznaCelija->psljedeca; // preskoci dummy head
    while (ptrenutnaCelija != NULL) {
        printf("\n Ime: %s", ptrenutnaCelija->element.ime);
        printf("\n zanr: %s", ptrenutnaCelija->element.zanr);
        printf("\n Status: %s", ptrenutnaCelija->element.status);
        printf("\n Broj sezona: %d", ptrenutnaCelija->element.brSezona);
        printf("\n Broj epizoda: %d", ptrenutnaCelija->element.brEpizoda);
        printf("\n Godina emitiranja: %d\n", ptrenutnaCelija->element.godEmit);
        ptrenutnaCelija = ptrenutnaCelija->psljedeca;
    }
}

void obrisi(CelijaShow* pcelijaZaBrisanje, CelijaShow* ppolaznaCelija) {
    CelijaShow* ptrenutnaCelija = ppolaznaCelija;

    while (ptrenutnaCelija->psljedeca != pcelijaZaBrisanje && ptrenutnaCelija->psljedeca != NULL) {
        ptrenutnaCelija = ptrenutnaCelija->psljedeca;
    }

    if (ptrenutnaCelija->psljedeca == NULL) {
        printf("Show nije pronaden.\n");
        return;
    }

    ptrenutnaCelija->psljedeca = pcelijaZaBrisanje->psljedeca;
    free(pcelijaZaBrisanje);
}

void izmijeni(Show izmijenjeniElement, CelijaShow* pcelijaZaIzmjenu) {
    pcelijaZaIzmjenu->element = izmijenjeniElement;
}

CelijaShow* pronadjiAdresu_ime(char ime[], CelijaShow* ppolaznaCelija) {
    CelijaShow* ptrenutnaCelija = ppolaznaCelija->psljedeca; // preskoci dummy head
    while (ptrenutnaCelija != NULL) {
        if (strcmp(ptrenutnaCelija->element.ime, ime) == 0) {
            return ptrenutnaCelija;
        }
        ptrenutnaCelija = ptrenutnaCelija->psljedeca;
    }
    return NULL;
}

void pretrazivanje(CelijaShow* ppolaznaCelija) {
    char zanr[21];
    printf("\n Unesi zanr za pretragu: ");
    scanf_s(" %20[^\n]", zanr, 21);

    CelijaShow* ptrenutnaCelija = ppolaznaCelija->psljedeca; // preskoci dummy head
    int found = 0;
    while (ptrenutnaCelija != NULL) {
        if (strcmp(ptrenutnaCelija->element.zanr, zanr) == 0) {
            printf("\nIme: %s", ptrenutnaCelija->element.ime);
            printf("\nzanr: %s", ptrenutnaCelija->element.zanr);
            printf("\nStatus: %s", ptrenutnaCelija->element.status);
            printf("\nBroj sezona: %d", ptrenutnaCelija->element.brSezona);
            printf("\nBroj epizoda: %d", ptrenutnaCelija->element.brEpizoda);
            printf("\nGodina emitiranja: %d\n", ptrenutnaCelija->element.godEmit);
            found = 1;
        }
        ptrenutnaCelija = ptrenutnaCelija->psljedeca;
    }
    if (!found) {
        printf("\nNema showova s tim zanrom.\n");
    }
}
