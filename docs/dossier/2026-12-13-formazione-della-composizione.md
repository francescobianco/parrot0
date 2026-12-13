# Come trovare le parti di un ragionamento

> **Statuto.** Ventiquattresimo testo della serie. Il
> [ventitreesimo](2026-12-13-prospettiva-altrui.md) terminava con una
> tabella di cui avevamo scelto noi le colonne. Qui proviamo a ricavare
> quali colonne servono. Nei §§3–5, per una famiglia ristretta di problemi,
> si ottengono le parti necessarie e una procedura che le compone, anche
> senza esempi di risposte giuste. Il §6 mostra come la stessa idea possa
> suggerire una risposta arbitraria. La sua estensione alla comprensione
> e alla memoria di parrot0 rimane congetturale.

«Ho il biglietto per la mostra delle incisioni. Quale percorso seguo?»

Sul biglietto c'è il nome della mostra. Il programma associa a ciascuna
mostra una sala. La pianta associa a ciascun ingresso una sala. Sul
pavimento, da dove mi trovo, partono tre percorsi contrassegnati da
simboli. Una legenda dice a quale ingresso arriva ciascuno.

Nella stessa busta ci sono il prezzo, la data, il numero del biglietto,
una tabella degli orari e un elenco degli artisti divisi per sala.

Chi sta leggendo ha probabilmente già messo in fila i pezzi. Io che
scrivo li ho persino elencati nell'ordine utile. Togliamo questo aiuto.
Immaginiamo che ciascuna relazione sia stata appresa in un momento
diverso e che nessuno abbia mai posto la domanda sul percorso.

**Come si scopre che bisogna interrogare anche il programma di una
mostra per scegliere fra tre segni sul pavimento?**

## 1. Un vincolo disponibile prima della risposta

Copriamo i tre simboli con tre nuovi adesivi. Facciamolo coerentemente
sul pavimento e sulla legenda. Il visitatore deve imboccare lo stesso
corridoio di prima. Chi gli dice quale simbolo seguire deve cambiare
la propria risposta come sono cambiati i segni.

Per sapere questo possiamo ancora ignorare quale corridoio sia quello
giusto. Basta conoscere la funzione dei segni e il genere di risposta
richiesta. Se invece il visitatore chiede quanto dovrà camminare, lo
stesso cambio di segni dovrebbe lasciare intatta la durata.

Consideriamo una procedura che indovina sempre il simbolo dai numeri
dei biglietti già visti. Facciamo ruotare i tre segni in modo che
nessuno rimanga al suo posto. Il numero del biglietto è lo stesso.
La procedura è costretta a dare la stessa risposta. L'impegno la
obbliga a darne una diversa. Possiamo scartare **tutte le procedure
che vedono soltanto quel numero**, senza provarne una e senza sapere
quale risposta dare.

Nel [diciannovesimo testo](2026-12-13-conoscenza-viva-e-stato.md)
serviva un seguito che separasse due storie. Nel ventitreesimo sapevamo
che in due storie servivano risposte diverse. Qui ci basta conoscere
**come si corrispondono le risposte**. Questa conoscenza può precedere
di molto la capacità di produrle.

La fonte del vincolo è una competenza già disponibile altrove.
Riportare il nome attuale di qualcosa richiede di seguire il cambio
del nome. Una persona può saperlo a proposito delle fermate di una
linea e incontrare oggi per la prima volta i simboli del museo.

## 2. Come una trasformazione indica dove cercare

Supponiamo che parrot0 riesca già a rappresentare nella IR il tipo
di oggetto richiesto, il simbolo di un percorso. La legenda espone
legami che hanno un simbolo a un'estremità. È un primo motivo per
ritrovarla nella memoria.

Ora la sola rotazione dei simboli cambia anche la legenda. La prova
precedente ha esaurito la sua utilità. Si può costruirne un'altra
**a partire dal pezzo appena trovato**.

| Simbolo | Ingresso |
|---|---|
| Cerchio | A |
| Stella | B |
| Rombo | C |

Cambiamo cerchio in stella, stella in rombo, rombo in cerchio.
Contemporaneamente cambiamo A in B, B in C e C in A in tutti i
documenti interessati. Considerata come insieme di coppie, la legenda
è tornata identica. La sua prima riga è diventata la seconda, la
seconda la terza e la terza la prima. Il simbolo da dire al visitatore
deve ancora cambiare.

