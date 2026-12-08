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

// --- FUNZIONI GENERICHE ---
int validaData (char data[]) {
    /* Funzione che verifica se la data inserita è valida: 
    restituisce 0 se non è valida, 1 se è valida */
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

int confrontaDate(char data1[], char data2[]) {
    int g1, m1, a1; 
    int g2, m2, a2; 
    sscanf(data1, "%d/%d/%d", &g1, &m1, &a1); 
    sscanf(data2, "%d/%d/%d", &g2, &m2, &a2); 
    int data1_numero = a1 * 10000 + m1 * 100 + g1;
    int data2_numero = a2 * 10000 + m2 * 100 + g2;
    if (data1_numero < data2_numero) {
        return -1; // se la data 1 è prima di quello 2 
    } else if (data1_numero > data2_numero) {
        return 1; // se la data 1 è dopo quella 2 
    }
    return 0; // se sono uguali 
}

void cleanBuffer () {
    while (getchar() != '\n');
}

// --- GESTIONE SPETTACOLI ---
int cercaSpettacolo (Spettacolo* spettacoli, int n, int codice) {

    for (int i = 0; i < n; i++) {
        if (spettacoli[i].codice_spettacolo == codice) {
            // lo spettacolo già esiste, restituisco la sua posizione nell'array
            return i; 
        }
    }
    return -1; // se lo spettacolo non esiste
}

void inserisciSpettacolo (Spettacolo** spettacoli, int *n, int *capacita) {
    if (*n >= *capacita) {
        printf("Capacita' massima raggiunta. Aumento la capacita' dell'array.\n");
        // Usiamo realloc 
        Spettacolo* temp = (Spettacolo*) realloc(*spettacoli, (*capacita + 10) * sizeof(Spettacolo));
        if (temp == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            return;
        }
        *spettacoli = temp; 
        *capacita += 10;
        printf("Capacita' array aumentata a %d.\n", *capacita);
    }
    // Dichiarazione nuova variabile spettacolo
    Spettacolo nuovo; 
    do {
    printf("Inserisci il codice dello spettacolo: ");
    scanf("%d", &nuovo.codice_spettacolo);
    cleanBuffer(); 
    // Controllo se il codice è univoco
    if (cercaSpettacolo(*spettacoli, *n , nuovo.codice_spettacolo) != -1) 
    {
        printf("Errore: codice gia' assegnato ad un altro spettacolo. Riprova.\n");
    }
    } while (cercaSpettacolo(*spettacoli, *n , nuovo.codice_spettacolo) != -1);
    printf("Inserisci il titolo dello spettacolo: ");
    fgets(nuovo.titolo, 101, stdin);
    nuovo.titolo[strcspn(nuovo.titolo, "\n")] = '\0';
    printf("Inserisci il genere dello spettacolo: ");
    fgets(nuovo.genere, 31, stdin);
    nuovo.genere[strcspn(nuovo.genere, "\n")] = '\0';
    do {
        printf("Inserisci la data dello spettacolo (GG/MM/AAAA): ");
        scanf("%10s", nuovo.data_spettacolo);
        cleanBuffer(); 
        // Controllo la data
        if (validaData (nuovo.data_spettacolo) != 1)
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(nuovo.data_spettacolo) != 1);
    
    do {
        printf("Inserisci il numero di posti totali: ");
        scanf("%d", &nuovo.posti_totali);
        cleanBuffer(); 
        // Controllo numero posti totali
        if (nuovo.posti_totali <= 0) {
            printf("La capienza della sala deve essere maggiore di zero. Riprova.\n");
        }
    } while (nuovo.posti_totali <= 0);
    nuovo.posti_disponibili = nuovo.posti_totali;
    do {
        printf("Inserisci il prezzo del biglietto: ");
        scanf("%f", &nuovo.prezzo_biglietto);
        cleanBuffer(); 
        // Controllo prezzo del biglietto
        if (nuovo.prezzo_biglietto <= 0) {
            printf("Il prezzo del biglietto deve essere maggiore di zero. Riprova.\n");
        }
    } while (nuovo.prezzo_biglietto <= 0);
    (*spettacoli)[*n] = nuovo; 
    (*n)++; // incremento numero di spettacoli
    printf("Spettacolo inserito correttamente!\n");
} 

void stampaSpettacolo_singolo (Spettacolo* spett) {

    printf("-----------------\n");
    printf("Codice: %d | Titolo: %s | Genere: %s |", spett->codice_spettacolo, spett->titolo, spett->genere);
    printf(" Data: %s | Posti totali: %d | Posti disponibili: %d | Prezzo biglietto: %.2f\n", 
        spett->data_spettacolo, spett->posti_totali, spett->posti_disponibili, spett->prezzo_biglietto);
}

void trovaSpettacolo (Spettacolo* spettacoli, int num_spettacoli) {
    int ricerca; 
    // Cerca spettacolo per codice
    printf("Inserisci il codice dello spettacolo da cercare: ");
    scanf("%d", &ricerca);
    cleanBuffer(); 
    int index = cercaSpettacolo(spettacoli, num_spettacoli, ricerca);
    if (index != -1) {
        stampaSpettacolo_singolo(&spettacoli[index]);
    } else {
        printf("Lo spettacolo con codice %d non esiste.\n", ricerca);
    }
}

void stampaProgrammazSpettacoli (Spettacolo* spettacoli, int n) {

    if (n == 0) {
        printf("Non ci sono spettacoli registrati.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        stampaSpettacolo_singolo (&spettacoli[i]);
    }
}

void cercaGenere (Spettacolo* spettacoli, int n) {
    printf("Inserisci il genere da cercare: ");
    char genere[51];
    fgets(genere, 51, stdin);
    genere[strcspn(genere, "\n")] = '\0'; 
    int trovato = 0; 
    printf("SPETTACOLI DEL GENERE: %s\n", genere);
    for (int i = 0; i < n; i++) {
        if (strcmp(spettacoli[i].genere, genere) == 0) {
            stampaSpettacolo_singolo(&spettacoli[i]);
            trovato = 1; 
        }
    }
    if (trovato != 1) {
        printf("Nessuno spettacolo trovato per il genere '%s'.\n", genere);
    }
}

void cercaSpettacoloConPostiDisponibili (Spettacolo* spettacoli, int n) {
    
    if (n == 0) {
        printf("Non ci sono spettacoli registrati.\n");
        return;
    }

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

// --- GESTIONE CLIENTI ---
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

void inserisciCliente (Cliente** clienti, int *n, int *capacita) {

    if (*n >= *capacita) {
        printf("Capacita' massima raggiunta. Aumento la capacita' dell'array.\n");
        // Usiamo realloc 
        Cliente* temp = (Cliente*) realloc(*clienti, (*capacita + 10) * sizeof(Cliente));
        if (temp == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            return; 
        }
        *clienti = temp;
        *capacita += 10; 
        printf("Capacita' array aumentata a %d.\n", *capacita);
    }
    Cliente nuovo; 
    do {
    printf("Inserisci il codice del cliente: "); 
    scanf(" %d", &nuovo.codice_cliente);
    cleanBuffer(); 
    if (cercaCliente(*clienti, *n , nuovo.codice_cliente) != -1) 
    {
        printf("Errore: codice gia' assegnato ad un altro cliente. Riprova.\n");
    }
    } while (cercaCliente(*clienti, *n , nuovo.codice_cliente) != -1);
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
        cleanBuffer(); 
        // Controllo la data
        if (validaData (nuovo.data_iscrizione) != 1)
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(nuovo.data_iscrizione) != 1);
    (*clienti)[*n] = nuovo;
    (*n)++; // incremento numero di clienti 
}

void stampaCliente_singolo (Cliente* cliente) {

    printf("\n-----------------\n");
    printf("Codice: %d | Nome: %s | Cognome: %s | Email: %s | Data iscrizione: %s\n", 
        cliente->codice_cliente, cliente->nome, cliente->cognome, cliente->email, cliente->data_iscrizione);
}

void trovaCliente (Cliente* clienti, int num_clienti) {
    int ricerca; 
    printf("Inserisci il codice del cliente da cercare: ");
    scanf("%d", &ricerca);
    cleanBuffer(); 
    int index = cercaCliente(clienti, num_clienti, ricerca);
    if (index != -1) {
        stampaCliente_singolo(&clienti[index]);
    } else {
        printf("Il cliente con codice %d non esiste.\n", ricerca);
    }
}

void stampaClienti (Cliente* clienti, int n) {

    if (n == 0) {
        printf("Non ci sono clienti registrati.\n");
    }
    for (int i = 0; i < n; i++) {
        stampaCliente_singolo (&clienti[i]);
    }
}

// --- GESTIONE DELLE PRENOTAZIONI CON LISTE ---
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

NodoPrenotazione* inserisciInCodaPrenotazione(NodoPrenotazione* testa, Prenotazione prenotazione, int* successo) {
    *successo = 0; // 0 inserimento fallito, 1 riuscito
    NodoPrenotazione* nuovo = creaNodoPrenotazione(prenotazione);
    if (nuovo == NULL) {
        printf("Errore nella creazione del nodo della prenotazione.\n");
        return testa; 
    }
    if (testa == NULL) {
        *successo = 1; 
        return nuovo; 
    } 
    NodoPrenotazione* p = testa; 
    while (p->next != NULL) {
        p = p->next; 
    }
    p->next = nuovo; 
    *successo = 1; 
    return testa;
}

NodoPrenotazione* cercaPrenotazione(NodoPrenotazione* prenotazioni, int codice_prenotazione) {
    NodoPrenotazione* p = prenotazioni; 
    while (p != NULL) {
        if (p->dati.codice_prenotazione == codice_prenotazione) {
            return p; // prenotazione esistente
        }
        p = p->next; 
    }
    return NULL; // prenotazione non esistente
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

NodoAttesa* inserisciInCodaAttesa(NodoAttesa* testa, RichiestaAttesa richiesta, int* successo) {
    *successo = 0; 

    NodoAttesa* nuovo = creaNodoAttesa(richiesta);
    if (nuovo == NULL) {
        printf("Errore nella creazione del nodo della prenotazione.\n");
        return testa; 
    }
    if (testa == NULL) {
        *successo = 1; 
        return nuovo; 
    } 
    NodoAttesa* p = testa; 
    while (p->next != NULL) {
        p = p->next; 
    }
    p->next = nuovo; 
    *successo = 1; 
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

int richiediSpettacolo (Spettacolo* spettacoli, int num_spettacoli, int* codice_spettacolo) {
    
    printf("Inserisci il codice dello spettacolo: ");
    scanf("%d", codice_spettacolo);
    cleanBuffer(); 
    int indice_spettacolo = cercaSpettacolo(spettacoli, num_spettacoli, *codice_spettacolo);
    if (indice_spettacolo == -1) {
        printf("Errore: lo spettacolo con codice %d non esiste.\n", *codice_spettacolo);
        printf("Impossibile registrare la prenotazione.\n");
        return -1; 
    }
    return indice_spettacolo; 
}

int richiediCliente (Cliente** clienti, int* n_clienti, int* capacita_clienti, int* codice_cliente) {
    int indice_cliente;
    do {
        printf("Inserisci il codice del cliente: ");
        scanf("%d", codice_cliente); //non metto la & perchè è già un puntatore
        cleanBuffer(); 
        indice_cliente = cercaCliente(*clienti, *n_clienti, *codice_cliente);
        if (indice_cliente == -1) {
            printf("Errore: il cliente con codice %d non esiste. Riprova.\n", *codice_cliente);
            char inserisci; 
            do {
                printf("Vuoi inserire un nuovo cliente? [s/n]");
                scanf(" %c", &inserisci);
                cleanBuffer(); 
                if (inserisci == 's' || inserisci == 'S') {
                    inserisciCliente(clienti, n_clienti, capacita_clienti);
                } else if (inserisci == 'n' || inserisci == 'N') {
                    printf("Impossibile registrare una prenotazione con un cliente inesistente.\n");
                    return -1; 
                } else {
                    printf("Scelta non valida, riprova.\n");
                }
            } while (inserisci != 's' && inserisci != 'S');
        }
    } while (indice_cliente == -1);
    return indice_cliente; 
}

int richiediNumeroPosti() {
    int numero_posti = 0; 
    do {
        printf("Inserisci il numero di posti da prenotare (1-10): ");
        scanf("%d", &numero_posti);
        cleanBuffer(); 
        if (numero_posti <= 0) 
        {
            printf("Errore: il numero di posti deve essere maggiore di zero. Riprova.\n"); 
        } else if (numero_posti > 10) {
            printf("Errore: il numero massimo di posti per prenotazione e' 10. Riprova.\n");
        }
    } while (numero_posti <= 0 || numero_posti > 10);
    return numero_posti; 
}

void richiediDataPrenotazione(char* data_prenotazione) {
    do {
        printf("Inserisci la data della prenotazione (GG/MM/AAAA): ");
        scanf("%10s", data_prenotazione); 
        cleanBuffer(); 
        if (validaData(data_prenotazione) != 1) 
        {
            printf("Errore: la data inserita non e' valida. Riprova. \n");
        }
    } while (validaData(data_prenotazione) != 1);
}

NodoPrenotazione* confermaPrenotazione(NodoPrenotazione* prenotazioni, Prenotazione nuova, Spettacolo* spettacoli, int indice_spettacolo, int* codice_prenotaz) {
    nuova.importo_totale = nuova.numero_posti * spettacoli[indice_spettacolo].prezzo_biglietto; // calcolo l'importo totale
    nuova.codice_prenotazione = *codice_prenotaz; // assegno il codice della prenotazione
    
    // creo un nuovo nodo nella lista delle prenotazioni e lo inserisco in coda 
    int successo; 
    prenotazioni = inserisciInCodaPrenotazione(prenotazioni, nuova, &successo);
    // Controllo se la creazione e l'inserimento sono andati a buon fine
    if (successo == 0) {
        printf("Errore: impossibile registrare la prenotazione.\n");
        return prenotazioni; 
    }

    spettacoli[indice_spettacolo].posti_disponibili -= nuova.numero_posti; // aggiorno i posti disponibili
    (*codice_prenotaz)++; // incremento il codice della prenotazione per la prossima prenotazione
    
    printf("Prenotazione registrata correttamente!\n");
    printf("Codice prenotazione: %d\n", nuova.codice_prenotazione);
    return prenotazioni; 
}

void gestisciListaAttesa (NodoAttesa** lista_attesa, Prenotazione nuova) {
    char scelta; 
    printf("Attenzione: i posti disponibili sono insufficienti per la prenotazione.\n");
        do {
            printf("Vuoi essere aggiunto alla lista d'attesa? [s/n]: ");
            scanf(" %c", &scelta); 
            cleanBuffer(); 
            if (scelta == 's' || scelta == 'S') {
                if (cercaRichiestaAttesa(*lista_attesa, nuova.codice_cliente, nuova.codice_spettacolo) == 1) {
                    printf("Sei gia' presente nella lista d'attesa per questo spettacolo.\n"); 
                } else {
                    // Inserisci la richiesta di attesa nella lista
                    RichiestaAttesa richiesta; 
                    richiesta.codice_cliente = nuova.codice_cliente;
                    richiesta.codice_spettacolo = nuova.codice_spettacolo;
                    richiesta.numero_posti = nuova.numero_posti;
                    strcpy(richiesta.data_richiesta, nuova.data_prenotazione); 
                    int successo; 

                    *lista_attesa = inserisciInCodaAttesa(*lista_attesa, richiesta, &successo);
                    if (successo == 1) {
                        printf("Sei stato aggiunto alla lista d'attesa.\n");
                    } else {
                        printf("Errore: impossibile aggiungerti alla lista d'attesa.\n");

                    }
                }
            } else if (scelta == 'n' || scelta == 'N') {
                printf("Prenotazione annullata.\n");
            } else {
                printf("Scelta non valida, riprova.\n");
            }
        } while (scelta != 's' && scelta != 'S' && scelta != 'n' && scelta != 'N');
}

NodoPrenotazione* registraPrenotazione (Spettacolo* spettacoli, int n_spettacoli, Cliente** clienti, int* n_clienti, int* capacita_clienti, NodoPrenotazione* prenotazioni, int* codice_prenotaz, NodoAttesa** lista_attesa) {
    // restituisce la nuova testa della lista Prenotazioni 
    Prenotazione nuova; 
    int indice_spettacolo, indice_cliente;
    
    printf("Prima di inserire una prenotazione devi inserire lo spettacolo e il cliente nel database!!!\n");

    // Chiedo il codice dello spettacolo e verifico se esiste 
    indice_spettacolo = richiediSpettacolo(spettacoli, n_spettacoli, &nuova.codice_spettacolo);
    if (indice_spettacolo == -1) return prenotazioni; 

    // Chiedo il codice del cliente e verifico se esiste 
    indice_cliente = richiediCliente(clienti, n_clienti, capacita_clienti, &nuova.codice_cliente);
    if (indice_cliente == -1) return prenotazioni; 

    // Chiedo il numero di posti 
    nuova.numero_posti = richiediNumeroPosti(); 
    
    // Chiedo la data della prenotazione 
    richiediDataPrenotazione(nuova.data_prenotazione);
   if (confrontaDate(nuova.data_prenotazione, spettacoli[indice_spettacolo].data_spettacolo) == 1) 
   {
    printf("Errore: impossibile registrare una prenotazione per uno spettacolo passato.\n");
    return prenotazioni;
   }

    // CASO 1: posti disponibili sufficienti, quindi registro la prenotazione
    if (spettacoli[indice_spettacolo].posti_disponibili >= nuova.numero_posti) {
       prenotazioni = confermaPrenotazione(prenotazioni, nuova, spettacoli, indice_spettacolo, codice_prenotaz);
    } 
    // CASO 2: posti disponibili insufficienti, quindi chiedo se vuole essere agggiunto alla lista d'attesa
    else {
        gestisciListaAttesa(lista_attesa, nuova); 
        
    }
    return prenotazioni; // nuova testa della lista delle prenotazioni
}   

NodoPrenotazione* eliminaNodoPrenotazione (NodoPrenotazione* prenotazioni, int codice) {
    if (prenotazioni == NULL) return NULL; 

    NodoPrenotazione* p = prenotazioni; 
    NodoPrenotazione* prec = NULL; 

    while (p != NULL && p->dati.codice_prenotazione != codice) {
        prec = p; 
        p = p->next;
    }

    if (p == NULL) return prenotazioni; // codice non trovato 

    if (prec == NULL) {
        // il nodo da eliminare è la testa
        NodoPrenotazione* nuovaTesta = prenotazioni->next; 
        free(prenotazioni); 
        return nuovaTesta;
    } else {
        // nodo nel mezzo o nella coda 
        prec->next = p->next; 
        free(p);
        return prenotazioni; 
    }
}


NodoAttesa* eliminaNodoAttesa (NodoAttesa* lista_attesa, int codice_cliente, int codice_spettacolo) {
    if (lista_attesa == NULL) return NULL; 

    NodoAttesa* p = lista_attesa; 
    NodoAttesa* prec = NULL; 

    while (p != NULL && (p->dati.codice_spettacolo != codice_spettacolo || p->dati.codice_cliente != codice_cliente)) {
        prec = p; 
        p = p->next;
    }

    if (p == NULL) return lista_attesa; // codice non trovato 

    if (prec == NULL) {
        // il nodo da eliminare è la testa
        NodoAttesa* nuovaTesta = lista_attesa->next; 
        free(lista_attesa); 
        return nuovaTesta;
    } else {
        // nodo nel mezzo o nella coda 
        prec->next = p->next; 
        free(p);
        return lista_attesa; 
    }
}

NodoPrenotazione* promuoviDaListaAttesa (NodoPrenotazione* prenotazioni, Spettacolo* spettacoli, NodoAttesa** lista_attesa, int num_spettacoli, int codice_spettacolo, int indice_spettacolo, int* codice_prenotaz) {

    NodoAttesa* temp = *lista_attesa;

    while (temp != NULL && spettacoli[indice_spettacolo].posti_disponibili > 0) {

        NodoAttesa* successivo = temp->next;

        if (temp->dati.codice_spettacolo == codice_spettacolo &&
            temp->dati.numero_posti <= spettacoli[indice_spettacolo].posti_disponibili) {

            Prenotazione nuova;

            nuova.codice_cliente = temp->dati.codice_cliente;
            nuova.codice_prenotazione = *codice_prenotaz;
            nuova.codice_spettacolo = temp->dati.codice_spettacolo;
            nuova.numero_posti = temp->dati.numero_posti;
            nuova.importo_totale = nuova.numero_posti * spettacoli[indice_spettacolo].prezzo_biglietto;
            strcpy(nuova.data_prenotazione, temp->dati.data_richiesta);
            int successo; 
            prenotazioni = inserisciInCodaPrenotazione(prenotazioni, nuova, &successo);
            if (successo == 0) {
                printf("Errore: impossibile promuovere la prenotazione dalla lista d'attesa.\n");
            } else {
            spettacoli[indice_spettacolo].posti_disponibili -= nuova.numero_posti;
            (*codice_prenotaz)++;

            int codice_cliente = temp->dati.codice_cliente;
            *lista_attesa = eliminaNodoAttesa(*lista_attesa, codice_cliente, codice_spettacolo);

            printf("La prenotazione %d e' stata effettuata!\n", nuova.codice_prenotazione);
            }
        }
        temp = successivo;
    }

    return prenotazioni;
}

NodoPrenotazione* annullaPrenotazione (NodoPrenotazione* prenotazioni,  Spettacolo* spettacoli, NodoAttesa** lista_attesa, int num_spettacoli, int* codice_prenotaz) {
    int codice_da_annullare;
    printf("Inserisci il codice della prenotazione da annullare: ");
    scanf("%d", &codice_da_annullare); 
    cleanBuffer(); 
    
    // Trovo la prenotazione da annullare: 
    NodoPrenotazione* p = cercaPrenotazione(prenotazioni, codice_da_annullare); 
    if (p == NULL) {
        printf("Errore: la prenotazione con codice %d non esiste.\n", codice_da_annullare);
        return prenotazioni;
    }
    
    // Salvo i dati che mi servono prima di eliminare la prenotazione
    int codice_spettacolo = p->dati.codice_spettacolo; 
    int numero_posti_da_liberare = p->dati.numero_posti;

    // incremento posti disponibili dello spettacolo della prenotazione
    int i = cercaSpettacolo(spettacoli, num_spettacoli, codice_spettacolo);
    if (i == -1) {
        printf("Spettacolo non trovato.\n");
        return prenotazioni; 
    } else {
        spettacoli[i].posti_disponibili += numero_posti_da_liberare;
    }

    printf("Prenotazione %d annullata: liberati %d posti.\n", codice_da_annullare, numero_posti_da_liberare);
    
    // Gestione lista d'attesa 
    prenotazioni = promuoviDaListaAttesa(prenotazioni, spettacoli, lista_attesa, num_spettacoli, codice_spettacolo, i, codice_prenotaz);

    // Elimino il nodo dalla lista gestendo i tre casi 
    prenotazioni = eliminaNodoPrenotazione (prenotazioni, codice_da_annullare);
    return prenotazioni; 
}

void visualizzaPrenotazioni (NodoPrenotazione* prenotazioni, Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti) {
    
    if (prenotazioni == NULL) {
        printf("Lista delle prenotazioni vuota.\n");
        return; 
    }

    NodoPrenotazione* p = prenotazioni; 
    printf("\n === PRENOTAZIONI ===\n");
    while (p != NULL) {
        printf("\nCodice prenotazione: %d\n", p->dati.codice_prenotazione);
        int i = cercaSpettacolo(spettacoli, num_spettacoli, p->dati.codice_spettacolo);
        if (i != -1) { 
            printf("Spettacolo: %s\n", spettacoli[i].titolo); 
        }
        int j = cercaCliente(clienti, num_clienti, p->dati.codice_cliente);
        if (j != -1) {
            printf("Cliente: %s %s\n", clienti[j].nome, clienti[j].cognome); 
        }
        printf("Numero posti: %d\nImporto: %.2f\nData: %s\n", p->dati.numero_posti, p->dati.importo_totale, p->dati.data_prenotazione);
        printf("----------------------------------------\n");
        p = p->next; 
    }
}

void stampaSingolaPrenotazione (NodoPrenotazione* p) {

    printf("Prenotazione: %d | Cliente: %d | Spettacolo: %d | Posti: %d | Data: %s | Importo: %.2f\n", 
        p->dati.codice_prenotazione, p->dati.codice_cliente, p->dati.codice_spettacolo, p->dati.numero_posti, p->dati.data_prenotazione, p->dati.importo_totale);
    printf("\n------------\n");
}

void visualizzaPrenotazioniCliente (NodoPrenotazione* prenotazioni, Cliente* clienti, int num_clienti) {
    int codice_cliente; 
    printf("Inserisci il codice del cliente di cui vuoi visualizzare le prenotazioni: ");
    scanf("%d", &codice_cliente);
    cleanBuffer(); 
    int j = cercaCliente(clienti, num_clienti, codice_cliente);
    if (j == -1) {
        printf("Cliente non trovato.\n");
        return; 
    } 
    NodoPrenotazione* p = prenotazioni; 
    float totale_spesa = 0.0;
    int esiste_prenotaz = 0; 

    while (p != NULL) {
        if (p->dati.codice_cliente == codice_cliente) 
        {
            stampaSingolaPrenotazione (p);
            totale_spesa += p->dati.importo_totale;
            esiste_prenotaz = 1; 
        }
        p = p->next; 
    }

    if (esiste_prenotaz == 0) {
        printf("Il cliente %d non ha effettuato prenotazioni.\n", codice_cliente);
    } else {
        printf("L'importo totale speso dal cliente e' %.2f euro\n", totale_spesa);
    }
}

void visualizzaPrenotazioniSpettacolo (NodoPrenotazione* prenotazioni, Spettacolo* spettacoli, int num_spettacoli) {
    int codice_spettacolo; 
    printf("Inserisci il codice dello spettacolo di cui vuoi visualizzare le prenotazioni: ");
    scanf("%d", &codice_spettacolo);
    cleanBuffer(); 
    int i = cercaSpettacolo(spettacoli, num_spettacoli, codice_spettacolo);
    if (i == -1) {
        printf("Spettacolo non trovato.\n");
        return;
    } 
    NodoPrenotazione* p = prenotazioni; 
    float incasso = 0.0; 
    int posti_occupati = 0; 
    int esiste_prenotaz = 0; 

    while (p != NULL) {
        if (p->dati.codice_spettacolo == codice_spettacolo) 
        {
            stampaSingolaPrenotazione (p);
            incasso += p->dati.importo_totale;
            posti_occupati += p->dati.numero_posti;
            esiste_prenotaz = 1; 
        }
        p = p->next; 
    }

    if (esiste_prenotaz == 0) {
        printf("Non ci sono prenotazioni per lo spettacolo %d.\n", codice_spettacolo);
    } else {
        printf("L'incasso totale e' di %.2f euro\n", incasso);
        printf("Il numero di posti prenotati e' %d\n", posti_occupati);
    }
}

void visualizzaAttesa (NodoAttesa* lista_attesa, Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti) {
    if (lista_attesa == NULL) {
        printf("Lista d'attesa vuota.\n");
        return; 
    }

    NodoAttesa* p = lista_attesa; 
    printf("\n === LISTA D'ATTESA ===\n");
    while (p != NULL) {
        int i = cercaSpettacolo(spettacoli, num_spettacoli, p->dati.codice_spettacolo);
        if (i != -1) { 
            printf("Spettacolo: %s\n", spettacoli[i].titolo); 
        }
        int j = cercaCliente(clienti, num_clienti, p->dati.codice_cliente);
        if (j != -1) {
            printf("Cliente: %s %s\n", clienti[j].nome, clienti[j].cognome); 
        }
        printf("Numero posti richiesti: %d\nData: %s\n", p->dati.numero_posti, p->dati.data_richiesta);
        printf("----------------------------------------\n");
        p = p->next; 
    }
}

void liberaListaPrenotazioni (NodoPrenotazione* prenotazioni) {
    NodoPrenotazione *p = prenotazioni; 
    while (p != NULL) {
        NodoPrenotazione* temp = p; 
        p = p->next;
        free(temp); 
    }
}

void liberaListaAttesa (NodoAttesa* lista_attesa) {
    NodoAttesa *p = lista_attesa; 
    while (p != NULL) {
        NodoAttesa* temp = p; 
        p = p->next;
        free(temp); 
    }
}

int contaNodiPrenotazione (NodoPrenotazione* prenotazioni) {
    // restituisce 0 se la lista è vuota, il numero dei nodi altrimenti
    int count = 0; 
    NodoPrenotazione* p = prenotazioni;  
    while (p != NULL) {
        count++; 
        p = p->next;
    }
    return count;
}

int contaNodiAttesa (NodoAttesa* lista_attesa) {
    // restituisce 0 se la lista è vuota, il numero dei nodi altrimenti
    int count = 0; 
    NodoAttesa* p = lista_attesa;  
    while (p != NULL) {
        count++; 
        p = p->next;
    }
    return count;
}

/*--- STATISTICHE GENERALI ---*/
void migliorSpettacolo (Spettacolo* spettacoli, int num_spettacoli) {
    if (num_spettacoli == 0)
    {
        printf("Non ci sono spettacoli registrati.\n");
        return; 
    }
    int posti_topSpettacolo = spettacoli[0].posti_totali - spettacoli[0].posti_disponibili; 
    Spettacolo topSpettacolo = spettacoli[0];  
    for (int i = 1; i < num_spettacoli; i++) {
        int posti_prenotati = spettacoli[i].posti_totali - spettacoli[i].posti_disponibili;
        if (posti_prenotati > posti_topSpettacolo) {
            posti_topSpettacolo = posti_prenotati; 
            topSpettacolo = spettacoli[i]; 
        }
    }
    printf("Lo spettacolo piu' prenotato e' %s\n", topSpettacolo.titolo);
}

float percMediaOccupazSale (Spettacolo* spettacoli, int num_spettacoli) {
    if (num_spettacoli == 0)
    {
        printf("Non ci sono spettacoli registrati.\n");
        return 0.0; 
    }

    float somma_percentuali = 0; 

    for (int i = 0; i < num_spettacoli; i++) {
        float percentuale = ((float) (spettacoli[i].posti_totali - spettacoli[i].posti_disponibili) / spettacoli[i].posti_totali) *100; 
        somma_percentuali += percentuale; 
    }

    float media_occupazione = somma_percentuali / num_spettacoli;
    return media_occupazione; 
}

void statisticheGenerali (Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti, NodoPrenotazione* prenotazioni, NodoAttesa* lista_attesa) {
    printf("Numero di spettacoli nel cartellone: %d\n", num_spettacoli);

    int tot_posti_disp = 0; 
    for (int i = 0; i < num_spettacoli; i++) {
        tot_posti_disp += spettacoli[i].posti_disponibili;
    }
    printf("Totale posti ancora disponibili (su tutti gli spettacoli): %d\n", tot_posti_disp);

    printf("Numero di clienti registrati: %d\n", num_clienti);

    NodoPrenotazione* p = prenotazioni; 
    float incasso_tot = 0.0; 
    while (p != NULL) {
        incasso_tot += p->dati.importo_totale;
        p = p->next; 
    }
    printf("Numero di prenotazioni: %d\n", contaNodiPrenotazione(prenotazioni));
    printf("Numero di richieste in attesa: %d\n", contaNodiAttesa(lista_attesa));

    printf("Incasso totale: %.2f euro\n",incasso_tot);

    migliorSpettacolo (spettacoli, num_spettacoli);
    
    printf("Percentuale media di occupazione delle sale: %.2f %%\n", percMediaOccupazSale(spettacoli, num_spettacoli));
}

void spettacoliPerGenere (Spettacolo* spettacoli, int num_spettacoli) {

    if (num_spettacoli == 0) {
        printf("Non ci sono spettacoli in programma.\n");
        return;
    }
    // Alloco dinamicamente un array per segnare se un genere è già stato considerato o no 
    int *considerato = malloc(num_spettacoli * sizeof(int)); 

    if (considerato == NULL) {
        printf("Errore nell'allocazione di memoria.\n");
        return;
    }
    // inizializzo a 0 tutti gli elementi 
    for (int i = 0; i < num_spettacoli; i++) {
        considerato[i] = 0;  
    }
    // Scorro l'array degli spettacoli 
    for (int i = 0; i < num_spettacoli; i++) {
        if (considerato[i] == 0) {
            // Se non è stato considerato scorro tutti gli spettacoli e vedo se sono dello stesso genere
            int count = 0; 
            for (int j = i; j < num_spettacoli; j++) {
                if (strcmp(spettacoli[j].genere, spettacoli[i].genere) == 0) {
                    count ++; 
                    considerato[j] = 1; // il genere dello spettacolo j-esimo è stato considerato
                }
            }
            printf("%s : %d spettacoli\n", spettacoli[i].genere, count);
        }
    }
    // Deallocazione memoria
    free(considerato);
}

void top5SpettacoliPerIncasso (Spettacolo* spettacoli, int num_spettacoli, NodoPrenotazione* prenotazioni) {
    if (num_spettacoli == 0) {
        printf("Non ci sono spettacoli in programma.\n");
        return; 
    }

    // Dichiaro una struttura locale 
    typedef struct SpettacoliPerIncasso {
        int indice; 
        float incasso; 
    } SpettacoliPerIncasso;

    // Alloco dinamicamente array in cui salvo le strutture 
    SpettacoliPerIncasso *spett = malloc(num_spettacoli * sizeof(SpettacoliPerIncasso));
    
    if (spett == NULL) {
        printf("Errore nell'allocazione della memoria.\n");
        return;
    }
    // Inizializzo l'array con i dati delle strutture
    for (int i = 0; i < num_spettacoli; i++) {
        spett[i].incasso = 0; 
        spett[i].indice = i; 
    } 

    // Calcolo l'incasso di ogni spettacolo 
    for (int i = 0; i < num_spettacoli; i++) {
        NodoPrenotazione *p = prenotazioni; 
        while (p != NULL) {
            if (p->dati.codice_spettacolo == spettacoli[i].codice_spettacolo) {
                spett[i].incasso += p->dati.importo_totale;
            }
            p = p->next; 
        }
    }

    // Ordino con bubble sort in ordine decrescente rispetto agli incassi 
    SpettacoliPerIncasso temp; 
    for (int i = 0; i < num_spettacoli - 1; i++) {
        for (int j = 0; j < num_spettacoli - 1 - i; j++) {
            if (spett[j].incasso < spett[j + 1].incasso) {
                temp = spett[j];
                spett[j] = spett[j+1];
                spett[j+1] = temp; 
            }
        }
    }

    // Stampo i risultati
    int n = 5; 
    if (num_spettacoli < 5) n = num_spettacoli; 
    for (int i = 0; i < n; i++) {
        printf("%d posto: \n", i + 1);
        stampaSpettacolo_singolo (&spettacoli[spett[i].indice]);
        printf("Incasso totale: %.2f\n", spett[i].incasso);
    }

    free(spett); // deallocazione della memoria
}

/*--- GESTIONE FILE ---*/
int salvaSpettacoli (Spettacolo* spettacoli, int num_spettacoli) { //restituisce 1 se è andato a buon fine, altrimenti 0
    FILE *fp;

    fp = fopen("spettacoli.dat", "wb");

    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }
    // Scrivo il numero di spettacoli 
    if (fwrite(&num_spettacoli, sizeof(int), 1, fp) != 1) {
        printf("Errore nel salvataggio  nel file del numero di spettacoli.\n");
        fclose(fp); 
        return 0; 
    }
    // Scrivo l'array degli spettacoli 
    if (fwrite(spettacoli, sizeof(Spettacolo), num_spettacoli, fp) != num_spettacoli) {
        printf("Errore nel salvataggio degli spettacoli.\n");
        fclose(fp); 
        return 0; 
    }

    fclose(fp); 
    return 1; 
}

int salvaClienti (Cliente* clienti, int num_clienti) {
    FILE *fp;

    fp = fopen("clienti.dat", "wb");

    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }
    // Scrivo il numero di spettacoli 
    if (fwrite(&num_clienti, sizeof(int), 1, fp) != 1) {
        printf("Errore nel salvataggio  nel file del numero di clienti.\n");
        fclose(fp); 
        return 0; 
    }
    // Scrivo l'array degli spettacoli 
    if (fwrite(clienti, sizeof(Cliente), num_clienti, fp) != num_clienti) {
        printf("Errore nel salvataggio dei clienti.\n");
        fclose(fp); 
        return 0; 
    }

    fclose(fp); 
    return 1; 
}

int salvaPrenotazioni (NodoPrenotazione* prenotazioni) {
    FILE *fp; 
    fp = fopen("prenotazioni.dat", "wb");

    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }

    // Conto il numero di prenotazioni
    int count = contaNodiPrenotazione(prenotazioni); 

    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        printf("Errore nel salvataggio del numero di prenotazioni.\n");
        fclose(fp); 
        return 0;
    }

    NodoPrenotazione *p = prenotazioni; 
    while (p != NULL) {
        if (fwrite(&p->dati, sizeof(Prenotazione), 1, fp) != 1) {
            printf("Errore nel salvataggio delle prenotazioni.\n");
            fclose(fp); 
            return 0; 
        }
        p = p->next;
    }

    fclose(fp); 
    return 1; 
}

