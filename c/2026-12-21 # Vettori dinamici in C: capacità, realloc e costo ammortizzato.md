# Vettori dinamici in C: capacità, `realloc` e costo ammortizzato

Questa guida accompagna [`21-12.c`](./21-12.c). Seguiamo il ragionamento della lezione: partire da un array che non può crescere, provare a ridimensionarlo a ogni inserimento, capire perché questa strategia costa troppo e introdurre una capacità che cresce geometricamente.

> **Attenzione agli appunti:** l'idea del vettore dinamico è corretta, ma `remove_last` contiene un errore nella dimensione passata a `realloc` e non controlla il suo risultato. Lo segnaleremo e mostreremo la forma corretta. Anche il programma, così com'è, non libera il buffer alla fine.

## 1. L'obiettivo: un array che possa crescere

Un array C ha una lunghezza fissata quando viene creato. Se vogliamo aggiungere elementi in continuazione, possiamo:

1. scegliere in anticipo una dimensione massima, rischiando di finirla o di sprecare spazio;
2. allocare una nuova area più grande ogni volta che serve;
3. riservare una capacità maggiore della dimensione corrente e ampliare l'area solo quando è piena.

La terza idea è quella dei vettori dinamici e, con una strategia di crescita adatta, permette di avere inserimenti efficienti in media ammortizzata.

## 2. La rappresentazione: dimensione e capacità non sono la stessa cosa

Nel file la struttura è:

```c
typedef struct {
    double *a;
    int n;
    int c;
} vector;
```

- `a` punta al primo elemento di un array di `double` allocato dinamicamente.
- `n` è il numero di elementi effettivamente presenti, cioè la **dimensione**.
- `c` è il numero di elementi per cui è stata riservata memoria, cioè la **capacità**.

In ogni momento deve valere `0 <= n <= c`. Gli elementi validi sono quelli agli indici da `0` a `n - 1`; le posizioni da `n` a `c - 1`, se esistono, sono spazio riservato ma non ancora usato.

Per esempio, `n = 4` e `c = 7` descrivono:

```text
indice:  0      1      2      3      4       5       6
       [dato] [dato] [dato] [dato] [libero] [libero] [libero]
        <-------- elementi presenti -------->
        <---------------- capacità ----------------->
```

La memoria per la struttura `vector` (i tre campi) è distinta da quella per l'array `a`. La struttura è un normale oggetto C; `a` indica invece un blocco dinamico ottenuto con `realloc`. Quando la funzione termina, le sue variabili locali scompaiono, ma il blocco dinamico continua a esistere.

## 3. Stato iniziale e significato dei valori

`new_vector` crea il vettore vuoto:

```c
vector new_vector(){
    vector v = {NULL, 0, 0};
    return v;
}
```

All'inizio non ci sono elementi (`n == 0`), non è stata riservata capacità (`c == 0`) e non esiste ancora un array (`a == NULL`). È una scelta utile: non si alloca memoria finché non viene aggiunto il primo elemento.

`NULL` è un puntatore che non indica un oggetto valido. Non si può leggere o scrivere `v.a[0]` finché non è stata ottenuta memoria.

## 4. Perché le operazioni sono funzioni separate

I prototipi all'inizio del file annunciano le operazioni:

```c
vector new_vector();
vector append(vector, double);
vector remove_last(vector);
void stampa_vector(vector);
```

Ogni funzione ha una responsabilità riconoscibile:

- `new_vector` crea lo stato iniziale coerente;
- `append` inserisce in fondo e allarga l'area se necessario;
- `remove_last` toglie l'ultimo elemento e può ridurre la capacità;
- `stampa_vector` osserva e mostra lo stato senza modificarlo.

In questo modo `main` descrive la sequenza di operazioni e non deve contenere ogni volta i dettagli di allocazione. `stampa_vector` è anche utile durante lo sviluppo: mostra sia `n` sia `c`, così si può vedere quando l'array si rialloca.

Le funzioni di modifica ricevono e restituiscono una `vector` **per valore**. In C questo copia i campi della struttura, non duplica l'array puntato da `a`. Perciò il chiamante deve salvare il risultato:

```c
v = append(v, 42);
v = remove_last(v);
```

La struttura restituita contiene lo stato aggiornato e il puntatore corretto, che potrebbe essere cambiato da `realloc`. In particolare, `append(v, 42);` senza assegnazione scarterebbe il risultato.