Qualcosa deve quindi rendere visibile la rotazione degli ingressi.
La pianta lo fa. Supponiamo di aver ritrovato anche quella. Possiamo
ora prolungare il cambio di nomi alle sale, in modo da lasciare
intatte sia la legenda sia la pianta. Quale conoscenza se ne accorge?

Almeno due pezzi della busta, il programma e l'elenco degli artisti.
Entrambi meritano di essere considerati. Nell'esempio supponiamo per
ora che l'elenco assegni a ogni sala un artista diverso e che nessun
artista sia indicato nel biglietto o privilegiato da altri dati.
Il cambio delle sale si può prolungare agli artisti. Da quel lato
è ancora possibile rendere tutto identico.

Dal lato del programma la stessa manovra raggiunge le mostre. Qui
incontra la mostra **indicata sul biglietto**. Per lasciare fermo
quel dato la ridenominazione deve rispettare una mostra particolare.
È la prima volta che la rotazione incontra un impedimento.

In questa ricostruzione il posto di una domanda intermedia viene
dalla trasformazione che il ragionamento incompleto lascia ancora
passare. Ogni relazione trovata dice sia come cercare più lontano
sia come riconoscere un ramo che, da solo, non basterà mai.

## 3. Quando le parti viste bastano a produrre una risposta

Fissiamo un insieme finito di situazioni H, un insieme di risposte Y e
una famiglia G di cambiamenti di nomi. Comprendiamo l'identità, le
composizioni e gli inversi. Ogni g di G agisce sulle situazioni e sulle
risposte. Assumiamo che la famiglia di situazioni in esame contenga
anche tutte le versioni così rinominate.

Sia v(h) il contenuto dei pezzi che la procedura sta considerando.
Richiediamo che il cambio di nomi si possa fare su quei pezzi anche
dopo averli estratti.

    v(g h) = g v(h).

Leggere la relazione fra simboli e ingressi ha questa proprietà.
Prendere il primo simbolo in ordine alfabetico, in generale, la perde.
La condizione va controllata anche sulle operazioni che producono la
vista. Una convenzione introdotta a monte può avere già deciso la
risposta.

Cerchiamo una funzione F della vista che restituisca una sola risposta
e rispetti

    F(g v) = g F(v).

Si chiama *equivarianza*. Una risposta che rimane uguale è il caso
particolare in cui g agisce come identità sul risultato.

Per ciascuna vista raggiungibile v calcoliamo

    L(v) = { y in Y per cui g y = y ogni volta che g v = v }.

In altri termini, teniamo le risposte che restano ferme sotto **tutti**
i cambiamenti che lasciano ferma la vista. Basta che per ciascuna
risposta ce ne sia uno che la muove per escluderle tutte. Possono
essere cambiamenti diversi.

**Proposizione.** Esiste una tale F se e solo se L(v) è non vuoto
per ogni vista raggiungibile. È unica se e solo se ciascun L(v)
contiene esattamente un elemento.

**Necessità.** Se g lascia ferma v, si ha F(v) = F(g v) = g F(v).
Quindi F(v) appartiene a L(v).

**Costruzione.** Raggruppiamo le viste che si ottengono l'una dall'altra
per cambiamento di nomi. Scegliamo una rappresentante v di ogni gruppo
e un y in L(v). Sulla vista g v restituiamo g y. Se due cambiamenti g
e k portano alla stessa vista, fare g e poi l'inverso di k lascia v
ferma. Per definizione lascia fermo anche y. Quindi g y e k y
coincidono. La costruzione è ben definita e rispetta la legge richiesta.
Due scelte diverse sulla rappresentante danno funzioni diverse. □

Il risultato riguarda soltanto la legge dichiarata. Se la risposta
corretta esiste ed è unica per il compito e sappiamo che rispetta
quella legge, l'unicità sulla **vista completa** la determina. Una
vista parziale con una sola uscita compatibile richiede ancora di
stabilire che il compito sia risolvibile su quella vista. Il §6
mostrerà quanto conta questa riserva.

### 3.1 Come cercare altri pezzi

Se L(v) è vuoto, scegliamo per ogni y un cambiamento che sposti y
tenendo ferma la vista. Al più tante trasformazioni quante sono le
risposte bastano a testimoniare il fallimento. È lo stesso argomento
degli [ostacoli finiti](2026-12-13-pertinenza-e-scelta.md).

