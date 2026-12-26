# Creiamo una lista intersezione LI tra le due liste L0 e L1, senza duplicati.
'''Cerchiamo sulla lista più grande e inseriamo dalla lista più piccola, per ridurre il costo della ricerca, perché il costo è lineare, quindi se la lista è molto lunga, il costo diventa elevato.'''

L0 = [2,1,6,7,6,2,0]
L1 = [4,2,5,3,6,1,2]

d0 = {}
for x in L0:
    d0[x] = None # e questo è un modo, un altro modo potrebbe essere:
d1 = {x: None for x in L0} # questo è un modo più pythonico per creare un dizionario con le chiavi della lista L0 e valori None.

print(d0)
print(d1)
# Costo lineare O(n) per creare il dizionario, dove n è la lunghezza della lista L0.

# Vogliamo iterare sul dizionario più piccolo, quindi dobbiamo confrontare le lunghezze delle due liste e creare il dizionario sulla lista più piccola.
d0, d1 = (d0, d1) if len(L0) < len(L1) else (d1, d0)

d_int = {}
for x in d0:
    if x in d1:
        d_int[x] = None # inseriamo l'elemento x nel dizionario d_int se è presente in entrambi i dizionari d0 e d1.
        
# Oppure potrei scriverlo così:
d0, d1 = (d0, d1) if len(L0) < len(L1) else (d1, d0)
d_int = {}
d_int = {x: None for x in d0 if x in d1} # questo è un modo più pythonico per creare il dizionario d_int con le chiavi presenti in entrambi i dizionari d0 e d1.

L_int = list(d_int.keys()) # creiamo la lista L_int con le chiavi del dizionario d_int, che sono gli elementi presenti in entrambe le liste L0 e L1.
print(L_int) # [2, 1, 6] # gli elementi presenti in entrambe le liste L0 e L1, senza duplicati.

# Rendiamola più interessante
L = [1, 'zero', True, 1, 2.0, 'zero', ('a', 'b', 'c'), True, 'IV', 2.0, 1]
# Ogni elemento della lista deve diventare una chiave di un dizionario, e il valore associato a ciascuna chiave sarà il numero di volte che l'elemento appare nella lista.
# Scansiono la mia lista, se l'elemento non è presente lo inserisco e assegno valore 1, se è presente incremento il valore di 1.
d = {}
for x in L:
    if x not in d:
        d[x] = 1
    else:
        d[x] += 1
print(d) # {1: 5, 'zero': 2, True: 2, 2.0: 2, ('a', 'b', 'c'): 1, 'IV': 1}

'''Metodo get: cosa fa get?'''
# Il metodo get() è un metodo dei dizionari che restituisce il valore associato a una chiave, se la chiave è presente nel dizionario.
# Se la chiave non è presente, restituisce un valore di default (che può essere specificato come secondo parametro).
# Esempio:
print(d.get(1)) # 5
print(d.get('zero')) # 2
print(d.get('non presente', 'valore di default')) # valore di default
print(d.get(0, 100)) # 100, perché 0 non è presente nel dizionario d, quindi restituisce il valore di default 100.

# Quindi, ritornando al nostro problema:
for x in L:
    d[x] = d.get(x, 0) + 1 # se x è presente nel dizionario d, restituisce il valore associato a x, altrimenti restituisce 0. Poi incrementa il valore di 1.

print(d) # {1: 5, 'zero': 2, True: 2, 2.0: 2, ('a', 'b', 'c'): 1, 'IV': 1}

'''è più efficiente usare il metodo get() rispetto a usare l'operatore in, perché è una libreria che agisce su basso livello.'''

# Si incontra un eccezione
# In python posso controllare questa eccezione e usarla come possibile funzionamento corretto del programma che viene gestito separatamente
# Se incontro un errore, fai qualcosa, altrimenti fai qualcos'altro. Questo è il concetto di gestione delle eccezioni in Python.
# Esegue l'altro ramo nel caso in cui il flusso del programma incontra un'eccezione, altrimenti esegue il principale.

for x in L:
    try:
        d[x] += 1 # se x è presente nel dizionario d, incrementa il valore associato a x di 1.
    except KeyError: # se x non è presente nel dizionario d, viene sollevata un'eccezione KeyError.
        d[x] = 1 # quindi inserisco la coppia (x, 1) nel dizionario d.
        
print(d) # {1: 5, 'zero': 2, True: 2, 2.0: 2, ('a', 'b', 'c'): 1, 'IV': 1}

# Supponiamo di avere una lista di interi o tipi di dati sul quale è definita una funzione
def occorrenze(a):
    '''Restituisce un dizionario con le occorrenze di ciascun elemento della lista a.'''
    d = {}
    for x in a:
       d[x] = d.get(x, 0) + 1
    
    return d
L = [5, 3, 1, 5, 8, 4, 1, 0, 3, 4, 1, 8]

d_occ = occorrenze(L)
print(d_occ) # {5: 2, 3: 2, 1: 3, 8: 2, 4: 2, 0: 1}
# Questo è un esempio di utilizzo della funzione occorrenze. Funzionamento: la funzione scansiona la lista L 
# e crea un dizionario d_occ con le chiavi come gli elementi della lista
# e i valori come il numero di volte che ciascun elemento appare nella lista.

M = max(L)

