In questa lezione vedremo come implementare un tipo di dato vettore dinamico in C, che permette di gestire array di dimensione variabile.
Utilizzeremo la funzione realloc per ridimensionare l array quando necessario, evitando sprechi di memoria e garantendo un costo
ammortizzato costante lineare per le operazioni di inserimento e rimozione.

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
// Andiamo a definire un tipo di dato stringa, che contiene un puntatore a char e un intero che rappresenta la lunghezza della stringa. In questo modo possiamo gestire le stringhe in maniera più efficiente, evitando di dover calcolare la lunghezza ogni volta che ne abbiamo bisogno.
// typedef è una parola chiave che permette di creare un alias per un tipo di dato, in questo caso per la struct stringa. In questo modo possiamo usare il nome stringa invece di struct stringa ogni volta che vogliamo dichiarare una variabile di questo tipo.

typedef struct {    // definizione di un tipo di dato stringa con struct e typedef
    char *p;       // puntatore a char
    int len;      // lunghezza della stringa
} stringa;

// Dichiarazione delle funzioni che operano sulle stringhe
stringa stringa_vuota();
int stringa_estendi(stringa*, char*);

int main(){     // funzione principale
    stringa a = stringa_vuota();    // inizializzazione di una stringa vuota
    
    if (stringa_estendi(&a, "uno") == 1)    // estensione della stringa con "uno" - uso & per passare l'indirizzo della variabile a alla funzione stringa_estendi, così da poter modificare la variabile a all'interno della funzione
        printf("%s, %d\n", a.p, a.len);     // uno, 3

    if ( stringa_estendi(&a, " due") )      // estensione della stringa con " due"
        printf("%s, %d\n", a.p, a.len);     // uno due, 7
}
// Funzione che crea una stringa vuota, allocando memoria per il puntatore a char e inizializzando la lunghezza a 0. Restituisce la stringa creata.
stringa stringa_vuota(){        // funzione che crea una stringa vuota
    stringa out = {NULL, 0};    // inizializzazione della struct stringa con puntatore a NULL e lunghezza 0. DEFINIZIONE DI UNA STRINGA: una stringa è un array di caratteri che termina con il carattere di fine stringa '\0', quindi non può essere un array vuoto. Per questo motivo, quando creiamo una stringa vuota, dobbiamo allocare memoria per un carattere e inizializzarlo a '\0', che rappresenta la fine della stringa.

    out.p = malloc(sizeof(char));       // allocazione di memoria per un carattere (sizeof(char) = 1 byte) out serve per contenere il carattere di fine stringa '\0'
    out.p[0] = '\0';        // inizializzazione del primo carattere a '\0', che rappresenta la fine della stringa

    return out;                        // stampa: ./a.out '' (stringa vuota), 0 (lunghezza 0)
}

// Funzione che estende una stringa con un'altra stringa. Restituisce 1 in caso di successo, 0 altrimenti.
/*
    b: puntatore a una stringa
    s: stringa da aggiungere
    Restituisce 1 in caso di successo, 0 altrimenti.
*/
int stringa_estendi_base(stringa *b, char *s){      // funzione che estende una stringa con un'altra stringa
    int n = strlen(s);                             // calcolo della lunghezza della stringa da aggiungere
    int i, j;                                     // variabili di controllo per i cicli for
    char *t = b->p;                              // salvataggio del puntatore alla stringa originale in una variabile temporanea t
    
    b->p = malloc( (n+b->len+1)*sizeof(char) );     // allocazione di memoria per la nuova stringa (lunghezza della stringa originale + lunghezza della stringa da aggiungere + 1 per il carattere di fine stringa '\0')

    if (b->p == NULL)
        return 0;

    // Copio la stringa originale
    for(i = 0; t[i] != '\0'; i++){
        b->p[i] = t[i];             //copia la prima parte della stringa originale nella nuova stringa
    }
    for(j = 0; s[j] != '\0'; j++){
        b->p[i] = s[j];             //copia la seconda parte della stringa da aggiungere nella nuova stringa
        i++;
    }
    b->p[i] = '\0';         // aggiungo il carattere di fine stringa '\0' alla fine della nuova stringa

    b->len += n;            // aggiorno la lunghezza della nuova stringa aggiungendo n, la lunghezza della stringa da aggiungere
        
    free(t);
    return 1;
}

/*
Ritorna 1 in caso di successo, 0 altrimenti
*/
int stringa_estendi(stringa *b, char *s){
    int n = strlen(s);
    int i, j;
    
    // Estendo la stringa esistente
    b->p = realloc( b->p, (n+b->len+1)*sizeof(char) ); // reallocazione di memoria per la nuova stringa (lunghezza della stringa originale + lunghezza della stringa da aggiungere + 1 per il carattere di fine stringa '\0')

    if (b->p == NULL)       // se realloc non riesce ad allocare la nuova memoria, restituisce NULL e il blocco di memoria originale rimane intatto
        return 0;

    i = b->len;
    for(j = 0; s[j] != '\0'; j++){
        b->p[i] = s[j];
        i++;
    }
    b->p[i] = '\0';
    // Aggiorno la lunghezza della stringa
    b->len += n;
        
    return 1;
}

// realloc è una funzione che permette di ridimensionare un blocco di memoria precedentemente allocato con malloc o calloc.
// La funzione prende come argomenti un puntatore al blocco di memoria da ridimensionare e la nuova dimensione desiderata.
// Se la nuova dimensione è maggiore della dimensione originale, realloc copia i dati esistenti nel nuovo blocco di memoria e libera il vecchio blocco.
// Se la nuova dimensione è minore, realloc può liberare parte del blocco di memoria originale. free() integrato
// Se realloc non riesce ad allocare la nuova memoria, restituisce NULL e il blocco di memoria originale rimane intatto.


// realloc ha intregati i controlli di NULL, quindi non è necessario controllare se il puntatore passato a realloc è NULL.
// Se il puntatore è NULL, realloc si comporta come malloc() e alloca un nuovo blocco di memoria.







/*************************************
************************************** */
int main0(){
    struct punto {
        double x, y;
        char nome;
    };
    typedef struct punto punto;

    char a[] = "uno"; // init solo in dichiarazione

    struct punto p = {3, 7.9, 'A'};  // init solo in dichiarazione
    punto q = {0, 7.1, 'B'};

    printf("(%.2f, %.10f, %c)\n", p.x, p.y, p.nome);
    printf("(%.2f, %.10f, %c)\n", q.x, q.y, q.nome);
    // p = {0,0,0}; NO
}