Qualunque ampliamento risolutivo deve rendere visibile almeno una
delle trasformazioni scelte. Se le lasciasse tutte invisibili, per
ogni risposta resterebbe la sua obiezione. Quando un'unica rotazione
le sposta tutte, ogni soluzione deve incontrare un pezzo che cambia
sotto quella rotazione.

Questo dà una ricerca completa nel caso di una lista finita di pezzi
già disponibili, combinabili aggiungendoli alla vista.

1. Partire dalla vista vuota o da ciò che il turno ha già impegnato.
2. Cercare una vista raggiungibile con L vuoto e conservare i cambiamenti
   che lo testimoniano.
3. Aprire un ramo per ogni pezzo ancora disponibile che, in quella
   situazione, cambi sotto almeno uno di quei cambiamenti. Ripetere.
4. Se ogni L è non vuoto abbiamo soddisfatto questo vincolo. Se rimane
   un impedimento e nessun pezzo lo tocca, quel repertorio è insufficiente.

Per ogni insieme risolutivo che estende la scelta corrente, almeno un
ramo aggiunge un suo membro. Per induzione la ricerca può raggiungere
ogni soluzione minima per inclusione. Si possono incontrare prima anche
soluzioni ridondanti. Il costo può ancora essere esponenziale e costruire
le trasformazioni può essere più difficile che scegliere i pezzi.

Il valore per una KB grande sta nella forma della richiesta. Un cambio
di nomi che tocca soltanto gli ingressi dà motivo di cercare produttori
sensibili all'identità degli ingressi. I ruoli e le dipendenze delle
procedure possono servire da indice. Se l'indice è incompleto, il
fallimento del richiamo lascia la ricerca aperta.

## 4. Una famiglia in cui emerge la composizione intera

Consideriamo una rete finita ad albero. Ciascun nodo è una specie di
oggetti con n membri. Specie diverse hanno nomi indipendenti. Lungo
ogni arco una tabella mette i membri delle due specie in corrispondenza
biunivoca. Possiamo leggerla in entrambi i versi. Un solo elemento x
di una specie S è indicato nel turno. Si richiede un elemento della
specie T. I nomi si possono permutare liberamente dentro ciascuna
specie, trasportando insieme tutte le occorrenze. I dati accessori
restano fermi e non privilegiano alcun membro delle specie.

Nel museo S indica le mostre e T i simboli. Rendiamo esplicite le
idealizzazioni. Ci sono tante mostre quante sale, una per sala,
un ingresso per sala e un simbolo per ingresso. L'ordine di stampa
delle righe è irrilevante. Le classi sono già state riconosciute.
Il repertorio di pezzi è costituito dalle singole tabelle e dal dato
x. Dobbiamo scoprire quali tabelle servano e in quale verso leggerle.

**Risultato.** Per n almeno 2, ogni procedura deterministica che
restituisce un membro di T e rispetta tutti i cambi di nome deve
disporre di x e di ogni tabella sull'unico cammino da S a T. Questi
pezzi bastano. Per n almeno 3 la funzione risultante è addirittura
obbligata sulla rete intera.

### 4.1 Necessità

Togliamo una tabella del cammino. Nella parte contenente T possiamo
scegliere una rotazione di tutti i membri di T e propagarla verso
l'esterno. Se una tabella associa a ciascun a il corrispondente b,
al nuovo nome di a facciamo corrispondere il nuovo nome di b. Essendo
la tabella biunivoca, questo prescrive esattamente una permutazione
dall'altra parte che lascia invariato l'insieme delle coppie.

L'assenza di cicli assicura che nessun nodo riceva due prescrizioni.
Lasciamo ferma tutta la parte contenente S. Ogni tabella disponibile
è identica a prima. Il dato x è rimasto fermo. Nessuna risposta in T
è rimasta ferma. Per il §3 la vista è insufficiente.

Se invece manca x, possiamo propagare la rotazione su tutto l'albero.
Anche in questo caso nessuna risposta resiste. Questo spiega perché
neppure l'intero archivio delle corrispondenze può rimpiazzare il
riferimento a *questa* mostra.

### 4.2 Costruzione e unicità

Partiamo da x e seguiamo le corrispondenze sul cammino fino a T. Il
risultato y cambia esattamente come si rinomina T. Infatti, a ogni
passo, la coppia usata prima della ridenominazione è ancora presente
con entrambi i nomi aggiornati. Si ottiene la sufficienza per induzione
sulla lunghezza del cammino.

