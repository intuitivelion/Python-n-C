In questa lezione vedremo come implementare un tipo di dato vettore dinamico in C, che permette di gestire array di dimensione variabile.
Questo sarà efficiente però, realizzando una struttura dati che si comporti come una lista python, con le stesse caratteristiche e i medesimi costi computazionali.

#include <stdlib.h>
#include <stdio.h>
                    // struttura dati vettore dinamico = vector, che contiene un puntatore a un array di double, la dimensione dell'array e la capacità dell'array.
typedef struct { 
    double *a;      // punta alla sezione di memoria allocata dinamicamente per l'array di double.
    int n;          // dimensione dell'array, cioè il numero di elementi effettivamente presenti nell'array.
    int c;          // capacità dell'array, cioè il numero massimo di elementi che possono essere contenuti nell'array.
} vector;
// prototipi
vector new_vector();            // crea un nuovo vettore dinamico vuoto, con dimensione e capacità iniziali pari a zero.
vector append(vector, double);  // aggiunge un elemento alla fine del vettore dinamico, aumentando la dimensione dell'array di uno e, se necessario, raddoppiando la capacità dell'array.
vector remove_last(vector);     // rimuove l'ultimo elemento del vettore dinamico, diminuendo la dimensione dell'array di uno e, se necessario, dimezzando la capacità dell'array.
void stampa_vector(vector);     // stampa gli elementi del vettore dinamico, la dimensione e la capacità dell'array.


int main(){
    vector  v = new_vector();

    stampa_vector(v);
    for(int i = 0; i < 10; i++){
        v = append(v, i);
    }
    stampa_vector(v);

    printf("=======================\n");
    v = remove_last(v);
    stampa_vector(v);
    v = append(v, 100);
    stampa_vector(v);
    printf("=======================\n");

    while(v.n > 0){
        stampa_vector(v);
        v = remove_last(v);
    }
    stampa_vector(v);
}
// Questa funzione mi aiuta a rimuovere l'ultimo elemento del vettore dinamico e nel caso in cui eliminando ci sia via via meno elementi salvati nell'array e una capacità di memoria molto maggiore, che rimane occupata inutilmente, allora dimezziamo la capacità dell'array.
vector remove_last(vector v){       // rimuove l'ultimo elemento del vettore dinamico, diminuendo la dimensione dell'array di uno e, se necessario, dimezzando la capacità dell'array.
    v.n--;                      // decrementiamo la dimensione dell'array di uno, perché stiamo rimuovendo l'ultimo elemento.
    if (v.n < v.c/4){               // se la dimensione dell'array è minore di un quarto della capacità dell'array, allora dimezziamo la capacità dell'array per evitare sprechi di memoria.
        v.a = realloc(v.a, v.c/2);      // riallochiamo la memoria per l'array di double, dimezzando la capacità dell'array.
        v.c = v.c/2;           // aggiorniamo la capacità dell'array con la nuova capacità dimezzata.
    }
    
    return v;
}
// Qui abbiamo risolto il problema della gestione della memoria, raddoppiando la capacità dell'array quando necessario e dimezzandola quando l'array è troppo vuoto, in modo da evitare sprechi di memoria. L'efficienza è tornata accettabile.
vector append(vector v, double e){
    if (v.n == v.c){
        double *t = realloc( v.a, (1+2*v.c)*sizeof(double) );       // puntatore a double t, che punta alla nuova sezione di memoria allocata dinamicamente per l'array di double, con capacità raddoppiata rispetto a quella attuale.
        if (t == NULL)                                             // se realloc fallisce, restituisce NULL e quindi non possiamo aggiungere l'elemento e restituiamo il vettore originale senza modifiche.
            return v;
        v.a = t;              // se realloc ha successo, aggiorniamo il puntatore a double a con il nuovo puntatore t, che punta alla nuova sezione di memoria
        v.c = 1+2*v.c;      // aggiorniamo la capacità dell'array con la nuova capacità raddoppiata.
    }
    v.a[v.n] = e;     // aggiungiamo l'elemento e alla fine dell'array, nella posizione v.n, che è la prima posizione libera dell'array.
    v.n++;          // incrementiamo la dimensione dell'array di uno, perché abbiamo aggiunto un elemento.
    return v;
    /*Costo ammortizzato costante*/
    /* Spazio supplementare è costante: caso peggiore, Theta(v.n) spazio
    allocato ma non utilizzato.*/
}                                                               // output: n = da 0 a v.c, numero di elementi effettivamente presenti nell'array, c = da 3 a 15, capacità dell'array, cioè il numero massimo di elementi che possono essere contenuti nell'array. Potrei allocare altri 10 elementi senza dover riallocare l'array, quindi il costo ammortizzato per ogni operazione di append è costante. Se dovessi eccedere la dimensione dell'array, la funzione realloc() verrà chiamata e arriveremmo ((15*2)+1) come nuova dimensione.
// Chiedendo più memoria di quella necessaria, possiamo ridurre il numero di riallocazioni e quindi il costo totale delle operazioni di append. In questo modo, il costo ammortizzato per ogni operazione di append è costante. 
// Costo ammortizzato costante: il costo di ogni operazione di append è costante, tranne quando dobbiamo raddoppiare la capacità dell'array, che richiede tempo lineare rispetto alla dimensione dell'array. Tuttavia, il costo totale delle operazioni di append è proporzionale al numero di operazioni, quindi il costo ammortizzato per ogni operazione è costante.

/*
vector append(vector v, double e){
    double *t = realloc(v.a, (v.n+1)*sizeof(double));

    if (t==NULL)
        return v;

    v.a = t;
    v.n++;
    v.a[v.n-1] = e;

    return v;
    
}       Inefficiente perché ogni volta che aggiungiamo un elemento, dobbiamo riallocare l'intero array, il che richiede tempo lineare rispetto alla dimensione dell'array.
*/

void stampa_vector(vector v){
    int i;
    printf("[ ");
    for(i = 0; i <  v.n; i++)
        printf("%.2f, ", v.a[i]);
    printf("], n = %d, c = %d\n", v.n, v.c);
}
/*Stampa i valori dell'array v, la sua dimensione e la sua capacità, in stile liste di Python*/

vector new_vector(){
    vector v = {NULL, 0, 0};
    return v;
}