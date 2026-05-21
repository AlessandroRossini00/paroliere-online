# Paroliere Online

README unico rielaborato a partire da:

- `Relazione.pdf`
- `Testo_per_Progetto_Estivo_di_Laboratorio_2___aa23_24.pdf`

## Obiettivo del progetto

Il progetto implementa una versione client-server del gioco **Paroliere**. I giocatori si connettono a un server, si registrano con username univoco e propongono parole costruite su una matrice 4x4 di lettere.

## Regole di gioco

- La matrice contiene 16 celle (4x4).
- Le parole devono avere almeno 4 caratteri.
- Le celle usate per formare una parola devono essere contigue in orizzontale/verticale (non diagonale).
- Una stessa cella non puo essere riutilizzata nella stessa parola.
- La sequenza `Qu` conta come un singolo carattere.
- Una parola valida assegna un punteggio pari al numero di lettere.
- Se la stessa parola viene reinviata dallo stesso utente nella stessa partita, il punteggio assegnato e 0.

## Architettura generale

Il sistema segue un modello **client-server concorrente**.

### Server

Responsabilita principali:

- gestione connessioni client via socket INET;
- registrazione utenti con controllo univocita;
- gestione stato partita (fase di gioco e fase di pausa);
- validazione parole su matrice e dizionario;
- attribuzione punteggi;
- produzione classifica finale.

Concorrenza:

- thread listener per accettare connessioni;
- un thread dedicato per client;
- thread scorer separato per raccolta/ordinamento punteggi finali;
- sincronizzazione tra thread per strutture condivise.

### Client

Responsabilita principali:

- connessione al server;
- sessione interattiva a prompt;
- invio comandi di registrazione e gioco;
- visualizzazione matrice, tempi, esiti parole e classifica finale.

## Protocollo di comunicazione

Ogni messaggio usa la struttura:

- `type`: tipo messaggio (`char`, 8 bit)
- `length`: lunghezza payload (`unsigned int`)
- `data`: contenuto

Tipi principali:

- `MSG_OK` (`K`)
- `MSG_ERR` (`E`)
- `MSG_REGISTRA_UTENTE` (`R`)
- `MSG_MATRICE` (`M`)
- `MSG_TEMPO_PARTITA` (`T`)
- `MSG_TEMPO_ATTESA` (`A`)
- `MSG_PAROLA` (`W`)
- `MSG_PUNTI_FINALI` (`F`)
- `MSG_PUNTI_PAROLA` (`P`)

Messaggi addendum:

- `MSG_CANCELLA_UTENTE` (`D`)
- `MSG_LOGIN_UTENTE` (`L`)
- `MSG_POST_BACHECA` (`H`)
- `MSG_SHOW_BACHECA` (`S`)

## Flusso partita

1. Il server avvia la matrice (casuale o da file) e resta in ascolto su porta.
2. Il client si connette e registra username univoco.
3. Il server invia stato partita:

- matrice + tempo residuo, se partita attiva;
- tempo di attesa, se in pausa.

4. Il client invia parole una per volta.
5. Il server valida e risponde con punti o errore.
6. A fine partita lo scorer costruisce la classifica.
7. Il server invia `MSG_PUNTI_FINALI` in formato CSV a tutti i client connessi.

## Scelte progettuali (dalla relazione)

### Strutture dati

- **Trie** per il dizionario: ricerca veloce parole.
- **Buffer circolare** per bacheca: mantiene gli ultimi messaggi con sovrascrittura del piu vecchio.
- **Lista concatenata unidirezionale** per gestione dinamica di parole, giocatori, matrici e punteggi.
- Lista punteggi mantenuta ordinata per semplificare classifica.

Operazioni supportate: inserimento, cancellazione, stampa, deallocazione.

## Organizzazione del codice

Struttura directory riportata:

- `src/`: sorgenti principali (`paroliere_srv.c`, `paroliere_cl.c`)
- `hdr/`: header
- `utils/`: moduli di supporto (dizionario, matrici, giocatori, punteggi, parole, bacheca)
- `obj/`: oggetti compilati
- `bin/`: eseguibili
- `txt/`: file di supporto (aiuto, dizionario, matrici)
- `csv/`: persistenza CSV (log, bacheca, classifica)
- `test/`: script di esecuzione/test
- `Makefile`, `Dockerfile`

## Comandi server

Avvio server:

```bash
./paroliere_srv nome_server porta_server [--matrici data_filename] [--durata durata_in_minuti] [--seed rnd_seed] [--diz dizionario]
```

Opzioni:

- `--matrici`: carica matrici da file (altrimenti random)
- `--durata`: durata partita in minuti (default 3)
- `--seed`: seed PRNG
- `--diz`: file dizionario

Addendum:

- `--disconnetti-dopo <minuti>`: espulsione dal gioco corrente per inattivita.

## Comandi client

Avvio client:

```bash
./paroliere_cl nome_server porta_server
```

Prompt:

```text
[PROMPT PAROLIERE]-->
```

Comandi principali:

- `aiuto`
- `registra_utente <nome_utente>`
- `matrice`
- `p <parola>`
- `fine`

Comandi addendum:

- `cancella_registrazione`
- `login_utente`
- `msg <testo_messaggio>`
- `show-msg`

## Test e debug

Strumenti adottati:

- `gdb` per debug step-by-step
- `valgrind` per leak e accessi memoria invalidi
- `Docker` per ambiente replicabile
- script bash per simulazione multi-client

Script citati:

- `run_server.sh`
- `run_clients.sh`
- `run_client1.sh`, `run_client2.sh`, `run_client3.sh`
- `valgrind_srv.sh`, `valgrind_cl.sh`

## Compilazione ed esecuzione

Compilazione:

```bash
make
```

Esecuzione:

1. avviare il server;
2. avviare uno o piu client;
3. registrarsi e giocare tramite i comandi disponibili.

## Requisiti e vincoli

- Implementazione in C conforme POSIX.
- Concorrenza e sincronizzazione gestite in sicurezza.
- Gestione robusta di disconnessioni e cleanup risorse.
