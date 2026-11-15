# La chiusura sotto astrazione

> **Statuto.** Teoria, quinto documento. Approfondisce la condizione che il
> quarto ([`2026-11-15-soglia-nel-mezzo-discreto.md`](2026-11-15-soglia-nel-mezzo-discreto.md),
> «D») indicava come quella da cui dipende la trasferibilità di tutto (D§5.2):
> *il circuito di accoppiamento deve poter prendere come incognite i propri
> prodotti.* Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei
> flussi, «A» gli autoproblemi, «S» ancoraggio-accoppiamento-scala.
>
> **Che cosa questo documento fa.** D§5.2 enunciava la condizione in una riga.
> Qui si chiede: *che cosa sono, esattamente, i prodotti?* *quante chiusure
> sono?* *che cosa deve essere vero del mezzo perché valga?* *che cosa decide
> quali astrazioni tenere?* E corregge due formulazioni dei documenti
> precedenti che, guardate da vicino, erano sbagliate.
>
> **Livelli.** §2 poggia su una teoria matematica nota (riletta in questa
> sessione); §8 riporta precedenti, tre riletti e gli altri a memoria; il
> resto è argomento mio.

---

## 1. La domanda, resa precisa

Il circuito di accoppiamento (S§2.2) prende due insiemi di incognite
compresenti e li fa assestare l'uno sull'altro. Ciò che esce da un
accoppiamento sono **tre specie di cose**:

- un **abbinamento**: questa incognita va con quella;
- una **classe di riempitivi**: le cose che vanno negli stessi posti;
- una **classe di posti**: i posti che accettano le stesse cose.

«Chiusura sotto astrazione» significa che ciascuna di queste tre può rientrare
come incognita in un accoppiamento successivo. Detto così è ancora vago. Va
chiarito *che struttura hanno* quei prodotti, perché è da lì che dipende se la
chiusura è possibile, quanto costa, e dove si ferma.

---

## 2. I prodotti dell'accoppiamento sono un reticolo

### 2.1 Riempitivi e posti si definiscono a vicenda

Si prenda la tabella più semplice che un accoppiamento produce: quali
riempitivi sono comparsi in quali posti. Una **classe di riempitivi** è un
insieme di cose che condividono certi posti; una **classe di posti** è un
insieme di posti che condividono certi riempitivi. Ciascuna è definita
dall'altra: è, in piccolo, l'autoproblema di A§1.2.

Esiste una teoria matematica esatta di questa situazione — l'**analisi formale
dei concetti** — e dice tre cose che servono (Wille 1982; riletta in questa
sessione da fonti secondarie concordi).

1. Data la tabella, le coppie *(insieme di riempitivi, insieme di posti)* che
   si determinano a vicenda — tutti e soli i riempitivi che stanno in quei
   posti, tutti e soli i posti che accettano quei riempitivi — **esistono e
   sono calcolabili**. Si chiamano concetti formali. Sono i punti fissi di
   un'operazione di chiusura.
2. Questi concetti **non formano una partizione: formano un reticolo.** Sono
   ordinati dal più generale (molti riempitivi, pochi posti in comune) al più
   specifico (pochi riempitivi, molti posti in comune), e due concetti
   qualunque hanno sempre un concetto più generale che li contiene entrambi e
   uno più specifico contenuto in entrambi.
3. Il reticolo **è determinato dalla tabella**. Non c'è niente da scegliere:
   né quante classi, né a quale granularità.

### 2.2 Una correzione: non una partizione, un reticolo

S§1.3 diceva: *«non ci sono due autoproblemi, ce n'è uno, la partizione per
posto, e grammatica e significato sono i nomi delle sue estremità»*. La
sostanza regge; la parola **partizione** è sbagliata, e l'errore non è
innocuo.

Una partizione mette ogni cosa in una classe sola, e costringe a decidere *a
quale granularità* tagliare. Un reticolo non taglia: **ogni cosa sta in tutte
le classi a cui appartiene, a tutte le granularità insieme.** *book* è nella
classe di ciò che segue un articolo e in quella di ciò che regge un oggetto; è
fra le cose che si leggono e fra le cose che si posano su un tavolo. Nessuna
di queste appartenenze esclude le altre.