int salvaAttesa (NodoAttesa* lista_attesa) {
    FILE *fp; 
    fp = fopen("attesa.dat", "wb");

    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }

    // Conto il numero di richieste 
    int count = contaNodiAttesa(lista_attesa); 

    if (fwrite(&count, sizeof(int), 1, fp) != 1) {
        printf("Errore nel salvataggio del numero di richieste di attesa.\n");
        fclose(fp); 
        return 0;
    }

    NodoAttesa *p = lista_attesa; 
    while (p != NULL) {
        if (fwrite(&p->dati, sizeof(RichiestaAttesa), 1, fp) != 1) {
            printf("Errore nel salvataggio delle richieste di attesa.\n");
            fclose(fp); 
            return 0; 
        }
        p = p->next;
    }

    fclose(fp); 
    return 1; 
}

void salvaFileBinario (Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti, NodoPrenotazione* prenotazioni, NodoAttesa* lista_attesa) {
    int salvataggio = 1; // riuscito = 1; non riuscito = 0
    if (salvaSpettacoli (spettacoli, num_spettacoli) == 0) salvataggio = 0; 
    if (salvaClienti (clienti, num_clienti) == 0) salvataggio = 0;
    if (salvaPrenotazioni (prenotazioni) == 0) salvataggio = 0;
    if (salvaAttesa (lista_attesa) == 0) salvataggio = 0; 

    if (salvataggio == 1) {
        printf("Salvataggio avvenuto con successo!\n");
    } else {
        printf("Ci sono stati errori durante il salvataggio.\n");
    }
}