Questa tecnica va usata con una sola copia proprietaria del buffer. Se si fa `vector w = v;`, entrambe le strutture contengono lo stesso puntatore: non sono due array indipendenti. Modificare o liberare il buffer attraverso una copia può lasciare l'altra con un puntatore obsoleto o causare una doppia `free`.

## 5. Primo tentativo: riallocare a ogni inserimento

Nel file è riportata, come commento, una versione semplice di `append`:

```c
double *t = realloc(v.a, (v.n + 1) * sizeof(double));
if (t == NULL)
    return v;

v.a = t;
v.n++;
v.a[v.n - 1] = e;
```

Ogni volta si chiede spazio esattamente per `n + 1` elementi. Il puntatore temporaneo `t` è importante: se `realloc` fallisce, restituisce `NULL` e lascia ancora valida la vecchia allocazione. Assegnare direttamente il risultato a `v.a` prima di controllarlo farebbe perdere il vecchio puntatore.

### Costo del primo tentativo

Ridimensionare può essere veloce se il blocco può essere allargato sul posto, ma `realloc` può anche dover:

1. ottenere un altro blocco;
2. copiare gli elementi esistenti;
3. liberare il blocco precedente.

Nel caso peggiore, l'inserimento numero `k` copia `k - 1` elementi: costa quindi `O(k)`. Per inserire `N` elementi, il totale nel caso peggiore è:

```text
0 + 1 + 2 + ... + (N - 1) = N(N - 1)/2 = Θ(N²)
```

Ogni singolo inserimento ha costo peggiore `O(n)` rispetto alla dimensione corrente e una lunga sequenza di inserimenti costa quadraticamente. Non possiamo basarci sul fatto che `realloc` riesca spesso a estendere il blocco sul posto: non è una garanzia dell'algoritmo.

Lo spazio occupato è vicino al numero di elementi, ma il tempo complessivo è inefficiente. Serve evitare una riallocazione a ogni aggiunta.

## 6. Secondo tentativo: mantenere capacità inutilizzata

La funzione `append` effettiva allarga il buffer solo quando è pieno:

```c
if (v.n == v.c) {
    double *t = realloc(v.a, (1 + 2 * v.c) * sizeof(double));
    if (t == NULL)
        return v;
    v.a = t;
    v.c = 1 + 2 * v.c;
}

v.a[v.n] = e;
v.n++;
return v;
```

Quando c'è ancora capacità (`n < c`), non serve `realloc`: si scrive nel primo indice libero `a[n]` e poi si incrementa `n`.

Quando l'array è pieno (`n == c`), si richiede nuova memoria. La nuova capacità è `1 + 2*c`, quindi la sequenza è:

| Capacità precedente | Nuova capacità | Quando si verifica |
|---:|---:|---|
| 0 | 1 | primo inserimento |
| 1 | 3 | inserimento successivo, quando 1 è piena |
| 3 | 7 | quando 3 è piena |
| 7 | 15 | quando 7 è piena |
| 15 | 31 | quando 15 è piena |

Non è esattamente un raddoppio: è la regola `c_nuova = 2*c + 1`. Però la capacità cresce geometricamente, con un fattore che si avvicina a 2. Nel `main`, dopo dieci inserimenti da un vettore vuoto, si arriva a `n = 10` e `c = 15`.

### Perché usare `realloc` e il puntatore temporaneo

`realloc(ptr, dimensione)` prova a ridimensionare un blocco allocato in precedenza:

- può mantenere lo stesso indirizzo;
- può spostare i dati in un altro blocco e restituire un indirizzo nuovo;
- in caso di fallimento restituisce `NULL` e il blocco originale resta allocato.

Per questo il codice fa:

```c
double *t = realloc(...);
if (t == NULL)
    return v;
v.a = t;
```

Prima controlla il risultato, poi aggiorna `v.a`. Se la riallocazione riesce, il vecchio indirizzo non va più usato: anche se `t` ha lo stesso valore numerico di prima, il codice deve considerare valido il puntatore restituito da `realloc`.

La dimensione richiesta è espressa in **byte**, non in numero di elementi. Per `c` elementi `double` si chiedono `c * sizeof(double)` byte. Una forma che mantiene automaticamente il tipo del puntatore è `c * sizeof *v.a`.

### Il costo ammortizzato degli inserimenti

Un inserimento che trova spazio libero costa `Θ(1)`. Quando la capacità è piena, una singola chiamata può dover copiare tutti gli elementi presenti e quindi costare `Θ(n)`.