La «risoluzione» di S§1.3 non è dunque un parametro da regolare: è **l'altezza
nel reticolo**. La specie grammaticale sta in alto (classi grandi, pochi posti
in comune); il significato fine sta in basso (classi piccole, moltissimi posti
in comune). Il continuo fra grammatica e significato è il reticolo percorso
dall'alto al basso.

### 2.3 La somiglianza, senza numeri

Dal reticolo viene anche ciò che T§8 dichiarava mancante: una **somiglianza
graduata che non è una grandezza**.

Due cose sono tanto più simili quanto più in basso sta il concetto più
specifico che le contiene entrambe. *dog* e *cat* si incontrano molto in
basso; *dog* e *idea* solo in cima. Non serve una distanza: serve *dove si
incontrano*. È una gradualità fatta di struttura, come quella che T§3.4
chiedeva per il sostegno.

Con questo, la terza cosa che T§8 metteva fra quelle che il substrato
simbolico «non ha» — il grado — ha la stessa risposta della somiglianza: non è
data, è prodotta.

---

## 3. Tre chiusure, non una

La chiusura che D§5.2 enunciava è in realtà **tre chiusure diverse**, a seconda
di *quale* prodotto rientra e *come*. Sono indipendenti, e servono tutte.

### 3.1 Chiusura verticale: le classi diventano riempitivi

Un concetto del reticolo viene trattato come una cosa sola. Le cornici non
sono più «*the* — *dog* — *barks*» ma «articolo — cosa — azione». È la
chiusura di D§5.2, e produce la **tassonomia**: classi, classi di classi.

### 3.2 Chiusura orizzontale: le sequenze diventano unità

Una *sequenza* di luoghi che, presa insieme, occupa il posto che occupa un
luogo solo, viene trattata come un luogo. «*the old dog*» sta dove sta
«*Rex*»: è un'unità. È la prova di sostituzione della sintassi, ed è il modo
in cui nascono i **costituenti** — il sintagma, la proposizione.

È una chiusura diversa dalla prima: non raggruppa cose simili, **compone cose
adiacenti**. T§3.2 diceva che un luogo può essere «una parola, un sintagma,
una proposizione» senza dire da dove vengano i luoghi composti: vengono da
qui.

### 3.3 Chiusura di secondo ordine: le regolarità diventano riempitivi

Il terzo prodotto è il più sottile. Non una classe né un'unità, ma una
**regolarità su come le classi si formano**: *quale dimensione conta* per una
certa specie di cose, *che specie di relazione* è questa. «I nomi di oggetti
si estendono per forma» (D§5.3) è una regolarità di questo tipo; «questa
relazione è tutto-parte, e allora ha un verso» lo è anch'essa.

Una regolarità di secondo ordine, una volta assestata, **cambia il modo in cui
si assestano gli accoppiamenti del primo**: dice in anticipo lungo quale
dimensione cercare. È ciò che permette di imparare da un solo esempio.

### 3.4 Le tre insieme danno la ricorsione

Prese insieme, le tre chiusure producono qualcosa che nessuna dà da sola. Se
una sequenza può diventare un'unità (orizzontale), e quell'unità appartiene a
una classe (verticale), allora una cornice definita su classi può contenere,
in uno dei suoi posti, **un'unità fatta con la stessa cornice**. Una
proposizione dentro una proposizione. La ricorsione della lingua non richiede
un principio a parte: è la chiusura orizzontale e quella verticale applicate
una all'altra.

---

## 4. Perché l'astrazione abbassa la soglia

D§4 diceva che la soglia dipende dai legami per nodo, e che le classi ne
aggiungono. Qui si può dire *di quanto*, e perché l'effetto si accumula.

Una cornice scritta su parole è rara: «*the dog barks*» compare poche volte.
La stessa cornice scritta su classi — «articolo, cosa, azione» — raccoglie
**tutte** le frasi di quella forma. Se le parole sono *N* e le classi *C*, una
cornice a tre posti su classi raccoglie i casi di circa *(N/C)³* cornici su
parole. A ogni passo di astrazione **il materiale utile per ipotesi cresce
geometricamente**, mentre il materiale grezzo resta lo stesso.

Ne seguono due cose.

