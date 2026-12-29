/*Il problema che ci siamo posti nella lezione 14-12 era quello di implementare una funzione che potesse comunicare con l'esterno condividendo un array */
 
// Ci sono delle negoziazioni da fare con il sistema operativo per quanto riguarda la gestione della memoria e la sincronizzazione tra i thread
    // che accedono all'array condiviso. In particolare, dobbiamo assicurarci che l'accesso all'array sia thread-safe, evitando condizioni di race
        // e garantendo che i dati siano coerenti.

// Una cosa che invece si può fare sempre è usare un array che sia definito nel main e che facciamo modificare dalla funzione.
// Simile a come facciamo su Python con le liste, quando una funzione chiama un'altra funzione e il parametro è una lista quella lista
    // in realtà è la lista originale, e alla funzione chiamata arriva un alias.
// Noi possiamo fare similmente in C, facendo sì che alla funzione chiamata arrivi il puntatore all'array che abbiamo nel main,
    // così che la funzione possa modificarlo.
// Però chiaramente non è la stessa cosa che ci siamo posti ieri, io voglio creare una funzione che ritorni un array
    // "ma qui l'array lo stiamo creando nel main e vogliamo farlo modificare dalla funzione, che è una cosa diversa.
// "Vediamo comunque l'implementazione:"

// Codice del professore
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

// prototipi
float *calcolo_pi( int );
char *up_case(char*);


// non va bene perché l'array a è creato nella funzione, quindi è memoria locale, quella memoria utilizzata per memorizzare i vari ambienti delle funzioni, quando la funzione viene chiusa quella memoria viene liberata e insieme a lei viene liberata la memoria per le variabili locali.
float *calcolo_pi_bad( int n ){
    int n_c = 0;
    float x, y, pi;

    float a[n];

    int cont = 0;
    while ( cont < n ) {
        x = (2.0*rand())/RAND_MAX - 1;
        y = (2.0*rand())/RAND_MAX - 1;

        if (x*x + y*y <= 1)
            n_c += 1;
    
        pi = (4.0 * n_c)/ n;

        a[cont] = pi;

        cont += 1;
    }

    return a;
}

float calcolo_pi_a( int n, float *a ){  // va bene perché l'array a è creato nel main, quindi si trova nello stack e quando la funzione viene chiusa quella memoria non viene liberata e insieme a lei non viene liberata la memoria per le variabili locali. VLA (Variable Length Array) è una variabile locale automatica, normalmente nello stack.
    int n_c = 0;
    float x, y, pi;

    int cont = 0;
    while ( cont < n ) {
        x = (2.0*rand())/RAND_MAX - 1;
        y = (2.0*rand())/RAND_MAX - 1;

        if (x*x + y*y <= 1)
            n_c += 1;
    
        pi = (4.0 * n_c)/ n;

        a[cont] = pi;

        cont += 1;
    }

    return pi;

} 

// Il meccanismo è: creo l'array nel main, passo l'indirizzo dell'array alla funzione, la funzione lo modifica, e quando torno nel main l'array è modificato.
// Meglio, ma non abbiamo ancora raggiunto l'obiettivo: vogliamo che la funzione crei l'array e lo restituisca al chiamante."
// Ci serve un meccanismo che anziché creare memoria nel frame della funzione, che si trova nello stack che poi verrebbe deallocata, deve creare all'interno di una memoria condivisa."
// Qui entrano in gioco le funzioni di una libreria stdlib.h (libreria standard, quindi viene collegata automaticamente in fase di linking) al cui interno troviamo diverse funzioni per chiedere al OS memoria e per restituire al OS la memoria che ci ha dato."
 