Ora scegliamo in S una permutazione che tenga fermo x. Propaghiamola
su tutto l'albero. Per costruzione conserva la vista completa e tiene
fermo y. Al variare della permutazione iniziale si ottengono tutte le
permutazioni degli altri membri di T, perché il cammino stabilisce una
corrispondenza biunivoca fra S e T. Se n è almeno 3, qualunque membro
diverso da y può essere scambiato con un altro diverso da y. Di
conseguenza soltanto y appartiene a L. □

Il procedimento per questa famiglia è assai più economico della
ricerca del §3. Si può partire dalla specie richiesta e visitare le
relazioni incidenti fino a incontrare il riferimento dato, conservando
da dove si è arrivati. Poi si percorre la catena nel verso che porta
alla risposta. Ogni arco dell'albero va esaminato al più due volte,
oltre al costo di consultare le tabelle e di accertarne i requisiti.

La dimostrazione dice perché ricercare proprio quella catena. Vale
anche se una delle tabelle è stata acquisita stamattina, se le altre
sono in memoria da mesi e se nessuna lezione ha mai nominato insieme
i due estremi. La funzione è obbligata. Restano molti modi di
calcolarla, compreso consultare una corrispondenza composta in passato
e ancora valida. In quel caso la necessità riguarda le informazioni
da cui dipende il risultato, con il repertorio di partenza specificato.

Se il programma assegna le incisioni alla sala 7 e la pianta collega
l'ingresso B alla sala 7, dalla legenda del §2 si ottiene la stella.
Abbiamo letto il programma nel verso in cui ci era stato presentato,
la pianta e la legenda nel verso opposto. È il posto che la relazione
occupa nella composizione a determinare quale dei due ruoli chiedere.

## 5. Perché con due alternative rimane un dubbio

Nel museo del testo precedente i colori erano due. La funzione
«segui le corrispondenze e alla fine scegli l'altro colore» rispetta
ogni cambio di nomi. Con due elementi, indicarne uno determina anche
l'altro. La domanda «quale percorso devo evitare per non finire alla
mostra sbagliata?» potrebbe desiderare esattamente quella funzione.

Le parti necessarie sono le stesse, la legge sui nomi è la stessa e il
risultato è opposto. Avevamo lasciato fuori il verso dello scopo.

Possiamo risolvere il dubbio in almeno due modi. Uno è tornare alla
condizione di riuscita. Seguire il percorso proposto deve permettere
di arrivare alla sala richiesta. Proviamo le conseguenze. L'altro
modo usa una legge che lega problemi di dimensione diversa.

> Se il museo apre una sala indipendente, con un ingresso, un percorso
> e una mostra nuovi, lasciando intatte le assegnazioni precedenti,
> chi va alla vecchia mostra può continuare a seguire lo stesso segno.

Nel museo ampliato a tre sale la legge sui nomi determina un solo
segno. La legge sull'ampliamento lo trasporta al museo di due sale.
Abbiamo così ricavato il risultato in un problema ambiguo guardando
un problema **più grande** in cui c'è meno libertà di scelta.

La seconda legge è sostanziale. Per scegliere il percorso da evitare
si passerebbe da uno a due percorsi indesiderati. Per trovare l'ingresso
con meno coda potrebbe convenire proprio quello appena aperto. L'estensione
si giustifica con la conoscenza dell'uso, e una diversa lettura del
turno può toglierle il sostegno.

### 5.1 Controllo per enumerazione

Ho preso l'albero del museo con cinque nodi, compreso il ramo degli
artisti. Si possono numerare i membri di ogni nodo in modo che le
tabelle accoppino indici uguali e la mostra indicata abbia indice 0.
Si parte dalle mostre e si trasferisce la numerazione lungo l'albero.
Questo copre tutte le assegnazioni a meno di rinomina.

Per ciascuno dei 32 sottoinsiemi dei quattro archi e del riferimento
iniziale ho calcolato direttamente L. Ho enumerato le permutazioni
indipendenti dei cinque nodi. Per ogni sottoinsieme lasciato fermo
da una permutazione, ho eliminato le risposte che essa muoveva.

| Membri per specie | Ridenominazioni esaminate | Sottoinsiemi con L non vuoto | Risposte rimaste in ciascuno |
|---|---|---|---|
| 2 | 32 | 2 | 2 |
| 3 | 7.776 | 2 | 1 |
| 4 | 7.962.624 | 2 | 1 |