**La torre si arrampica da sola.** Lo stesso corpo di testo, insufficiente a
far assestare le cornici su parole, è abbondante per le cornici sulle classi
che quelle parole hanno prodotto. Ogni piano raggiunto rende statisticamente
accessibile il successivo. È il motivo per cui la soglia, per un mezzo chiuso
sotto astrazione, non è la soglia del piano più basso.

**C'è una forza contraria.** Salendo, le strutture diventano più lunghe e più
rare: una regolarità che lega l'inizio e la fine di un discorso compare meno
di una che lega due parole vicine. La torre sale finché il guadagno del
raggruppare supera la rarità del lungo. Dove i due si pareggiano c'è il tetto
di ciò che quel materiale può insegnare — ed è una previsione: ciò che è
locale si impara prima e con meno; ciò che è lungo richiede più materiale,
*anche* con tutta l'astrazione disponibile.

---

## 5. La condizione sul mezzo: un solo formato

Che cosa deve essere vero del mezzo perché le tre chiusure valgano? Una cosa
sola, e precisa.

Perché un prodotto possa rientrare come incognita, **deve avere la stessa
forma di ciò che entra**. Una classe deve essere un oggetto dello stesso tipo
di una parola; un'unità composta, dello stesso tipo di un luogo semplice; una
regolarità, dello stesso tipo di ciò su cui verte. Se una classe è scritta in
un formato e una parola in un altro, il circuito che accoppia parole non può
accoppiare classi: serve un secondo circuito, scritto apposta. E poi un terzo
per le classi di classi.

In un trasformatore questa condizione è soddisfatta **gratuitamente**, ed è il
contenuto vero di P1. Ogni componente scrive nello stesso mezzo e *nello stesso
formato* da cui legge: ciò che uno strato produce è, per lo strato dopo,
indistinguibile da un ingresso. La chiusura sotto astrazione non è stata
progettata: è una conseguenza del mezzo unico.

Questo precisa la teoria in un punto dove era troppo larga. T§4 enunciava P1
come «mezzo unico». Non basta:

> **P1, precisato — mezzo unico e formato unico.** Tutto ciò che il sistema
> produce deve stare nel campo nella stessa forma di ciò che riceve. Un
> prodotto che ha bisogno di un lettore suo non è rientrato: è uscito.

È una condizione dura per un substrato simbolico, perché la tentazione
opposta è naturale e ha buone ragioni locali: dare a ogni specie di cosa il
suo predicato, la sua tabella, il suo lettore. Ogni volta che lo si fa, si
apre un piano in cui il circuito di base non arriva — e quel piano andrà
costruito a mano.

---

## 6. Che cosa decide quali astrazioni tenere

Il reticolo del §2 è determinato, ma è **enorme**: il numero dei concetti può
crescere esponenzialmente con la tabella, e una sola eccezione spezza un
concetto in due. Tenere tutto non è possibile, e non è nemmeno desiderabile.
Serve un criterio. Ce ne sono due, e si completano.

### 6.1 La frequenza: quali concetti esistono abbastanza

Il primo taglio è quello di D§5.4: si tengono i concetti con abbastanza
sostegno, e si costruiscono dal piccolo al grande. Risolve l'esplosione. Non
risolve *quale* fra più astrazioni concorrenti sia quella giusta.

### 6.2 L'economia: un'astrazione vale se accorcia

Il secondo criterio è più profondo. **Un'astrazione si tiene se, usandola,
tutto ciò che si è visto si descrive in meno.** Una classe che permette di
scrivere cento cornici come una è un guadagno; una classe che ne raggruppa due
e richiede tre eccezioni è una perdita. Il criterio non guarda a che cosa
l'astrazione *sia*: guarda a quanto fa risparmiare.

È un principio noto — la lunghezza minima di descrizione — ed è stato usato
proprio per far emergere struttura linguistica senza supervisione: un sistema
che riceve solo un corpus, senza dizionario e senza regole, e ne ricava la
morfologia scegliendo l'analisi che rende più breve la descrizione
complessiva (Goldsmith 2001; riletto in questa sessione).

Tre ragioni lo rendono il criterio giusto per questa teoria.

