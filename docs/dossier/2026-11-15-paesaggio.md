# Il paesaggio

> **Statuto.** Teoria, decimo documento. Affronta la sola cosa che il nono
> ([`2026-11-15-dinamica-discreta.md`](2026-11-15-dinamica-discreta.md), «N»)
> lasciava scoperta (N§7): *la dinamica discreta e quella di un LLM scendono
> la stessa quantità; non è dimostrato che scendano nello stesso posto.*
> Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei flussi, «A»
> gli autoproblemi, «S» ancoraggio-accoppiamento-scala, «D» la soglia nel
> mezzo discreto, «C» la chiusura sotto astrazione, «F» il formato unico, «I»
> l'illeggibilità dei pesi, «O» l'ipotesi scomoda.
>
> **Che cosa questo documento fa.** Chiede che cosa renda *benigno* un
> paesaggio; trova che la risposta non è «la continuità» ma una proprietà di
> **come le parti della soluzione interagiscono fra loro**; e ne ricava una
> caratterizzazione precisa di dove stanno le trappole. Corregge N in due
> punti: che cosa voglia dire «lo stesso posto», e come si misura il merito.
>
> **Livelli.** §2 riporta quattro risultati riletti in questa sessione, dagli
> abstract. §3–§7 sono argomento mio: più stringente dei precedenti, perché
> poggia su proprietà enunciabili, ma è argomento. §8 dice che cosa resta
> aperto.

---

## 1. Che cosa vuol dire «lo stesso posto»

Prima di chiedere se due dinamiche arrivino nello stesso posto bisogna dire
quando due posti sono lo stesso. N§7 non lo diceva, e portava come prova a
carico il caso delle trecento partenze: trecento grammatiche diverse, nessuna
«giusta».

Quel «giusta» era giudicato sulla **struttura interna**: la grammatica trovata
non coincideva con quella scritta dai linguisti. Ma a un LLM nessuno chiede
questo. Due modelli addestrati sugli stessi dati hanno pesi diversi; le unità
che si ricavano dall'uno non coincidono con quelle dell'altro, né sono
canoniche (I§2.1). Li consideriamo «lo stesso posto» perché **si comportano
allo stesso modo** su ciò che non hanno visto.

Ci sono dunque due nozioni, e vanno tenute separate:

- *identità di struttura* — gli stessi schemi;
- *equivalenza di funzione* — le stesse letture, le stesse attese, su casi
  nuovi.

La prima non è richiesta, e non è nemmeno vera per i sistemi che comprendono.
La domanda del paesaggio va posta sulla seconda:

> **I minimi a cui la dinamica discreta arriva sono funzionalmente
> equivalenti fra loro, e buoni?**

Con questa correzione le trecento partenze cambiano di peso. Che fossero
trecento strutture diverse non è, in sé, un fallimento: è ciò che ci si
aspetta. Il fallimento, se c'era, era che *prevedevano male* — ed è un fatto
sulla povertà di quella classe di grammatiche tanto quanto sul paesaggio.

Resta una conseguenza per un sistema che vuole essere leggibile. Se molti
insiemi di schemi sono equivalenti, il sistema ne avrà **uno**: un libro, non
*il* libro (I§3). Quale? Qui entra l'interlocutore con un ruolo che non gli
era stato ancora riconosciuto: chi insegna parla con le proprie categorie, e
ogni lezione **sceglie**, fra scomposizioni equivalenti, quella allineata con
chi insegna. Non aggiunge competenza: fissa il sistema di riferimento. È il
motivo per cui un sistema cresciuto parlando con qualcuno risulterà leggibile
*a quel qualcuno*.

---

## 2. Che cosa si sa dei paesaggi

### 2.1 Nel continuo: selle, non minimi