In tutti i casi sopravvivono il cammino completo col riferimento
iniziale e lo stesso insieme con l'aggiunta degli artisti. Il
controllo riguarda l'argomento finito. Per parrot0 il lavoro difficile
comprende riconoscere quali ipotesi autorizzino quell'argomento.

## 6. Una risposta obbligata sulla vista sbagliata

Immaginiamo che il museo conservi anche una tabella di sostituzione
dei simboli fra due edizioni della guida. Il cerchio è rimasto al
cerchio, la stella ha preso il posto del rombo e il rombo quello
della stella. Per semplicità i simboli delle due edizioni usano lo
stesso alfabeto e si rinominano insieme.

Se estraiamo soltanto la tabella delle sostituzioni, ogni rinomina
che la lascia identica deve conservare il cerchio. È l'unico elemento
che corrisponde a se stesso. Stella e rombo si possono scambiare.
Dunque L contiene il solo cerchio.

Questa è davvero la risposta obbligata a «quale segno hanno conservato?».
Supponiamo però che il percorso per le incisioni sia contrassegnato
dalla stella. Per la domanda iniziale abbiamo appena ottenuto una
risposta univoca, rispettosa di ogni rinomina e sbagliata.

Com'è possibile? Sulla vista completa ci sono ora almeno due modi
di scegliere un simbolo rispettando il vincolo. Uno passa dalla mostra,
l'altro dalla storia editoriale della guida. Abbiamo introdotto una
relazione ulteriore che distingue un simbolo per conto suo. La prova
di unicità del §4 richiedeva di poter scambiare liberamente tutti i
simboli diversi da quello raggiunto. Ora quell'operazione può cambiare
la tabella aggiunta.

Ecco una difficoltà peculiare della KB viva. **Più parrot0 sa, più
modi può trovare di individuare un oggetto per ragioni estranee alla
domanda.** In un mondo abbastanza ricco ogni cosa potrebbe finire
per essere riconoscibile in modo univoco. Le sole simmetrie del mondo
intero avrebbero allora ben poco da insegnare sulla pertinenza.

La soluzione tentata qui consiste nel far variare ciò che il compito
permette di variare separatamente. Una diversa storia editoriale
della guida, a parità di percorsi e legenda attuali, può cambiare il
simbolo rimasto uguale. Per il visitatore che usa la legenda di oggi
deve restare valido lo stesso percorso. Se invece sta cercando di
capire la vecchia guida della sorella, quella storia torna pertinente.

È essenziale poter interrogare la KB intera per giustificare la
variazione. Se proprio la vecchia edizione è ancora in uso sui cartelli
di una sala, l'indipendenza supposta può cadere. La scoperta corregge
il ragionamento e rimette in gioco un pezzo precedentemente superfluo.

## 7. Dalle catene alle operazioni con più argomenti

Un ingresso può servire più sale. Una sala può ospitare più mostre.
Un percorso può cambiare a seconda del punto da cui si parte. Non
possiamo contare sulla reversibilità di ogni relazione. Possiamo però
sviluppare l'idea del §5 di confrontare problemi di taglia diversa.

Consideriamo una biblioteca. Conosciamo il libro richiesto e la sede
in cui si trova il lettore. Da un libro sappiamo ricavare il codice
di catalogo. Da una sede sappiamo risalire al catalogo locale. Dati
un catalogo e un codice, sappiamo trovare la collocazione. Da una
collocazione completa sappiamo ricavare il piano. L'ultima operazione
può mandare molte collocazioni allo stesso piano.

«A quale piano devo salire per prendere il libro?»

Concediamo per ora che il libro sia presente in tutte le sedi in esame
con una sola collocazione per sede, che i codici siano compatibili e
che il lettore cerchi lo scaffale. Queste ipotesi ci danno operazioni
determinate e definite sui dati del problema.

Possiamo costruire un caso in cui gli oggetti disponibili hanno per
nome **il modo di ottenerli**. Partiamo da due nomi distinti per i
due dati del turno e produciamo oggetti applicando le operazioni
secondo i posti che ammettono.

    Libro          b
    Sede           s
    Codice         codice(b)
    Catalogo       catalogo(s)
    Collocazione   collocazione(catalogo(s), codice(b))
    Piano          piano(collocazione(catalogo(s), codice(b)))

In questo caso non sappiamo il nome di una sola biblioteca. Possiamo
però vedere che, per ottenere un piano, a un certo punto due ricerche
devono incontrarsi e che cosa deve fornire ciascuna. Se servono anche
gli orari, una seconda domanda può riutilizzare la sede. Se il turno
fornisce già il codice, compare un'altra via alla collocazione.

