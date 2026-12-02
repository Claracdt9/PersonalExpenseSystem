//
//  main.c
//  ElaboratogestioneSpese
//
//  Created by Clara De Tommaso on 19/10/2026.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <libpq-fe.h>

int main(void) {
    printf("Benvenuto nel Sistema di Gestione delle Spese Personali!\n");

    // connetto al database
    char *conninfo = "dbname=spese_personali user=postgres host=localhost port=5432";

    // creo una connessione
    PGconn *conn = PQconnectdb(conninfo);

    // controllo se la connessione è andata a buon fine
    if (PQstatus(conn) != CONNECTION_OK) {

        
        printf("errore di connessione al database: %s\n",
               PQerrorMessage(conn));

        
        PQfinish(conn);

    
        exit(1);
    }

    
    
    int scelta=0, scelta_report=0;
    float importo=0, budget=0;
    char categoria[50], data[64], descrizione[100], mese[64];
    do {
        printf("\n-------------------------\n");
        printf("SISTEMA SPESE PERSONALI\n");
        printf("-------------------------\n");
        printf("1. Gestione Categorie\n2. Inserisci Spesa\n3. Definisci Budget Mensile\n4. Visualizza Report\n5. Esci\n");
        printf("-------------------------\n");
        printf("Inserisci la tua scelta: ");
        
        // controllo che l'utente abbia scritto un numero intero
        // in caso contrario segnalo l'errore, assegno un valore non valido alla scelta
        if (scanf("%d", &scelta) != 1) {
            if (feof(stdin)) break;
            scelta = -1;
            
        }
        int carattere;
        while ((carattere = getchar()) != '\n' && carattere != EOF) {
            // svuoto il buffer eliminando i caratteri rimasti sulla riga
        }
        
        
        switch (scelta) {
            case 1: {
                printf("Gestione Categorie \n");
                printf("Immetti il nome della categoria \n");
                fgets(categoria, sizeof(categoria), stdin);
                categoria[strcspn(categoria, "\n")] = '\0';
                int vuota=1;
                for (int i = 0; categoria[i] != '\0'; i++)
                {
                    if (categoria[i] != ' ' && categoria[i] != '\n')
                        vuota = 0;
                }
                if (vuota == 1)
                    printf("Errore: il nome della categoria non può essere vuoto.\n");
                else
                {const char *valori[1] = { categoria };
                    
                    // controllo se la categoria esiste già altrimenti la inserisco
                    // uso $1 come parametro per passare il nome in modo sicuro al database
                    PGresult *res = PQexecParams(conn,
                                                 "select 1 from categorie where nome = $1",
                                                 1, NULL, valori, NULL, NULL, 0);
                    
                    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
                        printf("Errore nella query: %s\n", PQerrorMessage(conn));
                    } else if (PQntuples(res) > 0) {
                        printf("La categoria esiste già.\n");
                    } else {
                        
                        // inserisco la nuova categoria nel database
                        PGresult *ris = PQexecParams(conn,
                            "insert into categorie (nome) values ($1)",
                            1, NULL, valori, NULL, NULL, 0);
                        if (PQresultStatus(ris) == PGRES_COMMAND_OK)
                            printf("Categoria inserita correttamente.\n");
                        else
                            printf("Errore nell'inserimento: %s\n", PQerrorMessage(conn));
                        PQclear(ris);
                    }
                    PQclear(res);
                }
                
                break;
            }
            case 2: {
                printf("Inserisci spesa \n");
                printf("Data (formato YYYY-MM-DD) \n");
                fgets(data, sizeof(data), stdin);
                data[strcspn(data, "\n")] = '\0';
                printf("Importo (usa il punto per i decimali ) \n");
                // controllo che l'importo inserito sia un numero valido
                if (scanf("%f", &importo) != 1) {
                    printf("Errore: inserire un importo numerico valido.\n");

                    while ((carattere = getchar()) != '\n' && carattere != EOF) {
                    }

                    break;
                }
                // svuoto il buffer eliminando i caratteri rimasti sulla riga
                while ((carattere = getchar()) != '\n' && carattere != EOF) {
                
                               }
                if (importo <= 0) {
                    printf("Errore: l'importo deve essere maggiore di zero.\n");
                    break;
                }
               
                // leggo i testi digitati dall'utente e rimuovo con strcspn il carattere di a capo
                // inserito automaticamente da fgets
                printf("Nome della categoria \n");
                fgets(categoria, sizeof(categoria), stdin);
                categoria[strcspn(categoria, "\n")] = '\0';
                printf("Descrizione facoltativa \n");
                fgets(descrizione, sizeof(descrizione), stdin);
                descrizione[strcspn(descrizione, "\n")] = '\0';
                
                // cerco la categoria nel database tramite il suo id per salvare la spesa
                // se non esiste, segnalo l'errore e non salvo nulla
                const char *val_cat[1] = { categoria };
                PGresult *res_cat = PQexecParams(conn,
                    "select id_categoria from categorie where nome = $1",
                    1, NULL, val_cat, NULL, NULL, 0);
                
                // verifico che la query sia stata eseguita correttamente
                // e che la categoria richiesta esista nel database
                if (PQresultStatus(res_cat) != PGRES_TUPLES_OK) {
                    printf("Errore nella query: %s\n", PQerrorMessage(conn));
                } else if (PQntuples(res_cat) == 0) {
                    printf("Errore: la categoria non esiste.\n");
                } else {
                    
                    // trasformo l'importo da float in stringa per passarlo a PQexecParams
                    char importo_txt[32];
                    snprintf(importo_txt, sizeof(importo_txt), "%.2f", importo);
                    
                    // preparo i  parametri da inserire nella tabella spese
                    const char *val_spesa[4] = { data, importo_txt, PQgetvalue(res_cat, 0, 0), descrizione };
                    
                    // inserisco la nuova spesa nel database utilizzando i parametri preparati
                    PGresult *ris_spesa = PQexecParams(conn,
                        "insert into spese (data, importo, id_categoria, descrizione) values ($1, $2, $3, $4)",
                        4, NULL, val_spesa, NULL, NULL, 0);
                    // verifico l'esito dell'inserimento e libero la memoria del risultato
                    if (PQresultStatus(ris_spesa) == PGRES_COMMAND_OK)
                        printf("Spesa inserita correttamente.\n");
                    else
                        printf("Errore nell'inserimento: %s\n", PQerrorMessage(conn));
                    PQclear(ris_spesa);
                }
                PQclear(res_cat);
                
                break;
            }
            case 3: {
                printf("Definisci budget mensile \n");
                printf("Mese (YYYY-MM) \n");
                fgets(mese, sizeof(mese), stdin);
                mese[strcspn(mese, "\n")] = '\0';
                 
                printf("Nome della categoria \n");
                fgets(categoria, sizeof(categoria), stdin);
                categoria[strcspn(categoria, "\n")] = '\0';
                printf("Importo del budget \n");
                // controllo che l'importo inserito sia un numero valido
                if (scanf("%f", &budget) != 1) {
                    printf("Errore: inserire un importo numerico valido.\n");

                    while ((carattere = getchar()) != '\n' && carattere != EOF) {
                    }

                    break;
                }

               // svuoto il buffer eliminando i caratteri rimasti sulla riga
                while ((carattere = getchar()) != '\n' && carattere != EOF) {
                }
                    if (budget <= 0) {
                        printf("Errore: il budget deve essere maggiore di zero.\n");
                        break;
                    }

                   
                // cerco nel database l'identificativo della categoria inserita dall'utente
                const char *val_cat[1] = { categoria };
                PGresult *res_cat = PQexecParams(conn,
                    "select id_categoria from categorie where nome = $1",
                    1, NULL, val_cat, NULL, NULL, 0);

                // erifico che la query sia stata eseguita correttamente
                // e che la categoria richiesta esista
                if (PQresultStatus(res_cat) != PGRES_TUPLES_OK) {
                    printf("Errore nella query: %s\n", PQerrorMessage(conn));
                } else if (PQntuples(res_cat) == 0) {
                    printf("Errore: la categoria non esiste.\n");
                } else {
                    // converto il budget da float a stringa per poterlo passare a PQexecParams
                    char budget_txt[32];
                    snprintf(budget_txt, sizeof(budget_txt), "%.2f", budget);
                    // aggiungo -01 al mese inserito per ottenere una data completa
                    char mese_txt[80];
                    snprintf(mese_txt, sizeof(mese_txt), "%s-01", mese);
                    // preparo i tre parametri da inserire nella tabella budget
                    const char *val_budget[3] = { mese_txt, budget_txt, PQgetvalue(res_cat, 0, 0) };
                    // inserisco il nuovo budget oppure aggiorno quello esistente
                    PGresult *ris_budget = PQexecParams(conn,
                        "insert into budget (mese, importo_budget, id_categoria) values ($1, $2, $3) "
                        "on conflict (mese, id_categoria) do update set importo_budget = excluded.importo_budget",
                        3, NULL, val_budget, NULL, NULL, 0);
                    // verifico l'esito dell'operazione e libero la memoria del risultato
                    if (PQresultStatus(ris_budget) == PGRES_COMMAND_OK)
                        printf("Budget mensile salvato correttamente.\n");
                    else
                        printf("Errore nel salvataggio: %s\n", PQerrorMessage(conn));
                    PQclear(ris_budget);
                    
                }
                PQclear(res_cat);
                
                
                break;
            }
            case 4: {
                scelta_report=0;
                do {
                    printf("1. Totale spese per categoria \n2. Spese mensili vs budget \n3. Elenco completo delle spese ordinate per data \n4. Ritorna al menu principale \n");
                    if (scanf("%d", &scelta_report) != 1) {
                        if (feof(stdin)) break;
                        scelta_report = -1;
                    }
                    // svuoto il buffer eliminando i caratteri rimasti sulla riga
                    while ((carattere = getchar()) != '\n' && carattere != EOF) {
                        
                    }
                    
                    switch (scelta_report) {
                        case 1: {
                            printf("Totale delle Spese per Categoria \n");
                            // calcolo il totale delle spese sostenute per ciascuna categoria
                            // raggruppando i risultati per nome della categoria
                            PGresult *res_r1 = PQexec(conn,
                                "select categorie.nome, sum(spese.importo) as totale_speso "
                                "from spese "
                                "join categorie on spese.id_categoria = categorie.id_categoria "
                                "group by categorie.nome "
                                "order by categorie.nome");

                            if (PQresultStatus(res_r1) != PGRES_TUPLES_OK) {
                                printf("Errore nella query: %s\n", PQerrorMessage(conn));
                            } else {
                                
                                printf("\n%-20s %s\n", "Categoria", "Totale Speso");
                                printf("--------------------------------\n");
                                // scorro i risultati della query e stampo il nome di ogni categoria
                                // insieme al totale delle spese sostenute
                                for (int i = 0; i < PQntuples(res_r1); i++) {
                                    printf("%-20s %s\n", PQgetvalue(res_r1, i, 0), PQgetvalue(res_r1, i, 1));
                                }
                                printf("\n");
                            }
                            PQclear(res_r1);
                            break;
                        }
                        case 2: {
                            printf("Spese mensili vs budget \n");
                            
                            PGresult *res_r2 = PQexec(conn,
                                "select to_char(budget.mese,'YYYY-MM'), categorie.nome, budget.importo_budget, "
                                "coalesce(sum(spese.importo), 0) as speso "
                                "from budget "
                                "join categorie on budget.id_categoria = categorie.id_categoria "
                                "left join spese on spese.id_categoria = budget.id_categoria "
                                "and date_trunc('month', spese.data)::date = budget.mese "
                                "group by budget.mese, categorie.nome, budget.importo_budget "
                                "order by budget.mese, categorie.nome");

                            // verifico che la query sia stata eseguita correttamente
                            if (PQresultStatus(res_r2) != PGRES_TUPLES_OK) {
                                printf("Errore nella query: %s\n", PQerrorMessage(conn));
                            } else {
                                printf("\n");
                                for (int i = 0; i < PQntuples(res_r2); i++) {
                                    // converto gli importi da stringa a double per poterli confrontare numericamente
                                    double budget_val = atof(PQgetvalue(res_r2, i, 2));
                                    double speso_val = atof(PQgetvalue(res_r2, i, 3));
                                    printf("Mese: %s\n", PQgetvalue(res_r2, i, 0));
                                    
                                    printf("Categoria: %s\n", PQgetvalue(res_r2, i, 1));
                                    printf("Budget: %s\n", PQgetvalue(res_r2, i, 2));
                                    
                                    printf("Speso: %s\n", PQgetvalue(res_r2, i, 3));
                                    if (speso_val > budget_val)
                                        printf("Stato: SUPERAMENTO BUDGET\n\n");
                                    else
                                        printf("Stato: NEI LIMITI\n\n");
                                }
                            }
                            PQclear(res_r2);
                            
                            break;
                        }
                        case 3: {
                            printf("Elenco completo delle spese ordinate per data \n");
                            // ordino tutte le spese con le relative categorie per data
                            PGresult *res_r3 = PQexec(conn,
                                "select spese.data, categorie.nome, spese.importo, spese.descrizione "
                                "from spese "
                                "join categorie on spese.id_categoria = categorie.id_categoria "
                                "order by spese.data, spese.id_spesa");

                            // verifico che la query sia stata eseguita correttamente
                            if (PQresultStatus(res_r3) != PGRES_TUPLES_OK) {
                                printf("Errore nella query: %s\n", PQerrorMessage(conn));
                            } else {
                                printf("\n%-12s %-15s %10s  %s\n", "Data", "Categoria", "Importo", "Descrizione");
                                printf("--------------------------------------------------------------\n");
                                // scorro i risultati della query e visualizzo tutte le spese con i relativi dettagli
                                for (int i = 0; i < PQntuples(res_r3); i++) {
                                    printf("%-12s %-15s %10s  %s\n",
                                           PQgetvalue(res_r3, i, 0),
                                           PQgetvalue(res_r3, i, 1),
                                           PQgetvalue(res_r3, i, 2),
                                           PQgetvalue(res_r3, i, 3));
                                }
                                printf("\n");
                            }
                            PQclear(res_r3);
                            
                            break;
                        }
                        case 4: {
                            printf("Ritorna al menu principale \n");
                            
                            break;
                        }
                            
                        
                        default: printf("Scelta non valida. Riprovare.\n");                            break;
                            
                    }
                    
                
                // ripeto il menu dei report finché l'utente non sceglie di tornare al menu principale
                } while (scelta_report != 4);
                break;
            }
            case 5: {
                printf("Arrivederci! \n");
                break;
            }
                
            default: printf("Scelta non valida. Riprovare.\n");        }
    } while (scelta!=5);
    
    
    PQfinish(conn);
    
    return 0;
}