int caricaSpettacoli (Spettacolo** spettacoli, int *num_spettacoli, int *capacita_spettacoli) { //restituisce 1 se è andato a buon fine, altrimenti 0
    // Do in input i puntatori perchè devo cambiare i valori delle variabili nel main e non solo nella funzione locale
    FILE *fp;

    fp = fopen("spettacoli.dat", "rb");

    if (fp == NULL) {
        printf("File 'spettacoli.dat' non trovato.\n");
        return 0;
    }
    // Leggo il numero di spettacoli 
    if (fread(num_spettacoli, sizeof(int), 1, fp) != 1) {
        printf("Errore nella lettura del numero di spettacoli.\n");
        fclose(fp); 
        return 0; 
    }
    
    if (*num_spettacoli < 0) {
        printf("Numero di spettacoli non valido.\n");
        fclose(fp); 
        return 0; 
    } else if (*num_spettacoli > *capacita_spettacoli) {
        Spettacolo *temp = realloc(*spettacoli, *num_spettacoli * sizeof(Spettacolo));
        if (temp == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            fclose(fp); 
            return 0;
        }

        *spettacoli = temp; 
        *capacita_spettacoli = *num_spettacoli; 
    }
    
    if (*num_spettacoli > 0) {
        if (fread(*spettacoli, sizeof(Spettacolo), *num_spettacoli, fp) != *num_spettacoli) {
            printf("Errore nella lettura degli spettacoli.\n");
            fclose(fp); 
            return 0; 
        }
    } 
    fclose(fp); 
    return 1; 
}