Perché questo caso costruito dovrebbe dire qualcosa sui casi reali?

### 7.1 La condizione di trasporto

Fissiamo specie, dati iniziali nominati per ruolo e una lista finita
di operazioni con argomenti e risultato di specie dichiarate.
Supponiamo che le specie e i dati iniziali siano in numero finito.
Assegniamo alle specie livelli tali che ogni operazione produca un
risultato di livello più alto di quello di ciascun argomento.
Escludiamo così la ricorsione per la durata del ragionamento.

Consideriamo tutte le interpretazioni finite di questo repertorio con
operazioni totali, ammettendo specie vuote dove nessun dato o risultato
ne richieda un membro. Un passaggio da un'interpretazione a un'altra
assegna a ciascun oggetto un oggetto della medesima specie, conserva
i dati iniziali nei loro ruoli e rispetta le operazioni. Per un'operazione
a due posti deve valere, scrivendo u per il passaggio,

    u(f(a,b)) = f′(u(a),u(b)).

Un passaggio può identificare due cose prima distinte. Può lasciare
molti oggetti dell'interpretazione di arrivo fuori dalla sua immagine.
Richiediamo che anche la risposta si trasporti con ciascuno di questi
passaggi. È una richiesta assai più impegnativa della sola rinomina.

**Proposizione.** Sotto queste ipotesi, dare una risposta di una specie
fissata in ogni interpretazione rispettando tutti i passaggi equivale
a scegliere una sola espressione costruita dai dati e dalle operazioni
e a valutarla ovunque.

**Dimostrazione.** Fra le interpretazioni ammesse c'è quella del §7
in cui gli oggetti sono le espressioni stesse. Un'operazione vi forma
l'espressione che la nomina con i suoi argomenti. La crescita dei
livelli e la finitezza del repertorio rendono finita questa costruzione.

Verso qualunque interpretazione concreta esiste un passaggio preciso.
Sostituiamo ai nomi di partenza i dati corrispondenti e valutiamo
ciascuna espressione. Questo passaggio rispetta tutte le operazioni
per costruzione. È l'unico possibile perché a ogni livello i valori
sono già determinati dalle scelte ai livelli inferiori.

Qualunque regola di risposta che rispetti i passaggi, nel caso delle
espressioni, deve restituire una delle espressioni della specie
richiesta. Trasportandola per valutazione si ottiene la sua risposta
obbligata in ogni altro caso. Nel verso opposto, la valutazione di una
stessa espressione rispetta ogni passaggio per induzione sui suoi
argomenti. □

Se manca qualunque espressione di quella specie, manca una risposta
universale di quel genere. Se ce n'è una sola, la composizione è
determinata. Se ce ne sono due, nel caso delle espressioni sono già
distinte, anche quando oggi portano entrambe al secondo piano.

### 7.2 Sapere che c'è una sola composizione senza generarle tutte

Nel frammento appena descritto basta tenere per ciascuna specie uno
dei tre valori 0, 1, 2, dove 2 significa «almeno due». Si procede in
ordine di livello.

    Per ciascuna specie si sommano
      il numero di dati iniziali di quella specie
      e, per ogni operazione che la produce,
        il prodotto dei conteggi delle specie dei suoi argomenti.
    Ogni risultato maggiore di 2 viene riportato a 2.

La somma conta le diverse radici possibili dell'espressione. Il
prodotto conta le scelte indipendenti per i posti di una radice,
anche ripetendo un argomento se è permesso. Tagliare a due dopo
ogni somma e prodotto dà lo stesso esito che farlo alla fine, perché
si opera su interi non negativi. Se un posto ha zero possibilità,
anche un prodotto parziale già arrivato a due deve poter tornare a
zero. Le operazioni senza argomenti contribuiscono una volta.

Conservando il produttore nel caso 1, si ricostruisce l'intera
composizione a ritroso dal risultato. In caso 2 si possono conservare
due costruzioni per cercare un contrasto. Il costo del conteggio è
lineare nel numero di dati, specie, operazioni e posti, dato l'ordine
dei livelli. La rappresentazione può condividere parti ripetute.
Espandere l'intera espressione in un albero può costare molto di più.

