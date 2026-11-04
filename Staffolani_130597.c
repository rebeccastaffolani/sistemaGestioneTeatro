#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int codice_spettacolo; 
    char titolo[101];
    char genere[31]; 
    char data_spettacolo[11]; 
    int posti_totali; 
    int posti_disponibili; 
    float prezzo_biglietto;
} Spettacolo; 

typedef struct {
    int codice_cliente; 
    char nome[51];
    char cognome[51];
    char emial[81]; 
    char data_iscrizione[11]; 
} Cliente; 

typedef struct {
    int codice_prenotazione; 
    int codice_spettacolo; 
    int codice_cliente; 
    int numero_posti;
    float importo_totale; 
    char data_prenotazione[11]; 
} Prenotazione; 

typedef struct {
    int codice_spettacolo; 
    int codice_cliente; 
    int numero_posti;
    char data_prenotazione[11]; 
} RichiestaAttesa; 

typedef struct NodoPrenotazione {
    Prenotazione dati;
    struct NodoPrenotazione *next;
} NodoPrenotazione;

typedef struct NodoAttesa {
    RichiestaAttesa dati;
    struct NodoAttesa *next;
} NodoAttesa;

int cercaSpettacolo (Spettacolo* spettacoli, int n, int codice) {
    for (int i = 0; i < n; i++) {
        if (spettacoli[i].codice_spettacolo == codice) {
            // lo spettacolo già esiste, restituisco la sua posizione nell'array
            return i; 
        }
    }
    return -1; // se lo spettacolo non esiste
}

// Funzione che verifica se la data inserita è valida: restituisce 0 se non è valida, 1 se è valida
int validaData (char data[]) {
    // Controllo la lunghezza
    if (strlen(data) != 10) {
        return 0; 
    }

    // Controllo posizione delle /
    if (data[2] != '/' || data[5] != '/') {
        return 0; 
    }

    // Controllo che gli altri caratteri sono cifre 
    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5) // escludo le barre 
        {
            if (data[i] < '0' || data[i] > '9') {
                return 0; 
            }
        }
    }

    // GESTIONE GIORNI, MESE E ANNO
    int g, m, a; 
    sscanf(data, "%d/%d/%d", &g, &m, &a);
    if (sscanf(data, "%d/%d/%d", &g, &m, &a) != 3)  return 0;
    // Controllo: 
    if (g >= 1 && g <= 31 && m >= 1 && m <= 12 && a >= 2000 && a <= 2100) return 1; 

    return 0; 
}

void inserisciSpettacolo (Spettacolo* spettacoli, int *n, int capacita) {

    if (*n >= capacita) {
        printf("Database spettacoli pieno!\n");
        // EVENTUALMENTE REALLOC
        return; 
    }
    // Dichiarazione nuova variabile spettacolo
    Spettacolo nuovo; 

    printf("Inserisci il codice dello spettacolo: ");
    scanf("%d", &nuovo.codice_spettacolo);
    while (getchar() != '\n');
    // Controllo se il codice è univoco
    if (cercaSpettacolo(spettacoli, *n , nuovo.codice_spettacolo) != -1) {
        printf("Errore: codice gia' assegnato ad un altro spettacolo.\n");
        return;
    }
    printf("Inserisci il titolo dello spettacolo: ");
    fgets(nuovo.titolo, 101, stdin);
    nuovo.titolo[strcspn(nuovo.titolo, "\n")] = '\0';
    printf("Inserisci il genere dello spettacolo: ");
    fgets(nuovo.genere, 31, stdin);
    nuovo.genere[strcspn(nuovo.genere, "\n")] = '\0';
    do {
        printf("Inserisci la data dello spettacolo (GG/MM/AAAA): ");
        scanf("%10s", nuovo.data_spettacolo);
        // Controllo la data
        if (validaData (nuovo.data_spettacolo) != 1)
        {
            printf("Errore: la data inserita non e' valida. Deve essere del formato GG/MM/AAAA. Riprova. \n");
        }
    } while (validaData(nuovo.data_spettacolo) != 1);
    nuovo.genere[strcspn(nuovo.genere, "\n")] = '\0';
    
    do {
        printf("Inserisci il numero di posti totali: ");
        scanf("%d", &nuovo.posti_totali);
        // Controllo numero posti totali
        if (nuovo.posti_totali <= 0) {
            printf("La capienza della sala deve essere maggiore di zero. Riprova.\n");
        }
    } while (nuovo.posti_totali <= 0);
    nuovo.posti_disponibili = nuovo.posti_totali;
    do {
        printf("Inserisci il prezzo del biglietto: ");
        scanf("%f", &nuovo.prezzo_biglietto);
        // Controllo prezzo del biglietto
        if (nuovo.prezzo_biglietto <= 0) {
            printf("Il prezzo del biglietto deve essere maggiore di zero. Riprova.\n");
        }
    } while (nuovo.prezzo_biglietto <= 0);
    spettacoli[*n] = nuovo; 
    (*n)++; // incremento numero di spettacoli
    printf("Spettacolo inserito correttamente!\n");
} 