int caricaClienti (Cliente** clienti, int *num_clienti, int *capacita_clienti) { //restituisce 1 se è andato a buon fine, altrimenti 0
    FILE *fp;

    fp = fopen("clienti.dat", "rb");

    if (fp == NULL) {
        printf("File 'clienti.dat' non trovato.\n");
        return 0;
    }
    // Leggo il numero di spettacoli 
    if (fread(num_clienti, sizeof(int), 1, fp) != 1) {
        printf("Errore nella lettura del numero di clienti.\n");
        fclose(fp); 
        return 0; 
    }
    
    if (*num_clienti < 0) {
        printf("Numero di clienti non valido.\n");
        fclose(fp); 
        return 0; 
    } else if (*num_clienti > *capacita_clienti) {
        Cliente *temp = realloc(*clienti, *num_clienti * sizeof(Cliente));
        if (temp == NULL) {
            printf("Errore nell'allocazione della memoria.\n");
            fclose(fp); 
            return 0;
        }

        *clienti = temp; 
        *capacita_clienti = *num_clienti; 
    }
    
    if (*num_clienti > 0) {
        if (fread(*clienti, sizeof(Cliente), *num_clienti, fp) != *num_clienti) {
            printf("Errore nella lettura dei clienti.\n");
            fclose(fp); 
            return 0; 
        }
    } 
    fclose(fp); 
    return 1; 
}