**È la strozzatura, senza la ristrettezza.** T§1.3 diceva che la condivisione
nasce dove lo spazio è stretto, e P7 chiedeva di *porre* quel vincolo. Ma un
substrato simbolico non ha uno spazio stretto, e un vincolo scelto si aggira
(T§10.5). L'economia dà lo stesso effetto per un'altra via: non vieta la
scorciatoia, **la fa costare**. Una regola scritta per un caso non accorcia
niente; un percorso condiviso accorcia in proporzione a quanti casi copre.
P7 va letto così: non un limite alla capacità, ma un criterio di
permanenza.

**Coincide con l'attesa.** Descrivere in meno e prevedere meglio sono la
stessa cosa vista da due lati: ciò che si prevede bene non va scritto. Il
criterio d'economia non è un principio in più rispetto a P8: è P8 applicato a
ciò che si conserva invece che a ciò che si legge.

**È interno.** Non è un giudizio sul comportamento. È una proprietà dello
stato del sistema rispetto a ciò che ha visto — e per questo non cade sotto
l'argomento di T§1.1, che riguarda i segnali definiti sull'uscita.

### 6.3 A quale altezza si attacca un vincolo

Dal reticolo e dall'economia segue una regola che finora mancava. Un vincolo
appreso va attaccato **al concetto più generale per cui vale**, e non più in
alto. Più in basso spreca (lo si dovrebbe ripetere per ogni membro); più in
alto mente (lo si attribuisce a cose per cui non vale).

Da lì scende ai membri **per presunzione**, e si ferma dove un'informazione
più specifica lo contrasta. È l'inibizione di P4 usata lungo il reticolo: *lo
specifico contrasta il generale*. Un'eccezione non spezza la classe: resta
sotto di essa come contrasto. Questo ripara la fragilità del §6 (una
eccezione, un concetto spezzato) senza rinunciare all'esattezza.

---

## 7. La chiusura è accoppiamento fra piani

Resta da dire la cosa che rende la chiusura **non un meccanismo in più**.

Fin qui la si è descritta dal basso: gli elementi producono classi, le classi
rientrano. Ma un concetto alto, una volta assestato, fa anche il lavoro
inverso: **prevede** che specie avrà ciò che riempie i suoi posti. È l'attesa
che dà la specie alla parola ignota (A§5.5). Il piano alto vincola il basso
tanto quanto il basso costruisce l'alto.

Dunque due piani adiacenti sono **due insiemi di incognite che si restringono
a vicenda**: quali classi esistono dipende da dove stanno gli elementi; dove
sta un elemento dubbio dipende da quali classi esistono. È la definizione di
accoppiamento di S§2.1, alla lettera.

> La chiusura sotto astrazione non è una condizione aggiunta al circuito di
> accoppiamento. **È il circuito di accoppiamento applicato fra un piano e
> il successivo.**

Il che riduce l'intera teoria a un punto solo: un mezzo con un formato unico,
e un solo movimento — l'accoppiamento — che agisce fra elementi, fra elementi
e posti, e fra piani. Il mantra del progetto «astrai fino al punto fisso» è,
letto qui, la descrizione di quel movimento lasciato arrivare in fondo: si
smette di astrarre quando nessuna astrazione ulteriore accorcia.

---

## 8. Anche questo l'avevamo davanti

La chiusura sotto astrazione, in forma discreta, è stata proposta e in parte
realizzata più volte.

*Riletto in questa sessione.* Un algoritmo non supervisionato che, dato un
corpus di sequenze, ne **distilla ricorsivamente strutture gerarchiche**,
cercando sequenze significative che ricorrono; provato su grammatiche
artificiali con migliaia di regole, su lingue diverse come inglese e cinese, e
su sequenze di proteine (Solan, Horn, Ruppin, Edelman 2005). È chiusura
orizzontale e verticale insieme, in un mezzo discreto. L'induzione della
morfologia per lunghezza minima di descrizione (Goldsmith 2001), già citata. E
l'analisi formale dei concetti (§2).