L_sort = []
for x in range(M+1):
    # Aggiungere [x]*d_occ(x) alla lista L_sort, se x è presente nel dizionario d_occ. 
    # Quello che NON dobbiamo fare è usare una concatenazione di liste, perché è un'operazione costosa, ci porterebbe a creare una nuova lista con cui operare.
    # Dobbiamo usare il metodo append() per aggiungere gli elementi alla lista L_sort.
    for _ in range(d_occ[x]): # se x è presente nel dizionario d_occ, aggiungo x alla lista L_sort d_occ[x] volte.
        L_sort.append(x) # aggiungo x alla lista L_sort.
        
    L_sort.extend([x] * d_occ[x]) # aggiungo x alla lista L_sort d_occ[x] volte.

# append e extend sono identiche dal punto di vista della funzionalità, dal punto di vista del costo della complessità asintotica identiche, 
# ma cambiano le costanti, perché append() è più efficiente di extend() quando si aggiunge un singolo elemento alla lista.

# Usando extend() come sopra otterrò un KeyError se x non è presente nel dizionario d_occ, quindi devo usare il metodo get() per evitare l'eccezione KeyError.
L_sort.extend([x] * d_occ.get(x, 0)) # aggiungo x alla lista L_sort d_occ[x] volte, se x è presente nel dizionario d_occ, altrimenti non aggiungo nulla.
print(L_sort) # [0, 1, 1, 1, 3, 3, 4, 4, 5, 5, 8, 8]

# La complessità dipende dalla lista naturalmente, ma anche dal ciclo for x in range(M+1):, 
# perché se M è molto grande, il ciclo for sarà molto lungo, quindi la complessità sarà O(M+n), dove n è la lunghezza della lista L.
# Avrà un costo che dipenderà da M. Andiamo a vedere a quanto corrisponde il costo dell'intera operazione aggiungendo anche il costo della costruzione del dizionario. 
# Quanto mi costa?
    # Mi costa tempo lineare O(n)
    # M iterazioni, quindi O(M)
# Possiamo essere più raffinati e ragionare in questo modo:
# quando x = 0, devo aggiungere occorrenze di 0, quindi d_occ[0] volte, quando x = 1, devo aggiungere occorrenze di 1, quindi d_occ[1] volte, e così via fino a M.
# Quindi il costo totale sarà O(n + M), dove n è la lunghezza della lista L e M è il massimo valore presente nella lista L.
# Sommatoria: O(n + M) = O(n + max(L)), dove n è la lunghezza della lista L e max(L) è il massimo valore presente nella lista L.
# il costo del for è lineare in M, ma non è esattamente così, perché nel caso in cui x non è presente nel dizionario d_occ, 
# il costo sarà O(1), quindi il costo totale sarà c*Sigma 1+ d_occ[x])
# se x non è una chiave vado al prossimo, se x è una chiave farò tanti append() quanti sono i valori associati a quella chiave, 
# quindi il costo totale sarà (c*M + c*Sigma(d_occ[x]) = O(M + n), dove n è la lunghezza della lista L e M è il massimo valore presente nella lista L.
'''In totale, abbiamo costo O(n+M), dove n è la lunghezza della lista L e M è il massimo valore presente nella lista L.'''

# Codice del professore:
# %%
L0 = [2, 1, 6, 7, 6, 2, 0]
L1 = [4, 2, 5, 3, 6, 1, 2]

d0 = {}
for x in L0:
    d0[x] = None

d1 = {x:None for x in L1} 



d0, d1 = (d0, d1) if len(d0) < len(d1)\
    else (d1, d0)

d_int = {}

#for x in d0:
#    if x in d1:
#        d_int[x] = None

d_int = {x:None for x in d0 if x in d1}

L_int = list( d_int.keys() )

print(L_int)

# %%

L = [1, 'zero', True, 1, 2.0,'zero',\
     ('a', 'b', 'c'), True , 'IV', 2.0, 1]

d = {}

for x in L:
    if x not in d:
        d[x] = 1
    else:
        d[x] += 1

print(d)

# %%
print(d.get(0, 100))

# %%

d = {}

for x in L:
    d[x] = d.get(x, 0) + 1

print(d)

# %%

d = {}

for x in L:
    try:
        d[x] += 1
    except KeyError:
        d[x] = 1

print(d)

# %% ORDINAMENTO PER CONTEGGIO

def occorrenze(a):
    d = {}

    for x in a:
        d[x] = d.get(x, 0) + 1

    return d

L = [5, 3, 1, 5, 8, 4, 1, 0, 3, 4, 1, 8]

# n = len(L)

d_occ = occorrenze(L) # Theta(n) in media

print(d_occ)

M = max(L)

L_sort = []
for x in range(M+1): # M iterazioni
    # aggiungere [x]*d_occ[x] a L_sort
    
    #for _ in range(d_occ[x]):
    #    L_sort.append(x)
    
    L_sort.extend([x]*d_occ.get(x,0))

print(L_sort)
# %%

# Questo codice serve a contare le occorrenze di ciascun elemento in una lista e a creare una nuova lista ordinata basata su queste occorrenze.
# La funzione occorrenze(a) restituisce un dizionario con le chiavi come gli elementi della lista a e i valori come il numero di volte che ciascun elemento appare nella lista.
# La lista L_sort viene poi creata iterando su tutti i valori da 0 a M (il massimo valore nella lista originale) e aggiungendo ciascun elemento x alla lista L_sort tante volte quante sono le sue occorrenze, utilizzando il metodo extend() per evitare eccezioni KeyError.
# La complessità totale dell'operazione è O(n + M), dove n è la lunghezza della lista originale L e M è il massimo valore presente nella lista L.