Però le riallocazioni costose sono rare: dopo aver allargato, si possono effettuare molti inserimenti senza riallocare. Con crescita geometrica, il numero totale di elementi copiati durante `N` inserimenti è una somma geometrica, proporzionale a `N`, non `N²`. Perciò:

- **singolo `append`, caso peggiore:** `Θ(n)`;
- **`append`, costo ammortizzato:** `Θ(1)` per operazione;
- **N inserimenti complessivi, costo totale ammortizzato:** `Θ(N)`.

“Ammortizzato” non significa che ogni chiamata sia costante, né è una media probabilistica su input casuali. Significa che, su qualunque sequenza sufficientemente lunga di operazioni, il costo totale è limitato da una costante per operazione, più costi iniziali costanti.

### Costo in spazio

La memoria riservata è `c * sizeof(double)` byte. Poiché `c` cresce geometricamente, è sempre dello stesso ordine della quantità di elementi presenti: spazio totale `Θ(n)`.

La parte inutilizzata è `(c - n) * sizeof(double)` byte. Può essere `Θ(n)` nel caso peggiore, ma resta proporzionale al numero di elementi, invece di richiedere nuove allocazioni a ogni `append`. Quindi l'espressione “spazio supplementare costante” non è corretta se intende un numero costante di byte inutilizzati: la capacità inutilizzata può crescere linearmente; ciò che è costante è l'overhead **ammortizzato per inserimento**.

## 7. Rimozione e riduzione della capacità

Per rimuovere l'ultimo elemento basta decrementare `n`: l'ultimo elemento non fa più parte del vettore. Non è necessario spostare gli altri valori, perché si rimuove proprio dalla fine.

Se si riducesse la capacità appena `n` diventa un po' più piccolo di `c`, alternando un inserimento e una rimozione vicino alla soglia si potrebbe riallocare continuamente. La lezione introduce invece una soglia più lontana: dopo il decremento, riduce la capacità solo se il vettore è meno di un quarto pieno, e allora la porta circa a metà:

```text
se n < c/4:
    nuova capacità = c/2
```

La distanza tra le soglie di crescita e di riduzione è detta **isteresi**: impedisce che una piccola oscillazione della dimensione produca subito un'altra riallocazione. La rimozione ordinaria costa `Θ(1)`; una rimozione che riduce il buffer può costare `Θ(c)` se `realloc` sposta i dati. Con questa politica di riduzione geometrica, anche le sequenze di inserimenti e rimozioni hanno costo ammortizzato `Θ(1)` per operazione, assumendo una gestione corretta degli errori.

### Un bug nel `realloc` di `remove_last`

Nel sorgente compare:

```c
v.a = realloc(v.a, v.c / 2);
```

Questo è errato: `v.c / 2` è un numero di **elementi**, ma il secondo argomento di `realloc` è un numero di **byte**. Per un array di `double`, la richiesta dovrebbe essere calcolata come:

```c
(v.c / 2) * sizeof *v.a
```

Inoltre, assegnare direttamente il risultato a `v.a` può perdere il puntatore originale se `realloc` fallisce. La forma sicura usa un temporaneo e aggiorna capacità e puntatore solo dopo il successo. Una versione didattica corretta, mantenendo i tipi `int` degli appunti, può essere:

```c
vector remove_last(vector v) {
    if (v.n == 0)
        return v;                 /* non esiste un elemento da rimuovere */

    v.n--;
    if (v.n * 4 < v.c) {
        int nuova_c = v.c / 2;
        if (nuova_c < 1)
            nuova_c = 1;

        double *t = realloc(v.a, (size_t)nuova_c * sizeof *v.a);
        if (t != NULL) {
            v.a = t;
            v.c = nuova_c;
        }
        /* Se la riduzione fallisce, la rimozione è comunque avvenuta:
           si conserva il buffer più grande ma ancora valido. */
    }

    return v;
}
```

Nel confronto `v.n * 4 < v.c`, il fattore 4 esprime direttamente la soglia matematica `n < c/4`. Nel sorgente, invece, `v.n < v.c/4` usa divisione intera: la parte frazionaria viene scartata. Per esempio, con `c == 7`, `c/4` vale `1`, quindi la condizione originale non considera `n == 1` sotto un quarto, anche se matematicamente `1 < 7/4`. Per programmi reali si userebbero tipi per dimensioni come `size_t` e si proteggerebbe anche da overflow nei calcoli; il frammento sopra resta vicino ai tipi degli appunti.

## 8. Traccia delle operazioni del `main`

All'inizio:

```text
n = 0, c = 0, a = NULL
```