// malloc() -memory allocation- è una funzione che prende come parametro un intero che è la dimensione della memoria che vogliamo richidere e restituisce, nel caso di successo, un puntatore al primo byte della memoria che ci ha dato.
// Nel caso di insuccesso restituisce NULL, quindi è buona norma controllare se il puntatore restituito è NULL o meno."
// Da questo momento in poi, possiamo usare la memoria che ci è stata data come se fosse un array, visto che abbiamo l'indicizzazione (indirizzo del primo byte), ma dobbiamo ricordarci di deallocare la memoria quando non ci serve più, altrimenti rischiamo di avere memory leak, cioè di avere memoria allocata che non viene più utilizzata e quindi non viene più liberata.
// La memoria che ci viene data da malloc() è allocata nello heap, quindi non viene deallocata automaticamente alla fine della funzione, ma dobbiamo fare noi la deallocazione con la funzione 
// free() che prende come parametro il puntatore restituito da malloc() e restituisce al OS la memoria che ci ha dato."

// Riscriviamo la funzione calcolo_pi() in modo che crei l'array nello heap e lo restituisca al chiamante.
float *calcolo_pi( int n ){
    int n_c = 0;
    float x, y, pi;

    float *a = malloc(n*sizeof(float));  // Chiedo al OS di darmi n*sizeof(float) byte di memoria, cioè la memoria necessaria per memorizzare n float, e mi restituisce un puntatore al primo byte della memoria che mi ha dato.

    if ( a == NULL )  // Controllo se la memoria è stata allocata correttamente, se non lo è restituisco NULL al chiamante
        return NULL;

    int cont = 0;
    while ( cont < n ) {
        x = (2.0*rand())/RAND_MAX - 1;
        y = (2.0*rand())/RAND_MAX - 1;

        if (x*x + y*y <= 1)
            n_c += 1;
    
        pi = (4.0 * n_c)/ n;

        a[cont] = pi;

        cont += 1;
    }

    return a; 
}

int main0(){
    
    /*
    float pi[20];
    calcolo_pi_a(20, pi);
    */

    float *pi = calcolo_pi(20);

    if (pi != NULL)
        for(int cont=0; cont<20; cont++)
            printf("%f\n", pi[cont]);


    free(pi);



    /*
    == lo conosciamo
    != diverso


    && and
    || or
    */
}
// Spesso all'esame chiede solo di scrivere una funzione, non è necessario fare il free. Ma nel caso in cui serve riportare un vecchio array su uno nuovo, a quel punto lo considera errore perché per implementare una funzione del genere che funzioni è necessario l'utilizzo del free intermedio.

// Stringhe in C ---
// In C non esiste un tipo stringa come in altri linguaggi, ma possiamo usare gli array di caratteri per rappresentare le stringhe. Una stringa è un array di caratteri terminato dal carattere speciale '\0' (null terminator).
    // In C non esiste il tipo stringa, ma il tipo carattere, char. In Python esiste il tipo stringa e non quello carattere.
// I caratteri sono degli interi piccoli, da 0 a 127. Possiamo usarli sia come interi e fare operazioni su interi, oppure interpretarli come caratteri con i loro corrispettivi ASCII. Ad esempio, il carattere 'A' ha il valore 65, 'B' ha il valore 66, e così via. Possiamo fare operazioni aritmetiche sui caratteri, come sommare o sottrarre valori interi per ottenere altri caratteri.