int caricaPrenotazioni (NodoPrenotazione** prenotazioni, int *prossimo_codice) {
    int n; // numero di prenotazioni
    int max_codice = 0; // codice prenotazioni

    FILE *fp; 
    fp = fopen("prenotazioni.dat", "rb");

    if (fp == NULL) {
        printf("File 'prenotazioni.dat' non trovato.\n");
        return 0;
    }

    if (fread(&n, sizeof(int), 1, fp) != 1) {
        printf("Errore nella lettura del numero di prenotazioni.\n");
        fclose(fp); 
        return 0; 
    }

    if (n < 0) {
        printf("Numero di prenotazioni non valido.\n");
        fclose(fp); 
        return 0; 
    }

    // libero la lista precedente
    liberaListaPrenotazioni (*prenotazioni);
    *prenotazioni = NULL; 

    Prenotazione dati;  // dati della prenotazione 

    // leggo le prenotazioni e costruisco la nuova lista
    for (int i = 0; i < n; i++) {
        if (fread(&dati, sizeof(Prenotazione), 1, fp) != 1) {
            printf("Errore nella lettura delle prenotazioni.\n");
            fclose(fp);
            liberaListaPrenotazioni(*prenotazioni);
            *prenotazioni = NULL;
            return 0;
        }

        // creo nuovo nodo prenotazione e lo inserisco in coda
        int successo;
        *prenotazioni = inserisciInCodaPrenotazione (*prenotazioni, dati, &successo);
        if (successo == 0) {
            printf("Errore: impossibile creare il nodo della prenotazione.\n");
            fclose(fp); 
            liberaListaPrenotazioni(*prenotazioni); 
            *prenotazioni = NULL; 
            return 0; 
        }
        if (dati.codice_prenotazione > max_codice) max_codice = dati.codice_prenotazione;
    }

    *prossimo_codice = max_codice + 1;

    fclose(fp); 
    return 1;
}