Con l'implementazione corretta, durante i dieci `append` la capacità cambia così:

```text
inserimenti:   0    1    2-3    4-7    8-10
capacità:      0    1     3       7       15
dimensione:   0    1     2-3    4-7     8-10
```

Dopo il ciclo, ci sono dieci `double` validi nelle posizioni `0..9`, con cinque posizioni ancora riservate. `remove_last` cambia la dimensione da 10 a 9; non riduce la capacità, perché il vettore è ancora ben più di un quarto pieno. L'`append` successivo aggiunge `100` nella posizione `9`, tornando a `n = 10`, `c = 15`.

Il ciclo `while (v.n > 0)` è pensato per stampare e rimuovere elementi fino a raggiungere dimensione zero. Tuttavia, **il sorgente originale non esegue in sicurezza questa sequenza**: quando `n` scende sotto un quarto di `c` (con `c == 15`, già quando si passa da `n == 3` a `n == 2`), `remove_last` chiede a `realloc` solo `c/2` byte invece di `c/2` elementi `double`. Il buffer diventa quindi troppo piccolo e le stampe successive possono leggere fuori dai limiti, con comportamento indefinito. La traccia sopra descrive il comportamento previsto dopo aver corretto la dimensione in byte e il controllo del risultato di `realloc`.

È importante anche la condizione del ciclo: `remove_last` non deve essere chiamata su un vettore vuoto. Nel codice originale una chiamata ulteriore decrementerebbe `n` a `-1`; la versione corretta mostrata sopra la protegge.

La stampa mostra soltanto gli elementi fino a `n - 1`. I valori nelle posizioni riservate ma non occupate non fanno parte del vettore e non devono essere letti.

## 9. `free`: quando la memoria viene liberata?

`new_vector` parte senza allocare. Il primo `append` ottiene memoria; le successive `realloc` possono mantenerla o spostarla. In tutti i casi, alla fine `v.a` è il puntatore da conservare e usare per liberare il buffer.

Nel `main` degli appunti manca una chiamata a `free`. Dopo che il vettore non serve più, il proprietario deve liberare il buffer:

```c
free(v.a);
v.a = NULL;
v.n = 0;
v.c = 0;
```

`free` non azzera automaticamente il puntatore né i campi della struttura. Azzerarli rende lo stato più chiaro e riduce il rischio di riutilizzare accidentalmente un puntatore ormai non valido. Non bisogna chiamare `free` due volte sullo stesso blocco, né leggere o scrivere il buffer dopo averlo liberato.

## 10. Cosa non comunica l'interfaccia attuale

`append` restituisce una `vector`, ma in caso di fallimento dell'allocazione restituisce il vettore invariato. Il chiamante può accorgersi che non è stato aggiunto nulla confrontando `n` prima e dopo, ma non riceve un esito esplicito. Per un'interfaccia robusta sarebbe più chiaro restituire un codice di successo separato e aggiornare la struttura tramite puntatore.

Inoltre:

- le funzioni dovrebbero rifiutare una rimozione quando `n == 0`;
- i calcoli di dimensione dovrebbero usare `size_t` e controllare eventuali overflow prima di moltiplicare per `sizeof`;
- ogni `realloc` va gestita con un puntatore temporaneo;
- la struttura non va copiata liberamente se le copie possono agire entrambe da proprietarie dello stesso buffer.

Questi punti non cambiano l'idea di crescita geometrica; servono a rendere affidabile un'implementazione da usare oltre l'esempio didattico.

## 11. Riepilogo dei costi

| Strategia/operazione | Caso peggiore per operazione | Costo ammortizzato | Spazio |
|---|---:|---:|---:|
| Riallocare esattamente a `n + 1` a ogni inserimento | `Θ(n)` | `Θ(n)` per inserimento | `Θ(n)` elementi allocati |
| `append` con crescita geometrica | `Θ(n)` quando rialloca | `Θ(1)` | `Θ(n)` totale, fino a `Θ(n)` inutilizzato |
| Rimozione in fondo senza riduzione | `Θ(1)` | `Θ(1)` | capacità invariata |
| Rimozione che riduce geometricamente la capacità | `Θ(n)` quando rialloca | `Θ(1)` su sequenze di operazioni | `Θ(n)` totale |

Il punto centrale è distinguere il costo di una singola operazione dal costo di una sequenza. Una riallocazione può essere lineare, ma farla solo ogni volta che la capacità geometrica si esaurisce mantiene lineare il costo complessivo di `N` inserimenti.
