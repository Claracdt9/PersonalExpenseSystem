# PersonalExpenseSystem

Progetto finale di Fondamenti di Informatica: sistema di gestione delle spese personali e del budget.

Il programma gira su console. Permette di inserire le categorie, registrare le spese, fissare un budget mensile per ogni categoria e vedere tre report. È scritto in C e i dati sono salvati in un database PostgreSQL.

## File del progetto

- `src/main.c`: il programma
- `sql/database.sql`: script che crea le tabelle (con i vincoli di integrità) e inserisce i dati di esempio
- `demo/demo_video.mp4`: video in cui mostro il funzionamento del programma
- `README.md`: questo file

## Cosa serve

- Un compilatore C: clang (incluso negli Xcode Command Line Tools su macOS) oppure gcc.
- PostgreSQL 18, con il server in esecuzione su `localhost`, porta `5432`. I percorsi indicati sotto sono quelli dell'installer ufficiale su macOS (`/Library/PostgreSQL/18`); su altri sistemi vanno adattati.
- La libreria client libpq (header `libpq-fe.h`), inclusa in PostgreSQL.
- Librerie standard C usate: `stdio.h`, `stdlib.h`, `string.h`.

Il programma deve essere compilato prima di essere avviato.

## Preparazione del database

Il programma si collega a un database chiamato `spese_personali`. Va creato una sola volta e poi popolato con lo script SQL. Dalla cartella principale del progetto (quella dove ci sono `src` e `sql`):

```
/Library/PostgreSQL/18/bin/createdb -U postgres spese_personali
/Library/PostgreSQL/18/bin/psql -U postgres -d spese_personali -f sql/database.sql
```

In alternativa, da pgAdmin: creare il database `spese_personali`, aprire il Query Tool e eseguire il contenuto di `sql/database.sql`.

Lo script comincia con `drop table if exists`, quindi rieseguirlo cancella tutti i dati inseriti e riporta il database ai soli dati di esempio.

## Compilazione

Dalla cartella principale del progetto:

```
clang src/main.c -o spese -I/Library/PostgreSQL/18/include -L/Library/PostgreSQL/18/lib -Wl,-rpath,/Library/PostgreSQL/18/lib -lpq
```

## Avvio

Sempre dalla cartella principale del progetto:

```
./spese
```

Esempio completo, dall'inizio:

```
cd PersonalExpenseSystem
clang src/main.c -o spese -I/Library/PostgreSQL/18/include -L/Library/PostgreSQL/18/lib -Wl,-rpath,/Library/PostgreSQL/18/lib -lpq
./spese
```

## Connessione al database

Il programma usa i parametri `dbname=spese_personali user=postgres host=localhost port=5432`. Si possono modificare nella variabile di connessione in `src/main.c`.

Se l'utente `postgres` richiede una password, va impostata prima dell'avvio:

```
export PGPASSWORD=la_tua_password
```

## Menu

Dal menu principale si sceglie scrivendo il numero e premendo Invio:

1. **Gestione Categorie**: aggiunge una categoria nuova; non accetta nomi vuoti né categorie già esistenti
2. **Inserisci Spesa**: chiede data (`YYYY-MM-DD`), importo, categoria e una descrizione, che si può lasciare vuota; l'importo deve essere maggiore di zero e la categoria deve esistere
3. **Definisci Budget Mensile**: chiede mese (`YYYY-MM`), categoria e importo; se per quel mese e quella categoria il budget c'è già, lo aggiorna
4. **Visualizza Report**: apre un sottomenu con tre report
   - totale delle spese per categoria
   - spese mensili confrontate con il budget (stato `NEI LIMITI` oppure `SUPERAMENTO BUDGET`)
   - elenco completo delle spese ordinate per data
5. **Esci**

Il programma controlla che data e mese abbiano il formato corretto e che l'importo sia un numero valido, e in caso contrario mostra un messaggio di errore e torna al menu.