int caricaAttesa (NodoAttesa** lista_attesa) {
    int n; // numero di richieste

    FILE *fp; 
    fp = fopen("attesa.dat", "rb");

    if (fp == NULL) {
        printf("File 'attesa.dat' non trovato.\n");
        return 0;
    }

    if (fread(&n, sizeof(int), 1, fp) != 1) {
        printf("Errore nella lettura del numero di richieste di attesa.\n");
        fclose(fp); 
        return 0; 
    }

    if (n < 0) {
        printf("Numero di richieste di attesa non valido.\n");
        fclose(fp); 
        return 0; 
    }
    
    // libero la lista precedente
    liberaListaAttesa (*lista_attesa);
    *lista_attesa = NULL; 

    RichiestaAttesa dati;  // dati della richiesta di attesa 

    // leggo le richieste di attesa e costruisco la nuova lista
    for (int i = 0; i < n; i++) {
        if (fread(&dati, sizeof(RichiestaAttesa), 1, fp) != 1) {
            printf("Errore nella lettura delle richieste di attesa.\n");
            fclose(fp);
            liberaListaAttesa(*lista_attesa);
            *lista_attesa = NULL;
            return 0;
        }

        // creo nuovo nodo richiesta di attesa e lo inserisco in coda
        int successo;
        *lista_attesa = inserisciInCodaAttesa (*lista_attesa, dati, &successo);
        if (successo == 0)
        {
            printf("Errore nella creazione del nodo della lista d'attesa.\n");
            fclose(fp); 
            liberaListaAttesa(*lista_attesa);
            *lista_attesa = NULL; 
            return 0; 
        }
    }

    fclose(fp); 
    return 1;
}