Questo calcolo sarebbe ingannevole con operazioni parziali, vincoli
fra gli argomenti o leggi che rendono uguali espressioni diverse.
Il catalogo di una biblioteca e un codice valido soltanto in un'altra
possono essere entrambi disponibili senza poter essere usati insieme.
Appena emerge una dipendenza del genere occorre conservarla nella IR.

## 8. Come si incontra una distinzione che manca alla IR

Il §7 ha pagato un prezzo. Ha ricevuto le specie e i posti delle
operazioni. Se qualcuno introducesse una specie diversa a ogni passo
proprio per rendere unica la catena desiderata, avrebbe già scritto
la soluzione.

Vediamo se la conoscenza viva offre un'altra via. Un lettore telefona
alla biblioteca centrale per sapere dove ritirare un libro. Parrot0
conosce anche la sede distaccata in cui il lettore si trova. Nella
rappresentazione corrente compaiono due oggetti della stessa specie
«sede». Entrambi possono alimentare la ricerca del catalogo. Capita
che oggi le due copie siano entrambe al secondo piano.

Una risposta riuscita può aver nascosto l'ambiguità. La costruzione
del §7.2 la conserva. Per metterla alla prova basta seguire le due
espressioni fino al primo posto in cui divergono. Qui si tratta di
quale sede fornisca il catalogo. Cerchiamo una variazione che abbia
un senso indipendente per la biblioteca.

> Se trasferiscono al terzo piano la copia della centrale, lasciando
> al suo posto quella della sede distaccata, cambia dove deve salire
> il lettore?

Dipende da dove gli è stata riservata la copia. Potrebbe essere in
viaggio per ritirarla alla centrale. Nasce una terza ipotesi, la
**sede del ritiro**. Potrebbe coincidere con quella della telefonata,
con quella in cui si trova il lettore o con nessuna delle due.

Da dove viene questa ipotesi? Se la KB sa già che ritirare una copia
richiede che la copia sia disponibile nel luogo del ritiro, il
confronto fra i due cataloghi ha fatto emergere una condizione di
un atto del mondo. La condizione fornisce il ruolo da cercare nelle
conferme di prenotazione. Potrebbe mancare ancora il modo di leggere
quel ruolo in una frase. Si torna così alla formazione della
[comprensione](2026-12-13-conoscenza-viva-e-stato.md).

La correzione può attraversare tre livelli.

1. **Il caso.** Ritrovare nella conferma la sede che custodisce la copia.
2. **Il metodo.** Per localizzare un oggetto assegnato a qualcuno,
   risalire all'atto di assegnazione e verificarne la validità attuale.
3. **La formazione.** Quando due composizioni oggi concordano, cerca
   il primo posto che hanno riempito diversamente. Varia separatamente
   ciò da cui quel posto dipende e torna alle condizioni di riuscita
   dell'atto richiesto.

Il terzo passo ha la forma degli
[schemi di formazione](2026-11-15-schemi-di-formazione.md). La
condizione è una pluralità di costruzioni nascoste dallo stesso
risultato. La mossa è la variazione separata. La misura è quanto
occorre risalire per trovare un effetto capace di cambiare il
giudizio. Se i due posti sono vincolati a coincidere per una legge
già sostenuta, separarli può produrre una storia impossibile.

## 9. Quanto è già presente e quale crescita conterebbe

I [frame di dialogo](../../kb/core/dialogue-frames.p0) espongono
relazione ed entità e possono interrogare una relazione trovata nel
turno. Nelle [decisioni](../../kb/core/decisions.p0) si risale lungo
formule dichiarate per trovare una quantità ancora da stabilire.
I [ponti](../../kb/core/bridges.p0) propongono anche il verso inverso
di una relazione a partire da coppie già incontrate. La
[disciplina dei contesti](../../kb/core/context-scope.p0) tratta la
funzionalità come conoscenza. Una relazione funzionale in un verso
può benissimo avere molti antecedenti nel verso opposto.

Questi appigli permettono di formulare una richiesta più esigente.
Una relazione appena appresa dovrebbe poter cambiare la *ricerca delle
composizioni* anche per domande che nella lezione non compaiono.

> In questa biblioteca, per i libri prenotati, dalla conferma puoi
> risalire al banco di ritiro. Ogni banco ha il suo piano.

La lezione mette a disposizione un'altra via alla specie «piano».
Potrebbe rendere finalmente risolvibile una domanda. Potrebbe anche
**togliere unicità a una soluzione precedente**. Se una persona ha
prenotato il libro e chiede dove salire, la via che finisce allo
scaffale e quella che finisce al banco possono ora divergere. La
nuova conoscenza sollecita una rilettura di «prendere il libro».