// Vogliamo assegnare un valore attraverso un carattere della tastiera A=65.
int main1(){
    char c = 'A';

    printf("%d, %c\n", c, c); // stampa il valore intero del carattere e il carattere stesso. %c è il formato per stampare un carattere, %d è il formato per stampare un intero.
    printf("%d, %c\n", c+1, c+1); // posso eseguire operazioni aritmetiche sui caratteri, quindi c+1 è il carattere successivo a 'A', cioè 'B'.

    char s[] = "0123456789"; // array di caratteri, hanno dimensione sufficiente per contenere la stringa e il carattere di fine stringa '\0' che viene aggiunto automaticamente dal compilatore. Quindi s ha dimensione 11, non 10.

    printf("%ld\n", sizeof(s)); // sizeof(s) restituisce la dimensione dell'array s in byte, quindi 11 byte, perché contiene 10 caratteri più il carattere di fine stringa '\0'.

    s[4] = '\0'; // fine stringa

    printf("%s\n", s); // stampa la stringa fino al carattere di fine stringa \0, quindi stampa "0123".

    int len = 0;
    for(; s[len] != '\0'; len++); // ciclo che conta il numero di caratteri fino al carattere di fine stringa \0, quindi len sarà 4. Molto costoso in termini di tempo, perché dobbiamo scorrere tutta la stringa fino al carattere di fine stringa \0, quindi costo lineare nella lunghezza della stringa.
    
    printf("len(s) vale %d\n", len); // len(s) vale 4

    // strlen() è una funzione della libreria string.h che restituisce la lunghezza di una stringa.
    printf("len(s) vale %ld\n", strlen(s));
    // costo lineare nella lunghezza di s

    s[4] = '4';
    s[10] = 'g';    // s[10] è il carattere di fine stringa \0 che stiamo sostituendo con il carattere 'g', quindi la stringa non è più terminata dal carattere di fine stringa \0, e strlen() continuerà a contare i caratteri fino a quando non trova un altro carattere di fine stringa \0.
    printf("len(s) vale %ld\n", strlen(s));
    
    // s[10] contiene il terminatore '\0'; sostituendolo con 'g', la stringa memorizzata in s non è più correttamente terminata.
    // strlen(s) continuerà a leggere oltre la dimensione dell’array alla ricerca del primo '\0' successivo. Questo è comportamento indefinito, perché potrebbe leggere memoria non valida o trovare casualmente un byte zero.
    // Non è detto che restituisca 11 o altro valore prevedibile. Con il byte successivo inizialmente zero potrebbe restituire 11, ma non è garantito. 
    
    // %ld perché strlen() restituisce un valore di tipo size_t, che è un intero senza segno, dobbiamo usare %ld per stampare un intero senza segno.
   
    /* 11 è giusto, ma concettualmente sbagliato per la convenzione che ci siamo dati, perché la stringa è terminata dal carattere di fine stringa \0, quindi tutto quello che viene dopo non fa parte della stringa.
    Costo lineare nella lunghezza della stringa, non dell array, perché la stringa è terminata dal carattere di fine stringa \0, quindi strlen() si ferma al primo carattere di fine stringa \0 che trova.
    Una stringa vuota è una stringa che contiene solo il carattere di fine stringa \0, è un array char in cui il primo carattere in posizone 0 è il carattere di fine stringa \0. */
    
    s[0] = '\0'; // stringa vuota

    printf("====>%s<====\n", s);
    
// Esercizio: scriviamo una funzione che prende in input una stringa e trasforma tutti i caratteri minuscoli in maiuscoli, restituendo una nuova stringa. La funzione deve allocare la memoria per la nuova stringa nello heap, quindi dobbiamo usare malloc() per allocare la memoria e free() per liberarla quando non ci serve più.

    char misti[] = "Programmazione in C"; // array di caratteri, hanno dimensione sufficiente per contenere la stringa e il carattere di fine stringa '\0' che viene aggiunto automaticamente dal compilatore. Quindi misti ha dimensione 19+1(carattere di fine stringa)=20.

    char *maiuscole = up_case(misti); // la funzione up_case() restituisce un puntatore alla nuova stringa allocata nello heap, quindi dobbiamo usare un puntatore per memorizzare l'indirizzo della nuova stringa.
    printf("%s\n", maiuscole); // stampa la nuova stringa in maiuscolo (Programmazione in C -> PROGRAMMAZIONE IN C)

}