void caricaFileBinario (Spettacolo** spettacoli, int *num_spettacoli, int *capacita_spettacoli, Cliente** clienti, int *num_clienti, int *capacita_clienti, NodoPrenotazione** prenotazioni, int *prossimo_codice, NodoAttesa** lista_attesa) {
    int caricamento = 1; // riuscito = 1, non riuscito = 0
    if (caricaSpettacoli (spettacoli, num_spettacoli, capacita_spettacoli) == 0) caricamento = 0; 
    if (caricaClienti (clienti, num_clienti, capacita_clienti) == 0) caricamento = 0;
    if (caricaPrenotazioni (prenotazioni, prossimo_codice) == 0) caricamento = 0;
    if (caricaAttesa (lista_attesa) == 0) caricamento = 0; 

    if (caricamento == 1) {
        printf("Caricamento avvenuto con successo!\n");
    } else {
        printf("Ci sono stati errori durante il caricamento.\n");
    }
}

int esportaCatalogo (Spettacolo* spettacoli, int num_spettacoli) {
    
    FILE *fp; 
    fp = fopen("catalogo.txt", "w");
    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }

    for (int i = 0; i < num_spettacoli; i++) {
        fprintf(fp, "Codice: %d | Titolo: %s | Genere: %s | Data: %s | Posti: %d / %d | Prezzo: %.2f\n", 
            spettacoli[i].codice_spettacolo, spettacoli[i].titolo, spettacoli[i].genere, 
            spettacoli[i].data_spettacolo, spettacoli[i].posti_disponibili, 
            spettacoli[i].posti_totali, spettacoli[i].prezzo_biglietto);
    }

    fclose(fp); 
    return 1; 
}

int esportaReport (NodoPrenotazione* prenotazioni, Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti) {
    FILE *fp; 
    fp = fopen("report_prenotazioni.txt", "w");
    if (fp == NULL) {
        printf("Errore nell'apertura del file.\n");
        return 0;
    }
    int n = contaNodiPrenotazione(prenotazioni); 
    float incasso = 0.0; 
    NodoPrenotazione *p = prenotazioni; 
    while (p != NULL) {
        int s = cercaSpettacolo (spettacoli, num_spettacoli, p->dati.codice_spettacolo); //indice spettacolo
        int c = cercaCliente (clienti, num_clienti, p->dati.codice_cliente); //indice cliente
        if (s == -1 || c == -1) {
            printf("Errore: spettacolo o cliente non trovato.\n");
            fclose(fp); 
            return 0; 
        }
        
        fprintf(fp, "Codice prenotazioni: %d | Spettacolo: %s (codice: %d) | Cliente: %s %s (codice: %d) | Numero posti: %d | Importo %.2f | Data: %s\n",
        p->dati.codice_prenotazione, spettacoli[s].titolo, p->dati.codice_spettacolo, clienti[c].cognome, clienti[c].nome, p->dati.codice_cliente, 
        p->dati.numero_posti, p->dati.importo_totale, p->dati.data_prenotazione);
        incasso += p->dati.importo_totale;

        p = p->next; 
    }
    fprintf(fp, "Numero di prenotazioni totale: %d\nIncasso totale: %.2f euro\n", n, incasso);
    fclose(fp); 
    return 1; 
}