La precisazione «il ritiro al banco vale soltanto per i volumi del
deposito» dovrebbe cambiare le condizioni della via. Ritirare la
lezione dovrebbe toglierne il sostegno, preservando gli altri modi
di raggiungere la conclusione e il ricordo di come era stata ottenuta.
Il trasferimento interessante sarebbe riconoscere la stessa differenza
fra la collocazione ordinaria di un oggetto e il punto di consegna di
un ordine già preparato.

Un indice che conservasse soltanto le dipendenze della vecchia prova
non riceverebbe alcun segnale. La vecchia prova dello scaffale continua
a funzionare. Ciò che è cambiato è l'insieme dei produttori del tipo
di risultato cercato. Anche il giudizio «questa è l'unica via» ha
dunque dipendenze proprie. È un caso della distinzione fra traccia e
[circuito](2026-11-16-definire-e-isolare-un-circuito.md) che tocca
direttamente la memoria profonda.

## 10. Che cosa abbiamo guadagnato

Per il museo una trasformazione che preserva tutti i pezzi già scelti
e sposta ogni risposta dà una ragione per recuperare un pezzo nuovo.
Per la biblioteca una costruzione su espressioni permette di trovare
una composizione a più ingressi o di far emergere alternative prima
che il mondo attuale ne distingua gli esiti.

I due risultati hanno ipotesi diverse. Nel primo bastano cambi di
nome e la forma particolare della rete rende forte un vincolo debole.
Nel secondo si ammettono operazioni molto più varie e si chiede una
legge di trasporto molto più forte. Per esempio, un confronto di
disuguaglianza può cessare di valere se due oggetti vengono identificati.
Una scelta del minimo richiede che si conservi un ordine appropriato.
Una conclusione per assenza può cadere appena si aggiunge un oggetto.
Applicare indiscriminatamente il §7 cancellerebbe proprio questi
ragionamenti.

Il guadagno teorico è aver individuato una forma di conoscenza che
può guidare la ricerca *prima* di avere la procedura risolutiva.
Parrot0 può sapere che cosa dovrebbe accadere alla risposta se una
fonte viene ritirata, due nomi sono scambiati, un documento è sostituito
o una possibilità indipendente viene aggiunta. Nel caso favorevole
questo basta a formare la composizione. Negli altri casi può almeno
escludere famiglie di scorciatoie o dare una ragione per cercare un
nuovo ruolo.

Rimane una domanda da cui dipende la portata di tutta la costruzione.
**Come si impara quali variazioni sono legittime per un compito nuovo,
senza che chi le insegna debba già conoscere la soluzione?** La stessa
aggiunta che lascia intatta una direzione può cambiare una scelta,
una prova di unicità o perfino il senso di una domanda.

Il [venticinquesimo testo](2026-12-13-variazioni-legittime.md) parte
dalle condizioni che permettono di verificare un piano e dalle lezioni
che collegano l'accettazione di un esito a quella di un altro.

## 11. Precedenti e debiti

- Chandra e Harel, [*Computable Queries for Relational Data Bases*](https://www.weizmann.ac.il/math/harel/sites/math.harel/files/users/user56/ComputableQueries.pdf),
  1980. La conservazione degli isomorfismi e l'uso degli automorfismi
  per vincolare l'uscita hanno un precedente diretto nelle interrogazioni
  di basi di dati. Il §3 usa il linguaggio delle
  [azioni di gruppo](https://math.umd.edu/~pbrosnan/notes/ugalg/sect0035.html).
- Wang, Wang e Dillig, [*Relational Program Synthesis*](https://www.cs.utexas.edu/~isil/relational-synthesis.pdf),
  2018. La sintesi può ricevere vincoli che collegano più applicazioni
  di un programma. Qui interessa da quali conoscenze parrot0 potrebbe
  ricavare vincoli di questa specie.
- La [proprietà universale dell'algebra dei termini](https://ualib.gitlab.io/Terms.Basic.html)
  è il passaggio matematico del §7.1. La formulazione finita a più
  specie permette di esplicitarne qui la costruzione e il limite.
  È affine per motivazione ai [*Theorems for Free!*](https://www.research.ed.ac.uk/en/publications/theorems-for-free/)
  di Wadler, 1989. Nel §7 la conservazione dei passaggi viene assunta
  esplicitamente e va giustificata per il compito.
