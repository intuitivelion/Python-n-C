/* In questa lezione vedremo le strutture dati composte in C, come gli array e le stringhe.
Gli array sono sequenze di elementi dello stesso tipo, accessibili tramite un indice numerico.
Le stringhe sono array di caratteri terminati dal carattere speciale '\0'. */

/*strutture dati composte: array, simile alla lista python.
array: sequenza di elementi dello stesso tipo, accessibili tramite un indice numerico.
Gli array in C possono avere lunghezza variabile, ma prima di essere utilizzati devo definire una dimensione fissa e devo dichiarare un tipo specifico.*/


// esempio di dichiarazione di un array:
int main(){
    int a[5]; // a=array di interi, devo sempre indicare prima il tipo di dato. non possono cambiare dimensione e quindi bisogna definirla durante la dichiarazione.
    int b[] = {1, 2, 3, 4, 5}; // posso dichiararli anche senza specificare la dimensione, in questo caso il compilatore la deduce automaticamente dal numero di elementi inizializzati.
    int c[5] = {1, 2}; // posso inizializzare solo alcuni elementi, gli altri saranno inizializzati a zero.
    int d[5] = {0}; // inizializza tutti gli elementi a zero

    printf("%d, %d, %d, %d\n", a[0], a[1], a[0], a[4]);
    a[0] = 100; // assegna il valore 100 al primo elemento dell'array a
    printf("%d, %d, %d, %d\n", a[0], a[1], a[2], a[4]);

    // for diverso da python, in C devo dichiarare il tipo della variabile di controllo del ciclo for, e non posso usare direttamente la funzione range() come in python.
    for (int i = 0; i < 5; i++){        // ciclo for per inizializzare tutti gli elementi dell'array a a zero. i++ è equivalente a i = i + 1 è una forma più compatta di incremento.
        a[i] = 0;                   // inizializza tutti gli elementi dell'array a a zero
    }
    // for (int i = 0 viene eseguita soltanto all'inizio del ciclo, e non ad ogni iterazione come in python.
    // poi esegue il blocco finché la seconda istruzione è verificata, dopodiché confronta la terza istruzione e se siamo ancora dentro quel caso esegue il blocco, altrimenti esce dal ciclo.
    // quindi il for in C è più simile a un ciclo while con una variabile di controllo, mentre in python è più simile a un ciclo for-each.

    /* voglio conoscere la dimensione di una variabile di tipo array, come posso fare? */

    int n = sizeof(a); // sizeof(a) restituisce la dimensione in byte dell'array a. Per ottenere il numero di elementi, bisogna dividere per la dimensione del tipo di dato dell'array.
    n = n / sizeof(int); // divide la dimensione in byte per la dimensione di un intero, ottenendo il numero di elementi dell'array.
    printf("La dimensione dell'array a è: %d\n", n); // stampa la dimensione dell'array a
    int n = sizeof(a)/sizeof(a[0]); // alternativa più compatta per ottenere il numero di elementi dell'array a
    printf("La dimensione dell'array a è: %d\n", n); // stampa la dimensione dell'array a


    // a rappresenta l'indirizzo del primo elemento dell'array, quindi posso usare a come puntatore al primo elemento dell'array. 
    // posso 
    // usare l'aritmetica dei puntatori per accedere agli altri elementi dell'array.

    /* andiamo a leggere il valore di a */
    printf("%d\n", a); // stampa il valore del primo elemento dell'array a, che in questo caso non è il valore dell'elemento, ma l'indirizzo di memoria del primo elemento dell'array a.
    
    // esiste un tipo di dato per gli indirizzi di memoria, chiamato puntatore. Un puntatore è una variabile che contiene l'indirizzo di memoria di un'altra variabile. In C, il tipo di dato per un puntatore a un intero è int*, per un puntatore a un float è float*, e così via. Per dichiarare un puntatore, si usa l'operatore * davanti al tipo di dato. Ad esempio, int* p; dichiara un puntatore a un intero.
    printf("%p\n", a); // stampa l'indirizzo di memoria del primo elemento dell'array a, usando il formato %p per stampare un puntatore.

    // posso dichiarare una variabile puntatore e assegnarle l'indirizzo del primo elemento dell'array a, usando l'operatore & per ottenere l'indirizzo di memoria di una variabile. Ad esempio, int* p = &a[0]; dichiara un puntatore a un intero e gli assegna l'indirizzo del primo elemento dell'array a.
    int *p = a; // assegna l'indirizzo del primo elemento dell'array a al puntatore p. In C, l'operatore & non è necessario per ottenere l'indirizzo del primo elemento di un array, perché il nome dell'array rappresenta già l'indirizzo del primo elemento. Quindi int* p = a; è equivalente a int* p = &a[0];. il nome di un array non è un puntatore fisicamente; nelle espressioni viene normalmente convertito in puntatore al primo elemento.

    /* ora posso usare il puntatore p per accedere agli elementi dell'array a */
    printf("%d\n", *p); // stampa il valore del primo elemento dell'array a, usando il puntatore p.

    for(i = 0; i < n; i++)
        printf("%d\n", p[i]); // stampa i valori degli elementi dell'array a, usando il puntatore p e l'aritmetica dei puntatori. p[i] è equivalente a *(p + i), quindi accede all'elemento i-esimo dell'array a.

    /* posso usare il puntatore p per modificare gli elementi dell'array a */
    // sommiamo 1 al puntatore:
    p=a+1; // p ora punta al secondo elemento dell'array a, quindi posso usare p per modificare il secondo elemento dell'array a.
    // la taglia di un int è 2 byte, quindi sommerà 2 a p, quindi p punterà al terzo elemento dell'array a.
    // La dimensione di int non è sempre 2 byte; evita di basarti su un valore fisso.  
    for(i = 0; i < n; i++)
        printf("%d\n", p[i]); // [==============,0,1,2,3,4,==============,1,2,3,4,0] quell'ultimo 0 è la memoria al di fuori del mio array.
    // Non è garantito che a contenga zeri dopo int a[5];: inizializzalo prima di leggerlo.
    // Un array locale automatico vive fino alla fine del blocco in cui è dichiarato; 
    // Non va confuso questo limite di vita con una deallocazione sicura o con il controllo automatico degli indici.
    /* Qui andrò a leggere una posizione di memoria che non appartiene all'array a, questo è comportamento non definito:
     In C, non c'è un controllo dei limiti degli array, quindi posso leggere quella posizione di memoria e questo è il comportamento non definito.
     Questo può causare comportamenti imprevedibili e bug difficili da trovare. In certi casi, può anche sovrascrivere la memoria presa erroneamente.
     Per evitare questo, devo sempre controllare i limiti dell'array */

    p = a+2; // p ora punta al terzo elemento dell'array a, quindi posso usare p per modificare il terzo elemento dell'array a.
    // voglio stampare il terzo valore dell'array a, quindi devo dereferenziare il puntatore p, usando l'operatore * davanti al puntatore p. Ad esempio, *p stampa il valore del terzo elemento dell'array a.
    printf("%d\n", *p); // *p tira fuori il valore del terzo elemento dell'array a, che è 2. Quindi stampa 2.

    /* Se stampo sizeof(p) ottengo la dimensione del puntatore p, che è 8 byte su un sistema a 64 bit, quindi non posso usare sizeof(p) per ottenere la dimensione dell'array a. Devo usare sizeof(a)/sizeof(a[0]) per ottenere la dimensione dell'array a.
     e non 20 che sarebbe la dimensione dell'array a. */
    // printf("Dimensione dell'array a: %ld\n", sizeof(a)/sizeof(a[0]));

    /* L'indirizzo di a è immutabile, quindi non posso fare a = a + 1, perché non è una variabile puntatore assegnabile. Posso solo modificare il valore degli elementi dell'array a, usando l'aritmetica dei puntatori o l'indice dell'array. */

    /* Operatore di indirizzo: &
     L'operatore di indirizzo & restituisce l'indirizzo di memoria di una variabile. Ad esempio, &a[0] restituisce l'indirizzo di memoria 
     del primo elemento dell'array a. Posso usare l'operatore & per ottenere l'indirizzo di memoria di qualsiasi variabile, non solo degli elementi di un array. */
     // &n è l'indirizzo di memoria di n
    p = &n;     // p ora punta all'indirizzo di memoria della variabile n, quindi posso usare p per modificare il valore della variabile n.
    printf("%d\n", *p);     // stampa il valore della variabile n, usando il puntatore p. Quindi stampa 5, che è il numero di elementi dell'array a.
    printf("Dimensione di n: %ld\n", sizeof(n));     // per long int il formato corretto è %ld



    /* Ora per esempio prendiamo l'esercizio dove abbiamo approssimato il valore di pi greco. Vogliamo usare un array per memorizzare i valori intermedi della serie.
    
    
     COMPORTAMENTO INDEFINITO: se provo a stampare un valore fuori dai limiti dell'array,       (accedere a serie[100] può dare risultati imprevedibili o sembrare funzionare. Il punto esatto è che il comportamento è indefinito.)
     perché sto cercando di accedere a una posizione di memoria che non appartiene all'array. 
     Questo è un esempio di comportamento indefinito in C, quindi devo sempre controllare i limiti dell'array e non accedere a posizioni di memoria fuori dai limiti dell'array. 
     Quindi, viene deallocato automaticamente alla fine del blocco in cui è stato dichiarato. */
}


