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
    char email[81]; 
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
    char data_richiesta[11]; 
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
    if (sscanf(data, "%d/%d/%d", &g, &m, &a) != 3) return 0;
    // Controllo: 
    if (g >= 1 && g <= 31 && m >= 1 && m <= 12 && a >= 2000 && a <= 2100) return 1; 

    return 0; 
}

void inserisciSpettacolo (Spettacolo* spettacoli, int *n, int capacita) {
    if (*n >= capacita) {
        // Usiamo realloc 
        spettacoli = (Spettacolo*) realloc(spettacoli, (capacita + 10) * sizeof(Spettacolo));
        if (spettacoli == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            return;
        }
        capacita += 10;
    }
    // Dichiarazione nuova variabile spettacolo
    Spettacolo nuovo; 
    do {
    printf("Inserisci il codice dello spettacolo: ");
    scanf("%d", &nuovo.codice_spettacolo);
    while (getchar() != '\n');
    // Controllo se il codice è univoco
    if (cercaSpettacolo(spettacoli, *n , nuovo.codice_spettacolo) != -1) 
    {
        printf("Errore: codice gia' assegnato ad un altro spettacolo. Riprova.\n");
    }
    } while (cercaSpettacolo(spettacoli, *n , nuovo.codice_spettacolo) != -1);
    printf("Inserisci il titolo dello spettacolo: ");
    fgets(nuovo.titolo, 101, stdin);
    nuovo.titolo[strcspn(nuovo.titolo, "\n")] = '\0';
    printf("Inserisci il genere dello spettacolo: ");
    fgets(nuovo.genere, 31, stdin);
    nuovo.genere[strcspn(nuovo.genere, "\n")] = '\0';
    do {
        printf("Inserisci la data dello spettacolo (GG/MM/AAAA): ");
        scanf("%10s", nuovo.data_spettacolo);
        while (getchar() != '\n');
        // Controllo la data
        if (validaData (nuovo.data_spettacolo) != 1)
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(nuovo.data_spettacolo) != 1);
    
    do {
        printf("Inserisci il numero di posti totali: ");
        scanf("%d", &nuovo.posti_totali);
        while (getchar() != '\n');
        // Controllo numero posti totali
        if (nuovo.posti_totali <= 0) {
            printf("La capienza della sala deve essere maggiore di zero. Riprova.\n");
        }
    } while (nuovo.posti_totali <= 0);
    nuovo.posti_disponibili = nuovo.posti_totali;
    do {
        printf("Inserisci il prezzo del biglietto: ");
        scanf("%f", &nuovo.prezzo_biglietto);
        while (getchar() != '\n');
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
    printf("Codice: %d | Titolo: %s | Genere: %s |", spett.codice_spettacolo, spett.titolo, spett.genere);
    printf(" Data: %s | Posti totali: %d | Posti disponibili: %d | Prezzo biglietto: %.2f\n", 
        spett.data_spettacolo, spett.posti_totali, spett.posti_disponibili, spett.prezzo_biglietto);
    printf("-----------------\n");
}

void stampaProgrammazSpettacoli (Spettacolo* spettacoli, int n) {
    for (int i = 0; i < n; i++) {
        stampaSpettacolo_singolo (spettacoli[i]);
    }
}

void cercaGenere (Spettacolo* spettacoli, int n, char genere[]) {
    int trovato = 0; 
    for (int i = 0; i < n; i++) {
        if (strcmp(spettacoli[i].genere, genere) == 0) {
            stampaSpettacolo_singolo(spettacoli[i]);
            trovato = 1; 
        }
    }
    if (trovato != 1) {
        printf("Nessuno spettacolo trovato per il genere '%s'.\n", genere);
    }
}

int confrontaDate(char data1[], char data2[]) {
    int g1, m1, a1; 
    int g2, m2, a2; 
    sscanf(data1, "%d/%d/%d", &g1, &m1, &a1); 
    sscanf(data2, "%d/%d/%d", &g2, &m2, &a2); 
    int data1_numero = a1 * 10000 + m1 * 100 + g1;
    int data2_numero = a2 * 10000 + m2 * 100 + g2;
    if (data1_numero < data2_numero) {
        return -1; // se lo spettacolo 1 è prima di quello 2 
    } else if (data1_numero > data2_numero) {
        return 1; // se lo spettacolo 1 è dopo quello 2 
    }
    return 0; // se sono uguali 
}

void cercaSpettacoloConPostiDisponibili (Spettacolo* spettacoli, int n) {
    Spettacolo* disponibili = (Spettacolo*) malloc(n * sizeof(Spettacolo));
    if (disponibili == NULL) {
        printf("Errore nell'allocazione della memoria.\n");
        return; 
    }
    int n_disp = 0;  
    for (int i = 0; i < n; i++) {
        if(spettacoli[i].posti_disponibili > 0) {
            disponibili[n_disp] = spettacoli[i]; 
            n_disp++; 
        }
    }
    if (n_disp == 0) {
        printf("Nessuno spettacolo trovato con posti disponibili.\n");
    } else {
        //Bubble sort per data in ordine cronologico crescente
        for (int i = 0; i < n_disp - 1; i++) {
            for (int j = 0; j < n_disp - i - 1; j++) {
                // Conversione della stringa della data in un numero intero (aaaammgg) da confrontare 
                int confronto = confrontaDate(disponibili[j].data_spettacolo, disponibili[j + 1].data_spettacolo);
                if (confronto > 0) {
                    // spettacolo j è dopo lo spettacolo j+1, quindi scambio 
                    Spettacolo temp = disponibili[j];
                    disponibili[j] = disponibili[j + 1];
                    disponibili[j + 1] = temp;
                }
            }
        }
        printf("SPETTACOLI CON POSTI DISPONIBILI: \n");
        stampaProgrammazSpettacoli(disponibili, n_disp);
    }
    free(disponibili); // Libero la memoria allocata per l'array di spettacoli disponibili
}

int cercaCliente (Cliente* clienti, int n, int codice) {
    for (int i = 0; i < n; i++) {
        if (clienti[i].codice_cliente == codice) {
            // il cliente già esiste, restituisco la sua posizione nell'array
            return i; 
        }
    }
    return -1; // se il cliente non esiste
}

int validaEmail (char email[]) {
    // Controlla che l'email contenga il carattere '@'
    if (strchr(email, '@') == NULL) {
        return 0; // Email non valida
    }
    return 1; // Email valida
}

void inserisciCliente (Cliente* clienti, int *n, int capacita) {
    if (*n >= capacita) {
        printf("Database clienti pieno!\n");
        // Usiamo realloc 
        clienti = (Cliente*) realloc(clienti, (capacita + 10) * sizeof(Cliente));
        if (clienti == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            return; 
        }
        capacita += 10; 
    }
    Cliente nuovo; 
    do {
    printf("Inserisci il codice del cliente: "); 
    scanf(" %d", &nuovo.codice_cliente);
    if (cercaCliente(clienti, *n , nuovo.codice_cliente) != -1) 
    {
        printf("Errore: codice gia' assegnato ad un altro cliente. Riprova.\n");
    }
    } while (cercaCliente(clienti, *n , nuovo.codice_cliente) != -1);
    while (getchar() != '\n');
    printf("Inserisci il nome del cliente: ");
    fgets(nuovo.nome, 51, stdin);
    nuovo.nome[strcspn(nuovo.nome, "\n")] = '\0';
    printf("Inserisci il cognome del cliente: ");
    fgets(nuovo.cognome, 51, stdin);
    nuovo.cognome[strcspn(nuovo.cognome, "\n")] = '\0';
    do {
        printf("Inserisci l'email del cliente: ");
        fgets(nuovo.email, 81, stdin);
        nuovo.email[strcspn(nuovo.email, "\n")] = '\0';
        // Controllo l'email
        if (validaEmail (nuovo.email) != 1)
        {
            printf("Errore: l'email inserita non e' valida. Riprova. \n");
        }
    } while (validaEmail(nuovo.email) != 1);
    do {
        printf("Inserisci la data di iscrizione del cliente (GG/MM/AAAA): ");
        scanf("%10s", nuovo.data_iscrizione);
        while (getchar() != '\n');
        // Controllo la data
        if (validaData (nuovo.data_iscrizione) != 1)
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(nuovo.data_iscrizione) != 1);
    clienti[*n] = nuovo;
    (*n)++; // incremento numero di clienti 
}

void stampaCliente_singolo (Cliente cliente) {
    printf("\n-----------------\n");
    printf("Codice: %d | Nome: %s | Cognome: %s | Email: %s | Data iscrizione: %s\n", 
        cliente.codice_cliente, cliente.nome, cliente.cognome, cliente.email, cliente.data_iscrizione);
}

void stampaClienti (Cliente* clienti, int n) {
    for (int i = 0; i < n; i++) {
        stampaCliente_singolo (clienti[i]);
    }
}

// --- Gestione prenotazione con liste ---
NodoPrenotazione* creaNodoPrenotazione(Prenotazione prenotazione) {
    NodoPrenotazione* nuovo = (NodoPrenotazione*) malloc(sizeof(NodoPrenotazione));
    if (nuovo == NULL) {
        printf("Errore nell'allocazione della memoria!\n");
        return NULL; 
    }
    nuovo->dati = prenotazione; 
    nuovo->next = NULL;
    return nuovo; 
}

NodoPrenotazione* inserisciInCodaPrenotazione(NodoPrenotazione* testa, Prenotazione prenotazione) {
    NodoPrenotazione* nuovo = creaNodoPrenotazione(prenotazione);
    if (testa == NULL) {
        return nuovo; 
    } 
    NodoPrenotazione* p = testa; 
    while (p->next != NULL) {
        p = p->next; 
    }
    p->next = nuovo; 
    return testa;
}

NodoAttesa* creaNodoAttesa(RichiestaAttesa richiesta) {
    NodoAttesa* nuovo = (NodoAttesa*) malloc(sizeof(NodoAttesa));
    if (nuovo == NULL) {
        printf("Errore nell'allocazione della memoria!\n");
        return NULL; 
    }
    nuovo->dati = richiesta; 
    nuovo->next = NULL;
    return nuovo; 
}

NodoAttesa* inserisciInCodaAttesa(NodoAttesa* testa, RichiestaAttesa richiesta) {
    NodoAttesa* nuovo = creaNodoAttesa(richiesta);
    if (testa == NULL) {
        return nuovo; 
    } 
    NodoAttesa* p = testa; 
    while (p->next != NULL) {
        p = p->next; 
    }
    p->next = nuovo; 
    return testa;
}

int cercaRichiestaAttesa(NodoAttesa* lista_attesa, int codice_cliente, int codice_spettacolo) {
    NodoAttesa* p = lista_attesa; 
    while(p != NULL) {
        if (p->dati.codice_cliente == codice_cliente && p->dati.codice_spettacolo == codice_spettacolo) {
            return 1; // richiesta di attesa già presente
        }
        p = p->next;
    }
    return 0; //richiesta di attesa non presente
}

NodoPrenotazione* registraPrenotazione (Spettacolo* spettacoli, int n_spettacoli, Cliente* clienti, int n_clienti, NodoPrenotazione* prenotazioni, int* codice_prenotaz, NodoAttesa** lista_attesa) {
    // restituisce la nuova testa della lista Prenotazioni 
    Prenotazione nuova; 
    int indice_spettacolo, indice_cliente;
    // Chiedo il codice dello spettacolo e verifico se esiste e se ci sono posti disponibili 
    do {
        printf("Inserisci il codice dello spettacolo: ");
        scanf("%d", &nuova.codice_spettacolo);
        while (getchar() != '\n');
        indice_spettacolo = cercaSpettacolo(spettacoli, n_spettacoli, nuova.codice_spettacolo);
        if (indice_spettacolo == -1) {
            printf("Errore: lo spettacolo con codice %d non esiste. Riprova.\n", nuova.codice_spettacolo);
        }
    } while (indice_spettacolo == -1);

    do {
        printf("Inserisci il codice del cliente: ");
        scanf("%d", &nuova.codice_cliente);
        while (getchar() != '\n');
        indice_cliente = cercaCliente(clienti, n_clienti, nuova.codice_cliente);
        if (indice_cliente == -1) {
            printf("Errore: il cliente con codice %d non esiste. Riprova.\n", nuova.codice_cliente);
        }
    } while (indice_cliente == -1);

    do {
        printf("Inserisci il numero di posti da prenotare: ");
        scanf("%d", &nuova.numero_posti);
        while (getchar() != '\n');
        if (nuova.numero_posti <= 0) 
        {
            printf("Errore: il numero di posti deve essere maggiore di zero. Riprova.\n"); 
        } else if (nuova.numero_posti > 10) {
            printf("Errore: il numero massimo di posti per prenotazione è 10. Riprova.\n");
        }
    } while (nuova.numero_posti <= 0 || nuova.numero_posti > 10);

    do {
        printf("Inserisci la data della prenotazione (GG/MM/AAAA): ");
        scanf("%10s", nuova.data_prenotazione); 
        while (getchar() != '\n');
        if (validaData(nuova.data_prenotazione) != 1) 
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(nuova.data_prenotazione) != 1);
    
    char scelta; 
    // CASO 1: posti disponibili sufficienti, quindi registro la prenotazione
    if (spettacoli[indice_spettacolo].posti_disponibili >= nuova.numero_posti) {
        nuova.importo_totale = nuova.numero_posti * spettacoli[indice_spettacolo].prezzo_biglietto; // calcolo l'importo totale
        spettacoli[indice_spettacolo].posti_disponibili -= nuova.numero_posti; // aggiorno i posti disponibili
        nuova.codice_prenotazione = *codice_prenotaz; // assegno il codice della prenotazione
        (*codice_prenotaz)++; // incremento il codice della prenotazione per la prossima prenotazione
        // creo un nuovo nodo nella lista delle prenotazioni e lo inserisco in coda 
        prenotazioni = inserisciInCodaPrenotazione(prenotazioni, nuova);
        printf("Prenotazione registrata correttamente!\n");
        printf("Codice prenotazione: %d\n", nuova.codice_prenotazione);
    } 
    // CASO 2: posti disponibili insufficienti, quindi chiedo se vuole essere agggiunto alla lista d'attesa
    else if (spettacoli[indice_spettacolo].posti_disponibili < nuova.numero_posti) {
        printf("Attenzione: i posti disponibili sono insufficienti per la prenotazione.\n");
        do {
            printf("Vuoi essere aggiunto alla lista d'attesa? [s/n]: ");
            scanf(" %c", &scelta); 
            while (getchar() != '\n');
            if (scelta == 's' || scelta == 'S') {
                if (cercaRichiestaAttesa(lista_attesa, nuova.codice_cliente, nuova.codice_spettacolo) == 1) {
                    printf("Sei gia' presente nella lista d'attesa per questo spettacolo.\n"); 
                } else {
                    printf("Sei stato aggiunto alla lista d'attesa.\n");
                    // Inserisci la richiesta di attesa nella lista
                    RichiestaAttesa richiesta; 
                    richiesta.codice_cliente = nuova.codice_cliente;
                    richiesta.codice_spettacolo = nuova.codice_spettacolo;
                    richiesta.numero_posti = nuova.numero_posti;
                    strcpy(richiesta.data_richiesta, nuova.data_prenotazione); 
                    *lista_attesa = inserisciInCodaAttesa(*lista_attesa, richiesta); 
                }
            } else if (scelta == 'n' || scelta == 'N') {
                printf("Prenotazione annullata.\n");
            } else {
                printf("Scelta non valida, riprova.\n");
            }
        } while (scelta != 's' && scelta != 'S' && scelta != 'n' && scelta != 'N');
    }
    return prenotazioni; // nuova testa della lista delle prenotazioni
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

    // Allocazione dinamica dell'array spettacoli
    Spettacolo* spettacoli = (Spettacolo*) malloc(capacita_spettacoli * sizeof(Spettacolo));
    if (spettacoli == NULL) {
        printf("Errore nell'allocazione della memoria.\n");
        return 0; 
    }
    int num_spettacoli = 0;

    // Allocazione dinamica dell'array clienti
    Cliente* clienti = (Cliente*) malloc(capacita_clienti * sizeof(Cliente));
    if (clienti == NULL) {
        printf("Errore nell'allocazione della memoria.\n");
        free(spettacoli); // Libero la memoria allocata per spettacoli prima di uscire
        return 0; 
    }
    int num_clienti = 0;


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
            case 3: 
            {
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
            {
                // Cerca spettacoli per genere
                printf("Inserisci il genere da cercare: ");
                char genere[51];
                scanf("%50s", genere);
                while (getchar() != '\n');
                printf("SPETTACOLI DEL GENERE: %s\n", genere);
                cercaGenere(spettacoli, num_spettacoli, genere);
                break; 
            }
            case 5: 
                // Spettacoli con posti disponibili ordinati per data in ordine cronologico crescente
                cercaSpettacoloConPostiDisponibili (spettacoli, num_spettacoli);
                break; 
            case 6: 
                // Inserisci nuovo cliente
                inserisciCliente(clienti, &num_clienti, capacita_clienti);
                break; 
            case 7: 
                // Visualizza tutti i clienti
                stampaClienti(clienti, num_clienti);
                break; 
            case 8: 
            {   // Cerca cliente per codice
                int ricerca; 
                printf("Inserisci il codice del cliente da cercare: ");
                scanf("%d", &ricerca);
                int index = cercaCliente(clienti, num_clienti, ricerca);
                if (index != -1) {
                    stampaCliente_singolo(clienti[index]);
                } else {
                    printf("Il cliente con codice %d non esiste.\n", ricerca);
                }
                break; 
            }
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