void stampaSpettacolo_singolo (Spettacolo spett) {
    printf("\n-----------------\n");
    printf("Codice: %d\n", spett.codice_spettacolo);
    printf("Titolo: '%s'\n", spett.titolo);
    printf("Genere: %s\n", spett.genere);
    printf("Data: %s\n", spett.data_spettacolo);
    printf("Posti totali: %d\n", spett.posti_totali);
    printf("Posti disponibili: %d\n", spett.posti_disponibili);
    printf("Prezzo biglietto: %.2f euro\n", spett.prezzo_biglietto);
}

void stampaProgrammazSpettacoli (Spettacolo* spettacoli, int n) {
    for (int i = 0; i < n; i++) {
        stampaSpettacolo_singolo (spettacoli[i]);
    }
}

int main() {
    int capacita_spettacoli, capacita_clienti; 
    printf("\n=== SISTEMA GESTIONE TEATRO ===\n");
    printf("Inserisci capacita' massima spettacoli: ");
    scanf(" %d", &capacita_spettacoli);
    printf("Inserisci capacita' massima clienti: ");
    scanf(" %d", &capacita_clienti);

    if (capacita_spettacoli <= 0) {
        printf("La capacità deve essere maggiore di zero.\n");
        return 1; 
    }

    // Allocazione dinamica dell'array 
    Spettacolo* spettacoli = (Spettacolo*) malloc(capacita_spettacoli * sizeof(Spettacolo));

    if (spettacoli == NULL) {
        printf("Errore nell'allocazione della memoria.\n");
        return 0; 
    }

    int num_spettacoli = 0;
 

    printf("Database inizializzato correttamente!\n");

    int scelta; 
    do {
        printf("\n=== MENU PRINCIPALE===\n\n\n");
        printf("\n--- GESTIONE SPETTACOLI ---\n");
        printf("1. Inserisci nuovo spettacolo\n");
        printf("2. Visualizza tutti gli spettacoli\n");
        printf("3. Cerca spettacolo per codice\n");
        printf("4. Cerca spettacoli per genere\n");
        printf("5. Spettacoli con posti disponibili\n");

        printf("\n--- GESTIONE CLIENTI ---\n");
        printf("6. Inserisci nuovo cliente\n");
        printf("7. Visualizza tutti i clienti\n");
        printf("8. Cerca cliente per codice\n");

        printf("\n--- GESTIONE PRENOTAZIONI ---\n");
        printf("9. Registra nuova prenotazione\n");
        printf("10. Annulla prenotazione\n");
        printf("11. Visualizza tutte le prenotazioni\n");
        printf("12. Visualizza prenotazioni di un cliente\n");
        printf("13. Visualizza prenotazioni di uno spettacolo\n");
        printf("14. Visualizza lista d'attesa\n");

        printf("\n--- STATISTICHE ---\n");
        printf("15. Statistiche generali\n");
        printf("16. Spettacoli per genere\n");
        printf("17. Top 5 spettacoli per incasso\n");

        printf("\n--- FILE ---\n");
        printf("18. Salva database su file binario\n");
        printf("19. Carica database da file binario\n");
        printf("20. Esporta catalogo in formato testo\n");
        printf("21. Esporta report prenotazioni in formato testo\n");
        printf("22. Esci\n");

        printf("\nInserisci la tua scelta: ");
        scanf("%d", &scelta);

        switch (scelta) {

            case 1: 
                // Inserisci nuovo spettacolo
                inserisciSpettacolo(spettacoli, &num_spettacoli, capacita_spettacoli);
                break; 
            case 2:
                // Visualizza tutti gli spettacoli 
                stampaProgrammazSpettacoli (spettacoli, num_spettacoli);
                break; 
            case 3: {
                int ricerca; 
                // Cerca spettacolo per codice
                printf("Inserisci il codice dello spettacolo da cercare: ");
                scanf("%d", &ricerca);
                int index = cercaSpettacolo(spettacoli, num_spettacoli, ricerca);
                if (index != -1) {
                    stampaSpettacolo_singolo(spettacoli[index]);
                } else {
                    printf("Lo spettacolo con codice %d non esiste.\n", ricerca);
                }
                break; 
                }
            case 4: 
                // Cerca spettacoli per genere
                break; 
            case 5: 
                // Spettacoli con posti disponibili
                break; 
            case 6: 
                // Inserisci nuovo cliente
                break; 
            case 7: 
                // Visualizza tutti i clienti
                break; 
            case 8: 
                // Cerca cliente per codice
                break; 
            case 9:
                // Registra nuova prenotazione
                break; 
            case 10:
                // Annulla prenotazione
                break; 
            case 11: 
                // Visualizza tutte le prenotazioni
                break; 
            case 12: 
                // Visualizza prenotazioni di un cliente
                break; 
            case 13: 
                // Visualizza prenotazioni di uno spettacolo
                break; 
            case 14: 
                // Visualizza lista d'attesa
                break; 
            case 15: 
                // Statistiche generali
                break; 
            case 16: 
                // Spettacoli per genere
                break; 
            case 17: 
                // Top 5 spettacoli per incasso
                break; 
            case 18: 
                // Salva database su file binario
                break; 
            case 19: 
                // Carica database da file binario
                break; 
            case 20: 
                // Esporta catalogo in formato testo
                break; 
            case 21: 
                // Esporta report prenotazioni in formato testo
                break; 
            case 22: 
                // Esci 
                printf("\nUscita dal programma.\n");
                break; 
            default: 
                printf("\nScelta non valida! Riprova.\n");
                break; 
        }
    } while (scelta != 22); 
}