*A memoria, non riverificato.* Il programma dei linguisti strutturalisti di
metà Novecento era esattamente questo: procedure di scoperta **a livelli**, in
cui le unità ricavate per distribuzione a un piano — i fonemi — diventano gli
elementi dell'analisi distribuzionale al piano successivo — i morfemi, poi le
classi, poi le costruzioni (Harris 1951). Fu abbandonato come troppo
ambizioso. La segmentazione in sottoparole usata dagli LLM stessi fonde
ripetutamente la coppia di simboli più frequente in un simbolo nuovo e
ricomincia: chiusura orizzontale per frequenza, discreta, applicata prima che
il modello veda una sola parola. I tentativi di acquisizione non
supervisionata del lessico per compressione (de Marcken 1996; cercato in
questa sessione e non trovato).

La vicenda è quella di S§4.3. Ogni volta: un procedimento discreto, generale,
cieco al contenuto, che a scala di laboratorio produce risultati *modesti e
corretti* — classi plausibili, costituenti plausibili — e che nessuno ha
motivo di considerare la soluzione del problema della comprensione, perché a
quella scala non lo è.

Va aggiunto ciò che questa volta la storia **non** dice. Nessuno di questi
sistemi aveva le quattro cose insieme: le tre chiusure, il formato unico, il
criterio d'economia, e l'assestamento ritirabile di D§6.2. Ne avevano una o
due. Non so se averle tutte cambi la natura del risultato o solo la sua
qualità; è la domanda aperta più seria di questo documento.

---

## 9. Dove può fallire

**L'errore al piano alto pesa di più.** Una classe sbagliata non sbaglia un
caso: propaga un vincolo falso a tutti i suoi membri. La difesa è nel §6.3 —
il vincolo scende per presunzione e si ferma al contrasto — e in D§6.2: una
classe che accumula contrasti si spezza, cioè si scende nel reticolo. Ma il
costo di disfare una classe cresce con ciò che vi è stato appoggiato sopra.

**I piani alti hanno pochi appoggi diretti.** Un'astrazione lontana dal
materiale è sostenuta quasi solo da altre astrazioni. Una torre può stare in
piedi per coerenza interna e non corrispondere a niente: è il punto fisso
sbagliato di A§2.5, in verticale.

**Il formato unico può costare l'esattezza.** Dare la stessa forma a una
parola, a una classe e a una regola è ciò che la chiusura richiede. Ma una
forma abbastanza generale da contenerle tutte è una forma povera, e ciò che
ogni specie aveva di proprio va espresso altrove. Dove, non lo so dire.

**L'economia è miope.** Un'astrazione che accorcia *adesso* può impedirne una
migliore *dopo*: il criterio sceglie il guadagno locale. I modelli continui
hanno lo stesso difetto (la scorciatoia semplice che ritarda la struttura,
A§3), e lì si è visto che sopprimerla per un tratto migliora l'esito. Quale
sia il corrispondente qui non lo so.

**Il reticolo può non bastare al significato fine.** Tutto il §2 parte da una
tabella a due valori: questo riempitivo è comparso in questo posto, o no. Il
significato fine dipende forse da *quanto spesso*, *in che ordine*, *con che
cosa intorno*. È possibile che la parte bassa del reticolo — dove dovrebbe
stare il significato — sia esattamente quella che una tabella a due valori
non regge.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che esistano
competenze linguistiche che richiedono, per essere acquisite, un prodotto di
forma diversa da ciò che entra; che un criterio d'economia, portato in fondo,
selezioni scorciatoie invece di percorsi condivisi; che la chiusura orizzontale
e quella verticale, applicate l'una all'altra, non producano la ricorsione
osservata ma strutture che la lingua non ha.

---

## 10. Letto nel progetto

Il corpus dei piani ha girato attorno a questa nozione con **quattro nomi**,
senza riconoscere che erano uno.

- *«Estendibilità del punto d'ingresso e chiusura sotto composizione sono due
  proprietà diverse»* (`quadro-preliminare-kb-viva.md`): un ramo nuovo entra,
  ma il suo risultato non può fare da operando a un altro ramo. È la mancanza
  della chiusura, vista dal lato della conoscenza.
- *«Radice, circolo, riga a mano»* (`radici-insegnabilita.md`): un **circolo**
  è una lezione che estende la propria forma. È la chiusura, vista dal lato
  dell'insegnamento.