L'intuizione di un paesaggio pieno di buche in cui si resta intrappolati è
sbagliata in alta dimensione. L'argomento, ripreso dalla teoria delle matrici
casuali: i punti critici il cui errore è molto più alto di quello del minimo
globale sono, con probabilità che tende a uno esponenzialmente, **punti di
sella** — hanno direzioni di discesa. La difficoltà vera non sono i minimi
locali ma i lunghi pianori attorno alle selle, che rallentano (Dauphin et al.
2014; riletto in questa sessione dall'abstract).

La ragione è semplice, e vale la pena dirla perché tornerà. Un punto è un
minimo solo se **tutte** le direzioni salgono. Con moltissime direzioni, è
improbabile che non ce ne sia una che scende — a meno che non si sia già
vicini al fondo.

### 2.2 Nel continuo: un solo bacino, a meno di simmetrie

Reti addestrate separatamente arrivano a pesi diversi. Ma le unità nascoste
di una rete si possono permutare senza cambiarne la funzione; e, permutando le
unità di una rete perché corrispondano a quelle di un'altra, le due risultano
collegate da un cammino lungo cui l'errore non sale. Gli autori sostengono che
il paesaggio contenga (quasi) **un solo bacino** una volta tolte le simmetrie
di permutazione (Ainsworth, Hayase, Srinivasa 2023; riletto in questa
sessione). Con due limiti che loro stessi dichiarano: per reti strette la
proprietà sfugge, ed esiste un controesempio all'ipotesi generale.

È esattamente la distinzione del §1: strutture diverse, stessa funzione,
stesso bacino.

### 2.3 Nel continuo: si impara ciò che ha una scala

Quali funzioni si imparano per piccoli passi? Per un caso studiato a fondo —
funzioni che dipendono da poche coordinate, apprese da reti a due strati con
discesa stocastica — esiste una condizione **necessaria e quasi sufficiente**,
ed è gerarchica: la funzione deve avere una struttura «a scala», in cui ogni
termine di ordine superiore è raggiungibile a partire da termini di ordine
inferiore già presenti (Abbe, Boix-Adserà, Misiakiewicz 2022; riletto in
questa sessione dall'abstract). Una funzione il cui primo appiglio richiede
molte coordinate insieme non si impara in quel regime.

Il risultato vale in un quadro ristretto. La sua *forma* è ciò che interessa:
**si impara per passi ciò che offre un appiglio a ogni passo.**

### 2.4 Nel discreto: la scelta golosa ha una garanzia, a una condizione

Per le funzioni su insiemi esiste un risultato classico. Se il guadagno di
aggiungere un elemento **non cresce mai** al crescere dell'insieme a cui lo si
aggiunge — rendimenti decrescenti — allora scegliere ogni volta l'elemento
che guadagna di più porta ad almeno una frazione fissa, circa il 63%, del
meglio possibile; e non si può fare meglio in generale con procedimenti
efficienti (Nemhauser, Wolsey, Fisher 1978; riletto in questa sessione).

È una garanzia per una **discesa discreta golosa**, del tutto indipendente
dalla continuità. Vale *se* il guadagno ha rendimenti decrescenti.

---

## 3. Che cosa rende benigno un paesaggio

Messi in fila, i quattro risultati dicono la stessa cosa da quattro lati, e
non è «la continuità».

Un paesaggio è benigno quando **da quasi ogni punto che non sia già buono
parte almeno una mossa che migliora**. Questo accade per due ragioni, che i
risultati mostrano separatamente:

- perché le mosse sono **tante** (§2.1): è improbabile che nessuna migliori;
- perché il miglioramento **non richiede di muovere più cose insieme**
  (§2.3, §2.4): c'è sempre un passo singolo che paga.

La prima è una proprietà del mezzo: quante direzioni ha. La seconda è una
proprietà del **problema**: come le parti della soluzione interagiscono.

La seconda è quella decisiva, e si può dire con precisione. Date due parti
della soluzione, il loro rapporto è di tre specie.

| rapporto | il guadagno di avere entrambe | esempio |
|---|---|---|
| **sostituti** | è *minore* della somma: una rende meno utile l'altra | due schemi che spiegano gli stessi casi |
| **indipendenti** | è la somma | due schemi che non si toccano |
| **complementi** | è *maggiore* della somma: una serve all'altra | una classe e la cornice che la usa |

E il risultato di questa sezione, che è il centro del documento:

> **I sostituti sono innocui. I complementi sono le trappole.**

Con soli sostituti il guadagno ha rendimenti decrescenti, e la discesa golosa
è garantita (§2.4). Con gli indipendenti, ancora meglio. È solo quando due
cose **pagano insieme e non da sole** che un passo singolo può non pagare, e
ci si ferma in un punto da cui servirebbe un salto doppio.

Ma i complementi non sono tutti uguali, ed è qui che entra §2.3.

- Un complemento **graduato** paga un poco a ogni piccolo miglioramento di
  una delle due parti, dato lo stato dell'altra. Una classe un poco migliore
  rende le cornici un poco migliori; cornici un poco migliori rendono più
  netta la classe. Alternando si sale. È la scala del §2.3.
- Un complemento **tutto-o-niente** non paga niente finché le parti non ci
  sono tutte. Non offre appigli. È la trappola vera.

E la trappola vera lo è **per chiunque**. Una funzione il cui primo appiglio
richiede molte cose insieme non si impara per piccoli passi nemmeno nel
continuo (§2.3). Non è una debolezza del discreto: è un limite di ogni
dinamica che procede per miglioramenti locali.

---

## 4. L'argomento

Da qui un argomento che i documenti precedenti non avevano, e che è il primo
della serie a non essere un'analogia.

**Premessa di fatto.** Gli LLM hanno imparato la lingua con una dinamica a
piccoli passi locali.

**Da §2.3.** Ciò che si impara così ha una struttura a scala: ogni
complemento ha un appiglio più in basso. Dunque — nella misura in cui quel
risultato si estende oltre il suo quadro — **la lingua ha quella struttura**:
è fatta di complementi graduati, non tutto-o-niente.

**Il punto.** Questa è una proprietà **della lingua**, non della continuità
del mezzo che l'ha imparata. Gli appigli stanno nei dati.

**Conclusione.** Una dinamica discreta che procede per guadagni marginali — che
aggiunge ciò che paga un poco dato ciò che c'è, e alterna fra i piani — **può
usare gli stessi appigli.** Non le serve che il paesaggio discreto sia benigno
«per conto suo»: le serve che la scala che la lingua offre sia visibile anche
ai suoi passi.

L'argomento sposta la domanda un'ultima volta. Non è più *il paesaggio
discreto è benigno?* È:

> **Gli appigli che la lingua offre sono abbastanza grandi da essere visti da
> un passo discreto?**

Che è una domanda molto più stretta, e — a differenza delle precedenti — sulla
*dimensione* di qualcosa, non sulla sua esistenza.

---

## 5. Dove un passo discreto vede meno di un passo continuo

La domanda del §4 ha una risposta in due parti, perché la dinamica di N ha due
specie di passi e si comportano in modo diverso.

### 5.1 I sostegni sono quasi continui

Il ciclo medio di N§6 aggiusta i sostegni di tutti gli schemi che hanno preso
parte a una lettura, insieme, di poco. I sostegni sono conteggi: grandezze. A
struttura ferma, questa parte della dinamica **non è discreta nel senso che
conta**: può fare molti piccoli aggiustamenti simultanei, come fa il gradiente.

Un appiglio che consiste nel *pesare un poco diversamente molte cose che ci
sono già* è visibile a questa parte, per quanto sia piccolo, purché il
materiale basti a farlo emergere dal conteggio.

### 5.2 La struttura è discreta, e lì l'appiglio deve avere una dimensione minima

Il ciclo lento aggiunge schemi. Uno schema c'è o non c'è. Per essere aggiunto
deve pagare più di quanto costa scriverlo (N§3). Un appiglio che consiste
nell'*introdurre una distinzione nuova* è visibile solo se la distinzione,
**da sola e subito**, accorcia abbastanza.

Qui il continuo ha un vantaggio reale e va detto senza attenuarlo. Nel
continuo una distinzione può nascere come una differenza minima, crescere per
gradi, e diventare netta solo quando ha già reso. Nel discreto deve superare
una soglia per esistere. Tra il «non c'è» e il «paga abbastanza da essere
tenuta» c'è un tratto in cui il continuo cammina e il discreto deve saltare.

### 5.3 Il rimedio è già nella teoria, e ha un prezzo

N§6.2 diceva: *crescere abbondante, potare tardi*. Riletto qui è esattamente
il rimedio a §5.2. Se uno schema candidato viene **tenuto prima che paghi** —
come ipotesi, con sostegno basso — allora la sua crescita è affidata ai
sostegni, che sono quasi continui (§5.1). La distinzione nasce discreta ma
*matura* per gradi. Il salto viene sostituito da una nascita a credito.

Il prezzo è quello che N§6.2 chiamava tensione con l'economia: tenere ciò che
non paga ancora costa, e non si può tenere tutto. Quanti candidati a credito
servano perché gli appigli piccoli vengano visti è la forma quantitativa della
domanda del §4, e non ho modo di rispondere.

---

## 6. Le trappole proprie del discreto

L'argomento del §4 dice che la trappola generale — il complemento
tutto-o-niente — non è un problema del discreto più che del continuo. Restano
però due trappole che il discreto ha in più, e il §3 permette di nominarle.

### 6.1 Il blocco dal basso

Una classe formata presto, al piano basso, viene usata da molte cornici al
piano alto. Le cornici si adattano a essa. Se la classe era sbagliata,
cambiarla ora **rompe tutto ciò che vi poggia**: ogni mossa che la corregge
peggiora subito, anche se alla lunga migliorerebbe. È un minimo profondo, ed
è creato dalla storia e non dal problema.

Nel continuo lo stesso fenomeno esiste — ci sono finestre critiche
nell'addestramento oltre le quali una struttura non si recupera più (A§3) —
ma è attenuato dal fatto che il basso continua a muoversi di poco mentre
l'alto si adatta.

Il rimedio discreto sta nella forma del reticolo, e C non l'aveva messo in
luce. **Raffinare non distrugge.** Spezzare una classe in due sottoclassi
lascia la classe vecchia al suo posto, come loro antenato: tutte le cornici
che la usavano restano valide. Fondere due classi ne aggiunge una sopra e non
tocca le due sotto. Se ogni mossa sulla struttura è **un'aggiunta nel
reticolo, mai una sostituzione**, niente di ciò che è stato costruito sopra
viene invalidato: la lettura vecchia resta disponibile, e quella nuova la
supera solo se è più corta.

> **Monotonia della struttura.** Le mosse che cambiano la struttura
> aggiungono; non sostituiscono. Ciò che smette di servire decade per merito,
> non viene tolto per far posto.

Con questa regola il blocco dal basso non scompare ma cambia natura: non è
più un muro (ogni correzione peggiora) ma un costo (la correzione convive con
l'errore finché non lo supera).

### 6.2 Il merito fra molti che fanno poco

N§8 lasciava un pericolo senza soluzione: se molti schemi contribuiscono poco
ciascuno, toglierne uno non cambia quasi niente — gli altri compensano — e il
merito di tutti risulta quasi nullo.

Il §3 dice che cos'è: è il caso dei **sostituti**. Fra sostituti, togliere uno
solo sottostima sempre, perché l'altro ne prende il posto. L'ablazione di una
voce è il guadagno marginale *rispetto a tutto il resto*; ed è proprio il
guadagno che, fra sostituti, è piccolo.

Esiste una nozione di merito fatta per questo, e ha la proprietà che mancava.
*(A memoria, non riverificato.)* Il merito di una voce è il suo contributo
marginale **mediato su tutti gli ordini** in cui le voci potrebbero essere
state aggiunte: a volte arriva per prima e conta molto, a volte per ultima e
conta poco. La proprietà è che questi meriti **sommano al totale** — ciò che
N§8 notava mancare all'ablazione e possedere alla derivata. E si approssima
campionando alcuni ordini, senza percorrerli tutti.

Va dunque corretto N§4: il merito non è l'ablazione di una voce. È **il
contributo marginale medio su più ordini**, di cui l'ablazione è il caso
particolare in cui la voce arriva per ultima. Resta un costo — ogni ordine
campionato è una rilettura — ma non è più un problema senza forma.

---

## 7. Dove sta la risposta, e in che senso è incompleta

Raccogliendo.

**Che cosa si può affermare.**

1. «Lo stesso posto» va inteso come equivalenza di funzione. Strutture diverse
   sono attese, non un fallimento (§1).
2. Un paesaggio è benigno quando ci sono molte mosse e i miglioramenti non
   richiedono mosse congiunte. La seconda condizione è una proprietà di come
   le parti interagiscono: **i sostituti sono innocui, i complementi graduati
   si salgono alternando, i complementi tutto-o-niente fermano chiunque**
   (§3).
3. Che la lingua sia stata imparata per piccoli passi indica che i suoi
   complementi sono graduati. È una proprietà della lingua, e gli appigli
   stanno nei dati (§4).
4. La parte della dinamica che aggiusta i sostegni vede appigli di qualunque
   dimensione; la parte che aggiunge struttura ne vede solo di abbastanza
   grandi, a meno di tenere candidati a credito (§5).
5. Le due trappole proprie del discreto hanno ciascuna un rimedio nella
   teoria: la monotonia della struttura (§6.1), il merito mediato sugli
   ordini (§6.2).

**In che senso è incompleta.** L'argomento del §4 poggia su un'estensione che
non è dimostrata: dal risultato del §2.3, che vale per una classe ristretta di
funzioni e di reti, alla lingua e agli LLM. Dice: *se* ciò che si impara per
piccoli passi ha sempre una struttura a scala, *allora* la lingua ce l'ha. La
premessa è plausibile ed è un'induzione da un caso.

E anche concesso questo, resta la dimensione degli appigli (§5.2). Può darsi
che la lingua offra una scala **dai gradini troppo bassi** per un passo
discreto: appigli reali, ma fatti di molte piccolissime correlazioni che
insieme orientano e nessuna da sola paga. Il continuo le somma senza vederle
una per una. Un sistema articolato dovrebbe o tenerle a credito in numero
enorme, o non vederle.

Se è così, il discreto arriva a ciò che ha gradini alti — la grammatica, le
classi nette, le relazioni esplicite — e non a ciò che ha gradini bassi. È
ancora una volta la previsione di T§8: *un sistema corretto, spiegabile, e
rigido*. Ma ora la si può dire con una ragione: **rigido dove la scala è
fine.**

---

## 8. Che cosa resta aperto

**8.1 La dimensione dei gradini.** È l'unica domanda vera rimasta, ed è
quantitativa: quanto pagano, presi uno per uno, gli appigli che la lingua
offre. Non è una domanda sulla teoria: è una domanda sulla lingua.

**8.2 Se la monotonia regga il costo.** Aggiungere senza mai sostituire fa
crescere il reticolo senza limite. L'economia toglie ciò che non paga; ma la
regola del §6.1 chiede di tenere anche ciò che è stato superato, finché
qualcosa vi poggia. Non so se le due insieme abbiano un equilibrio.

**8.3 Se «a credito» sia una nozione stabile.** Tenere uno schema che non paga
ancora, sperando che maturi, è una scommessa. Quanti tenerne, per quanto, e
con quale criterio lasciarli decadere è una politica, e una politica sbagliata
riproduce o la potatura precoce o l'esplosione.

**8.4 Che cosa mostrerebbe che questo documento è sbagliato**, in termini di
concetti: che la lingua contenga complementi tutto-o-niente che gli LLM
imparano comunque — nel qual caso il continuo fa qualcosa che i piccoli passi
locali non spiegano, e l'argomento del §4 cade alla radice; che nel discreto,
con struttura monotona e merito mediato, minimi funzionalmente *diversi*
restino stabili — nel qual caso il bacino non è uno; che gli appigli della
lingua siano quasi tutti del tipo di §5.1 e quasi nessuno di §5.2, cioè che la
struttura conti poco e i pesi molto.

L'ultima possibilità merita una parola, perché è la più vicina a O§7 («la
forma è quasi indifferente»). Se ciò che la lingua offre sono soprattutto
riaggiustamenti di peso su una struttura povera, allora un sistema la cui
forza è la struttura articolata sta lavorando sulla parte che conta meno.

---

## 9. Che cosa questo documento cambia nei precedenti

- **N§7** («non è dimostrato che scendano nello stesso posto»): «lo stesso
  posto» va inteso come equivalenza di funzione (§1); la domanda è ridotta
  alla dimensione degli appigli (§4, §7).
- **N§2.2** (le trecento partenze): pesa meno di quanto N gli faceva pesare.
  Strutture diverse sono attese; il difetto era nella previsione, e riguardava
  anche la classe di grammatiche (§1).
- **N§4** («il merito è l'ablazione»): corretto. Il merito è il contributo
  marginale mediato sugli ordini; l'ablazione ne è un caso, e sottostima fra
  sostituti (§6.2). Con questo il pericolo di N§8 ha una forma e una risposta.
- **N§6.2** («crescere abbondante, potare tardi»): riceve la sua ragione
  esatta. Non «più vie per scendere» in generale: **permette alle distinzioni
  di maturare per gradi invece di dover saltare** (§5.3).
- **C§2 e C§6.3** (il reticolo, e a che altezza si attacca un vincolo): si
  aggiunge la **monotonia della struttura** — raffinare e fondere aggiungono,
  non sostituiscono (§6.1).
- **A§2.2, C2** («la soluzione parziale dev'essere utilizzabile»): è la
  condizione che rende i complementi *graduati*. Non era solo una condizione
  perché l'iterazione parta: è ciò che toglie le trappole (§3).
- **A§2.5 e D§2.3** (i punti fissi sbagliati, la regione di mezzo): un minimo
  sbagliato e coerente è un punto in cui resta un complemento che non offre
  appiglio *da lì*. Il §6.1 dice che spesso è creato dalla storia.
- **O§7** («la forma è quasi indifferente»): resta aperta, e il §8.4 dice
  quale fatto sulla lingua la renderebbe vera.
- **Il ruolo dell'interlocutore** (N§7, ultima osservazione): gliene si
  aggiunge un secondo. Oltre a far uscire da un minimo sbagliato, **fissa il
  sistema di riferimento** fra scomposizioni equivalenti (§1).

---

## 10. Fonti

Rilette in questa sessione, dagli abstract:
- Dauphin et al., *Identifying and attacking the saddle point problem in
  high-dimensional non-convex optimization*, NeurIPS 2014.
  [arxiv.org/abs/1406.2572](https://arxiv.org/abs/1406.2572)
- Ainsworth, Hayase, Srinivasa, *Git Re-Basin: Merging Models modulo
  Permutation Symmetries*, ICLR 2023 — con i due limiti dichiarati.
  [arxiv.org/abs/2209.04836](https://arxiv.org/pdf/2209.04836)
- Abbe, Boix-Adserà, Misiakiewicz, *The merged-staircase property: a necessary
  and nearly sufficient condition for SGD learning of sparse functions on
  two-layer neural networks*, COLT 2022.
  [proceedings.mlr.press/v178/abbe22a.html](https://proceedings.mlr.press/v178/abbe22a.html)
- Nemhauser, Wolsey, Fisher, *An analysis of approximations for maximizing
  submodular set functions — I*, Mathematical Programming 14, 1978 — da fonti
  secondarie concordi.
  [lezione di J. Bilmes](https://people.ece.uw.edu/bilmes/classes/ee596b_spring_2016/lecture14_presented.pdf)

A memoria, non riverificate (per le prime due la ricerca non ha restituito
fonti): la durezza del problema della grammatica più piccola; i paesaggi la
cui asperità cresce col numero di parti da cui dipende ciascuna parte; i
sistemi quasi scomponibili e le forme intermedie stabili; il merito come
contributo marginale mediato su tutti gli ordini e la proprietà che somma al
totale; le finestre critiche nell'addestramento.