// Codice del professore, che non funziona perché restituisce un puntatore a memoria locale, che viene deallocata alla fine della funzione.

#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// prototipi
float *calcolo_pi( int );



float *calcolo_pi( int n ){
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

int main(){
    float *pi = calcolo_pi(20);

    for(int cont=0; cont<20; cont++)
        printf("%f\n", pi[cont]);
}

int main0(){
    int a[5];
    int b[] = {0, 10, 20,  30};
    int c[10] = {12, 13};
    
    printf("%d, %d, %d, %d\n", a[0], b[1], c[0], c[4]);

    a[0] = 100;

    printf("%d, %d, %d, %d\n", a[0], b[1], c[0], c[4]);

    for(int i = 0; i < 5; i++){ // i = i+1 i+=1
        a[i] = i;
    }

    /*
    
    int i = 0;
    while(i < 5){
        a[i] = 0;
        i++;
    }
    
    */

    int n = sizeof(a)/sizeof(int);
    printf("%d\n", n);

    printf("%p\n", a);

    int *p = a;

    printf("===========\n");
    for(int i = 0; i < n; i++)
        printf("%d\n", p[i]);

    p = a+1;

    printf("===========\n");
    for(int i = 0; i < n; i++)
        printf("%d\n", p[i]);

    printf("===========\n");
    p = a+2;
    printf("%d\n", *p);

    printf("===========\n");
    int i = 0;
    for(p = a; i < n; p++){
        printf("%d\n", *p);
        i++;
    }

    printf("===========\n");
    p = a;

    printf("%ld\n", sizeof(p));

    //a = a+1; errore

    printf("===========\n");
    p = &n;
    printf("%d\n", *p);
}