char *up_case(char *a){     // upper(char a[])
// int n = sizeof(a); NO! perché sizeof(a) restituisce la dimensione del puntatore a, non della stringa a. Quindi dobbiamo usare strlen(a) per ottenere la lunghezza della stringa a.
    int n = strlen(a);
    char c;
    
    // chiedo al OS di darmi n+1 byte di memoria, cioè la memoria necessaria per memorizzare una stringa di n caratteri + il carattere di fine stringa '\0', e mi restituisce un puntatore al primo byte della memoria che mi ha dato.
    char *sout = malloc( sizeof(char)*(n+1) ); // sout è un puntatore a char, quindi dobbiamo usare sizeof(char) per ottenere la dimensione di un char in byte, che è 1 byte. Quindi malloc() restituisce un puntatore a char, che è l'indirizzo del primo byte della memoria allocata.

    if (sout == NULL)
        return NULL;

    int i = 0;
    //while( a[i] != '\0' ){ // OK!!        Perché a[i] != '\0' è una condizione che si verifica fino a quando non incontriamo il carattere di fine stringa '\0', scorre tutta la stringa. Inefficiente, costo lineare nella lunghezza della stringa.
    //while( i < strlen(a) ){ // NOOO!      Inefficiente perché ogni volta che viene valutata la condizione i < strlen(a) viene calcolata la lunghezza della stringa a. Può essere quadratico perché ricalcola la lunghezza ad ogni iterazione.
    while( i < n ){ /// OK!!!!              Perché la condizione i < n è vera fino a quando non abbiamo scansionato tutta la stringa, quindi scorre tutta la stringa. Differisce dagli altri due cicli perché non dobbiamo scorrere tutta la stringa per trovare il carattere di fine stringa '\0', quindi costo lineare nella lunghezza della stringa.
        if(a[i] >= 'a' && a[i] <= 'z'){   // se il carattere è minuscolo, lo trasformo in maiuscolo
            c = 'A' + a[i] - 'a';       // trasformo il carattere minuscolo in maiuscolo, perché la differenza tra il valore ASCII di 'A' e 'a' è 32, quindi aggiungendo 32 al valore ASCII di un carattere minuscolo otteniamo il valore ASCII del corrispondente carattere maiuscolo.
        } else {
            c = a[i];    // se il carattere non è minuscolo, lo lascio invariato
        }
        sout[i] = c;    // assegno il carattere trasformato alla nuova stringa
        i++;    // incremento l'indice
    }

    return sout;
}

// Dobbiamo memorizzare delle info relative a un'entità, tipo uno studente: matricola, anno di nascita, nome, cognome, ecc. In C possiamo usare le struct per raggruppare insieme variabili di tipo diverso in un'unica entità. Una struct è un tipo di dato definito dall'utente che può contenere variabili di tipo diverso, chiamate membri della struct."
// Possiamo definire una struct con la parola chiave struct seguita dal nome della struct e dalle parentesi graffe che contengono i membri della struct. Possiamo anche usare typedef per creare un alias per il tipo struct, così da poter usare il nome dell'alias invece del nome della struct quando dichiariamo variabili di quel tipo."

int main(){
    struct punto {  // definizione della struct punto
        double x, y;  // membri della struct punto
        char nome;  // membro della struct punto
    };
    typedef struct punto punto;  // alias per il tipo struct punto

    struct punto p = {3, 7.9, 'A'};  // dichiarazione e inizializzazione di una variabile p di tipo struct punto, con valori iniziali per i membri x, y e nome
    punto q = {0, 7.1, 'B'};  // dichiarazione e inizializzazione di una variabile q di tipo punto, con valori iniziali per i membri x, y e nome

    printf("(%.2f, %.10f, %c)\n", p.x, p.y, p.nome);  // stampa i valori dei membri della struct p, con formato %.2f per il membro x (stampo due cifre decimali), %.10f per il membro y (dieci cifre decimali) e %c per il membro nome (carattere). Questo stamperà (3.00, 7.9000000000, A)
    printf("(%.2f, %.10f, %c)\n", q.x, q.y, q.nome);  // stampa i valori dei membri della struct q, con formato %.2f per il membro x (stampo due cifre decimali), %.10f per il membro y (dieci cifre decimali) e %c per il membro nome (carattere). Questo stamperà (0.00, 7.1000000000, B)
}