- *Il livello A3*, «la lezione che crea una forma di lezione»
  (`train-the-learning-process.md`): la chiusura di secondo ordine.
- *Il mantra «astrai fino al punto fisso»*: la chiusura verticale, come
  disciplina.

E una quinta formulazione, la più vicina: il mantra sulla **specie delle
relazioni** («prima di incolpare il lettore o la domanda, cerca la dimensione
che alla KB manca per descrivere se stessa»). È la chiusura di secondo ordine
del §3.3, scoperta su un caso.

Il §5 dice perché, pur avendola nominata quattro volte, il progetto non l'ha:
in parrot0 una parola, una classe di parole, una forma di turno, una regola e
una lezione sono **cinque formati**, ognuno col suo lettore. Ciò che un
circuito produce in un formato non rientra in un altro. Ogni piano è stato
costruito, e ogni piano nuovo andrà costruito.

---

## 11. Che cosa questo documento cambia nei precedenti

- **S§1.3**: «partizione per posto» va letto **«reticolo per posto»** (§2.2).
  La «risoluzione» è l'altezza nel reticolo.
- **T§8** dava tre cose che il substrato simbolico non ha: la somiglianza, il
  grado, la strozzatura. Dopo D e questo documento: la somiglianza è il punto
  d'incontro nel reticolo (§2.3); il grado è struttura (§2.3, T§3.4); la
  strozzatura è l'economia (§6.2). Nessuna è *data*; tutte sono *prodotte*, se
  il mezzo ha un formato unico.
- **T§4, P1** è precisato: mezzo unico **e formato unico** (§5).
- **T§4, P7** è riletto: non un limite imposto alla capacità, ma un criterio
  di permanenza — si tiene ciò che accorcia (§6.2). Cade così l'obiezione di
  T§10.5 (un vincolo scelto si aggira): un costo non si aggira.
- **D§5.2** enunciava una chiusura; sono tre, e insieme danno la ricorsione
  (§3).
- **D§7.3** chiedeva se due piani bastino. La risposta di §4 è che il numero
  dei piani non è una scelta: la torre sale finché il raggruppare rende più
  di quanto il lungo sia raro.
- **La teoria si riduce**: un mezzo a formato unico, un movimento
  (l'accoppiamento) che agisce anche fra piani, un criterio di permanenza
  (l'economia). I nove principi di T e A sono conseguenze o precisazioni di
  questi tre.

---

## 12. Fonti

Rilette in questa sessione, da fonti secondarie e riassunti:
- Wille, *Restructuring Lattice Theory: An Approach Based on Hierarchies of
  Concepts*, 1982; Ganter e Wille 1999 — concetto formale, estensione e
  intensione, connessione di Galois, reticolo dei concetti.
  [en.wikipedia.org/wiki/Formal_concept_analysis](https://www.wikipedia.org/wiki/Concept_lattice)
- Solan, Horn, Ruppin, Edelman, *Unsupervised learning of natural languages*,
  PNAS 102, 2005 (dall'abstract; i dettagli del procedimento non sono stati
  verificati). [pmc.ncbi.nlm.nih.gov/articles/PMC1187953](https://pmc.ncbi.nlm.nih.gov/articles/PMC1187953)
- Goldsmith, *Unsupervised Learning of the Morphology of a Natural Language*,
  Computational Linguistics 27, 2001.
  [PDF](https://eclass-b.uoa.gr/modules/document/file.php/PHIL1047/Goldsmith%20-%20Unsupervised%20Learning%20of%20the%20Morphology%20of%20a%20Natural%20Language.pdf)

A memoria, non riverificate: Harris, *Methods in Structural Linguistics*, 1951,
e le procedure di scoperta a livelli; de Marcken 1996 (cercato, non trovato);
la segmentazione in sottoparole per fusione delle coppie frequenti; Rissanen
sulla lunghezza minima di descrizione; l'eredità per presunzione con eccezioni;
la crescita esponenziale del reticolo dei concetti e i reticoli limitati ai
concetti frequenti.

Dal progetto: `docs/plans/quadro-preliminare-kb-viva.md`;
`docs/plans/radici-insegnabilita.md`; `docs/plans/train-the-learning-process.md`;
`MANTRA.md` (#3 e #23).