void uscitaProgramma (Spettacolo* spettacoli, int num_spettacoli, Cliente* clienti, int num_clienti, NodoPrenotazione* prenotazioni, NodoAttesa* lista_attesa) {
    char scelta; 
    do {
        printf("Vuoi salvare i dati su un file binario? [s/n] ");
        scanf(" %c", &scelta);
        cleanBuffer(); 
        if (scelta == 's' || scelta == 'S') {
            salvaFileBinario(spettacoli, num_spettacoli, clienti, num_clienti, prenotazioni, lista_attesa);
        } else if (scelta == 'n' || scelta == 'N') {
            printf("I dati non verranno salvati.\n");
        } else {
            printf("Scelta non valida, riprova.\n");
        }
    } while (scelta != 's' && scelta != 'S' && scelta != 'n' && scelta != 'N');

    // Deallocazione delle liste
    liberaListaAttesa(lista_attesa);
    liberaListaPrenotazioni(prenotazioni);
    
    // Deallocazione degli array 
    free(spettacoli);
    free(clienti); 

    printf("Memoria deallocata correttamente.\n");
}

int main() {
    int capacita_spettacoli, capacita_clienti; 
    printf("\n=== SISTEMA GESTIONE TEATRO ===\n");
    printf("Inserisci capacita' massima spettacoli: ");
    scanf(" %d", &capacita_spettacoli);
    cleanBuffer(); 
    printf("Inserisci capacita' massima clienti: ");
    scanf(" %d", &capacita_clienti);
    cleanBuffer(); 

    if (capacita_spettacoli <= 0) {
        printf("La capacità degli spettacoli deve essere maggiore di zero.\n");
        return 1; 
    }

    if (capacita_clienti <= 0) {
        printf("La capacità dei clienti deve essere maggiore di zero.\n");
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

    NodoPrenotazione* prenotazioni = NULL; 
    NodoAttesa* lista_attesa = NULL; 
    int codice_prenotaz = 1; // inizializzo il codice della prenotazione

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
        cleanBuffer(); 

        switch (scelta) {

            case 1: 
                // Inserisci nuovo spettacolo
                inserisciSpettacolo(&spettacoli, &num_spettacoli, &capacita_spettacoli);
                break; 
            case 2:
                // Visualizza tutti gli spettacoli 
                stampaProgrammazSpettacoli (spettacoli, num_spettacoli);
                break; 
            case 3: 
                // Cerca spettacolo per codice
                trovaSpettacolo (spettacoli, num_spettacoli);
                break; 
            case 4: 
            {
                // Cerca spettacoli per genere
                cercaGenere(spettacoli, num_spettacoli);
                break; 
            }
            case 5: 
                // Spettacoli con posti disponibili ordinati per data in ordine cronologico crescente
                cercaSpettacoloConPostiDisponibili (spettacoli, num_spettacoli);
                break; 
            case 6: 
                // Inserisci nuovo cliente
                inserisciCliente(&clienti, &num_clienti, &capacita_clienti);
                break; 
            case 7: 
                // Visualizza tutti i clienti
                stampaClienti(clienti, num_clienti);
                break; 
            case 8: 
                // Cerca cliente per codice
                trovaCliente (clienti, num_clienti);
                break;
            case 9:
                // Registra nuova prenotazione
                prenotazioni = registraPrenotazione(spettacoli,num_spettacoli, &clienti, &num_clienti, &capacita_clienti, prenotazioni, &codice_prenotaz, &lista_attesa);
                break; 
            case 10:
                // Annulla prenotazione
                prenotazioni = annullaPrenotazione (prenotazioni, spettacoli, &lista_attesa, num_spettacoli, &codice_prenotaz);
                break; 
            case 11: 
                // Visualizza tutte le prenotazioni
                visualizzaPrenotazioni (prenotazioni, spettacoli, num_spettacoli, clienti, num_clienti);
                break; 
            case 12: 
                // Visualizza prenotazioni di un cliente
                visualizzaPrenotazioniCliente (prenotazioni, clienti, num_clienti);
                break; 
            case 13: 
                // Visualizza prenotazioni di uno spettacolo
                visualizzaPrenotazioniSpettacolo (prenotazioni, spettacoli, num_spettacoli);
                break; 
            case 14: 
                // Visualizza lista d'attesa
                visualizzaAttesa (lista_attesa, spettacoli,num_spettacoli, clienti, num_clienti);
                break; 
            case 15: 
                // Statistiche generali
                statisticheGenerali (spettacoli, num_spettacoli, clienti, num_clienti, prenotazioni, lista_attesa);
                break; 
            case 16: 
                // Spettacoli per genere
                spettacoliPerGenere (spettacoli, num_spettacoli);
                break; 
            case 17: 
                // Top 5 spettacoli per incasso
                top5SpettacoliPerIncasso (spettacoli, num_spettacoli, prenotazioni);
                break; 
            case 18: 
                // Salva database su file binario
                salvaFileBinario (spettacoli, num_spettacoli, clienti, num_clienti, prenotazioni, lista_attesa);
                break; 
            case 19: 
                // Carica database da file binario
                caricaFileBinario (&spettacoli, &num_spettacoli, &capacita_spettacoli, &clienti, &num_clienti, &capacita_clienti, &prenotazioni, &codice_prenotaz, &lista_attesa);
                break; 
            case 20: 
                // Esporta catalogo in formato testo
                if (esportaCatalogo (spettacoli, num_spettacoli) == 1) {
                    printf("Esportazione del catalogo degli spettacoli avvenuta con successo.\n");
                } else {
                    printf("Errore durante l'esportazione del catalogo.\n");
                }
                break; 
            case 21: 
                // Esporta report prenotazioni in formato testo
                if (esportaReport (prenotazioni, spettacoli, num_spettacoli, clienti, num_clienti) == 1) {
                    printf("Report esportato correttamente.\n");
                } else {
                    printf("Errore durante l'esportazione del report.\n");
                }
                break; 
            case 22: 
                // Esci 
                uscitaProgramma (spettacoli, num_spettacoli, clienti, num_clienti, prenotazioni, lista_attesa);
                printf("\nUscita dal programma.\n");
                break; 
            default: 
                printf("\nScelta non valida! Riprova.\n");
                break; 
        }
    } while (scelta != 22); 

}