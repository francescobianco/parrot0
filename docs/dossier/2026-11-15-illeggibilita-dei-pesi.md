# L'illeggibilità dei pesi

> **Statuto.** Teoria, settimo documento. Affronta quella che il sesto
> ([`2026-11-15-formato-unico.md`](2026-11-15-formato-unico.md), «F»)
> chiamava la possibilità più seria (F§8): *può darsi che l'illeggibilità dei
> pesi non sia un difetto degli LLM ma una condizione della loro competenza;
> in quel caso il formato unico pieno — «niente di ciò che il sistema sa è,
> per il sistema, illeggibile» — è impossibile.* Nessun codice, nessuna
> misura, nessun piano. «T» è la teoria dei flussi, «A» gli autoproblemi, «S»
> ancoraggio-accoppiamento-scala, «D» la soglia nel mezzo discreto, «C» la
> chiusura sotto astrazione.
>
> **Che cosa questo documento fa.** Scompone «illeggibile», che in F§8 copriva
> quattro cose diverse; per ciascuna chiede se sia *una condizione* della
> competenza o *un sottoprodotto* del modo in cui i sistemi noti imparano; e
> arriva a una riformulazione del formato unico che è più debole di quella di
> F§6 e, credo, più vera. Non decide la questione di fondo: la restringe a un
> punto.
>
> **Livelli.** §2 riporta due risultati riletti in questa sessione. §3–§7 sono
> argomento mio. §8 dichiara che cosa resta aperto, e contiene l'ipotesi più
> scomoda dell'intera serie.

---

## 1. Quattro cose sotto una parola

F§8 scriveva: *«può darsi che comprendere richieda una conoscenza così fitta
che, se fosse presente nel campo come occorrenza, lo sommergerebbe»*. È un
argomento contro una sola delle cose che «leggibile» può voler dire, e la più
debole. Le cose sono quattro.

| | una conoscenza è… | quando |
|---|---|---|
| **L1** | *presente* | sta nel campo adesso |
| **L2** | *presentabile* | può essere portata nel campo come occorrenza, quando serve: nominata, guardata |
| **L3** | *articolata* | è fatta di parti separabili, ciascuna con un'identità stabile, ciascuna ritirabile da sola |
| **L4** | *tracciabile nell'uso* | quando viene usata, resta scritto *quale* parte è stata usata |

Nessuno ha mai chiesto L1 per tutta la conoscenza: sarebbe assurdo, e
l'argomento della densità di F§8 confuta solo questo. Una biblioteca è
leggibile senza che tutti i libri siano aperti.

La condizione di F§6 — *niente di ciò che il sistema sa è illeggibile* —
chiede **L2, L3 e L4**. Un LLM non ne ha nessuna in modo nativo. La domanda
seria è se la loro assenza sia un caso o una necessità.

---

## 2. Due risultati

### 2.1 La scomposizione dei modelli non ha unità canoniche

In D§3 si era usato, a favore della forma discreta della soluzione, il fatto
che i circuiti si tracciano sostituendo il mezzo continuo con caratteristiche
sparse. Va completato con ciò che si è visto guardando quel procedimento più
da vicino.

Addestrando dizionari di caratteristiche di dimensioni diverse sullo stesso
modello, **non si ottengono le stesse caratteristiche a grana più fine**: un
dizionario più grande spezza una caratteristica in sottocaratteristiche, e in
parte le *ricompone* in altro modo. Lo studio che lo esamina conclude che
addestrare dizionari più grandi difficilmente porta a un insieme canonico di
unità, e che la scelta della dimensione è da considerarsi soggettiva; consiglia
di provarne diverse e tenere quella adatta allo scopo (Leask et al. 2025,
*Sparse Autoencoders Do Not Find Canonical Units of Analysis*; riletto in
questa sessione). Un lavoro precedente aveva congetturato che con dizionari
abbastanza grandi si sarebbero ritrovate le «caratteristiche vere»; questo
risultato va contro.

Va anche ricordato, da T§2, che il mezzo di un trasformatore non ha una base
privilegiata: contano gli angoli fra le direzioni, non le coordinate.

### 2.2 Nemmeno le persone leggono i propri processi

Il lavoro più citato sull'introspezione sostiene che le persone spesso **non
hanno accesso diretto ai propri processi mentali di ordine superiore** e
producono, al loro posto, spiegazioni plausibili: anche quando non sono
consapevoli della causa che l'esperimento ha manipolato, ne forniscono
un'altra senza esitare (Nisbett e Wilson 1977; riletto in questa sessione da
fonti secondarie). Due cautele dalle stesse fonti: gli autori limitavano lo
scetticismo al *perché* — le cause — e non al *che cosa*, il contenuto; e uno
dei due in seguito ha giudicato eccessive le tesi originali.

*A memoria, non riverificato* (la ricerca non ha restituito fonti): la
distinzione fra sapere-che e sapere-come; la conoscenza tacita («sappiamo più
di quanto sappiamo dire»); il passaggio, nell'acquisizione di un'abilità, da
una conoscenza dichiarabile e lenta a una rapida e non più riferibile.

### 2.3 Che cosa dicono insieme

I due sistemi che sappiamo comprendere — le persone e gli LLM — hanno **la
stessa architettura a due formati**: una competenza che opera senza potersi
guardare, e una capacità di parlarne che è un processo distinto e non sempre
fedele. In entrambi la spiegazione non è la traccia (T§2, fatto 6).

È un fatto da prendere sul serio in entrambe le direzioni. Due casi su due
suggeriscono una necessità. Due casi che hanno imparato nello stesso modo —
correggendo un mezzo condiviso, per pratica — suggeriscono un sottoprodotto.

---

## 3. Che cos'è, esattamente, l'illeggibilità

Il §2.1 permette di dire una cosa più precisa di «i pesi non si leggono».

Non è che il libro sia chiuso. È che **non c'è un libro**. Ciò che un modello
sa non è scritto da qualche parte in voci che non riusciamo a decifrare: è una
disposizione — un modo di comportarsi su tutti i casi — che **ammette molte
scomposizioni in voci, nessuna privilegiata**. Chiedere «quali cose sa?» è
come chiedere quali sono i mattoni di una forma che può essere tagliata in
molti modi: la risposta dipende dal taglio.

L'illeggibilità è dunque **indeterminatezza della scomposizione**, non
segretezza. E questo sposta la domanda. Non è «si può aprire il libro?», ma:

> **Scegliere *una* scomposizione — scrivere il libro — toglie qualcosa alla
> competenza?**

Un sistema discreto la sceglie per costruzione: i suoi schemi (F§4.2) sono le
voci, e li ha scritti lui. Per un sistema così la conoscenza è articolata dal
primo giorno; L3 non va conquistata, va *pagata*, se ha un prezzo.

---

## 4. Che cosa dà la non-articolazione, e se si può avere altrimenti

Un sistema che non articola ciò che sa ottiene quattro cose senza fare niente.
Per ciascuna: è stata già trattata? ha un corrispondente articolato?

**4.1 La somiglianza.** Poiché le voci non sono separate, correggerne una
sposta le vicine. È ciò che D§4 chiamava legame per somiglianza, e C§2 ha
proposto il corrispondente: il reticolo, in cui due cose sono simili secondo
dove si incontrano. *Corrispondente noto.*

**4.2 La pertinenza gratuita.** In un modello ogni cosa che sa «si applica»
insieme, in un solo passaggio: non c'è da *cercare* quali conoscenze
riguardino il caso. Un sistema articolato ha milioni di schemi e deve trovare
quali combaciano. *Corrispondente noto in linea di principio* — un indice per
contenuto, un incontro incrementale — ed è l'economia dell'arricchimento che
T§10.2 lasciava aperta. Non è un problema di principio; è un costo, e cresce
con la scala.

**4.3 La sensibilità al contesto senza bordi.** In un mezzo non articolato
ogni voce è modulata da tutto ciò che le sta intorno, con continuità. Uno
schema ha condizioni dichiarate, e nessuna lista di condizioni è mai completa:
c'è sempre il caso che nessuno aveva previsto. È la fragilità storica dei
sistemi a regole. *Corrispondente parziale*: la presunzione che scende lungo
il reticolo e si ferma al contrasto più specifico (C§6.3), con il sostegno
ritirabile (D§6.2). Trasforma la lista chiusa di eccezioni in una lista che
cresce — ma resta una lista.

**4.4 Più scomposizioni insieme.** Un sistema che non sceglie il taglio può
servire più tagli incompatibili nello stesso momento. Uno che ha scritto il
libro ne ha uno. *Corrispondente parziale*: il reticolo contiene tutte le
classi che una tabella ammette (C§2.1), non una sola partizione; ma la tabella
— quali posti contano — è essa stessa una scelta.

Il bilancio: nessuna delle quattro è, da sola, un'impossibilità. Ciascuna ha
un meccanismo articolato che la riproduce, due per intero e due in parte. Ciò
che **non** è noto è se la somma regga: se un sistema che paga le quattro
separatamente arrivi dove arriva uno che le ha tutte insieme per natura.

---

## 5. L'argomento che sembra una necessità logica, e non lo è

C'è un argomento antico per cui *non tutto ciò che si sa può essere un
dato*, e va esaminato perché, se valesse per intero, chiuderebbe la questione.

Dice: una regola, per essere applicata, va interpretata; se ciò che la
interpreta è a sua volta una regola scritta, serve chi interpreti quella; e
così via. *(A memoria: è il regresso dell'inferenza resa premessa, e il
regresso del seguire una regola.)* A un certo punto qualcosa deve **agire**
invece di **essere letto**. La condizione F7 presa alla lettera — tutto è una
cosa nel formato — porterebbe a una torre di lettori senza fondo.

L'argomento è valido e dimostra meno di quanto sembra. Dimostra che deve
esistere un **nucleo operante che non è un dato**. Non dimostra che il nucleo
debba essere grande, né che debba essere *appreso*. Una macchina universale ha
un interprete fisso e piccolo, e tutto il resto — compresi i programmi — è
dato. Il regresso si ferma al primo gradino.

Nella teoria il nucleo c'è già, ed è minimo: le due operazioni sul formato
(specificare, generalizzare, F§5), il sostegno, il criterio di permanenza.
Nessuna di queste è appresa; nessuna ha bisogno di essere letta per cambiare,
perché non cambia. Tutto ciò che *si impara* — attributi, licenze, contrasti,
regolarità — è schema, quindi dato, interpretato dal nucleo.

La condizione F7 va dunque corretta in ciò che aveva di troppo:

> Non «niente è illeggibile». **Niente di ciò che è stato *appreso* è
> illeggibile.** Il nucleo che apprende e legge è fisso, piccolo, e non è un
> dato.

Resta un punto, e lo rimando al §8: in un LLM anche le *operazioni* sono
apprese — a che cosa guardare, da dove portare. Qui si è assunto che un
nucleo fisso che interpreta licenze scritte come dati possa fare lo stesso
lavoro. È un'assunzione.

---

## 6. Perché i sistemi noti hanno due formati

Se l'illeggibilità non è una necessità logica, perché i due sistemi che
comprendono l'hanno entrambi? Ci sono due risposte, e non si escludono.

**Perché è il modo più economico di imparare.** Correggere un mezzo condiviso
per pratica non richiede di rappresentare *che cosa* si sta imparando: basta
cambiare un poco ciò che ha contribuito all'errore. Rendere articolato ciò che
si impara chiede macchina in più — decidere le voci, tenerle distinte,
ricordare i sostegni. Un processo che non ha ragione di pagare quel costo non
lo paga. L'assenza di L2–L4 negli LLM e in gran parte della competenza umana
si spiega così, senza supporre che sarebbero state dannose.

**Perché è il modo più economico di usare.** Una conoscenza leggibile va
*interpretata* a ogni uso; una disposizione *agisce*. È la differenza fra
interpretare e compilare, e spiega il secondo fatto del §2.2: l'abilità
diventa rapida e smette di essere riferibile nello stesso passaggio.

La seconda ragione è quella che conta per noi, perché indica che cosa della
separazione è probabilmente inevitabile:

> Un sistema che usa la propria conoscenza in fretta ha bisogno di una forma
> **compilata** di essa. Che quella forma sia opaca è il prezzo della fretta,
> non della comprensione.

Ma «ha una forma compilata» e «ha *solo* una forma compilata» sono cose
diverse. In un LLM la forma opaca è **l'unica copia**: la conoscenza è nata
lì, per gradiente, e non è mai esistita in altra forma. In una persona è
quasi sempre così — con l'eccezione, importante, di ciò che è stato imparato
per istruzione esplicita e poi è diventato abilità.

---

## 7. La riformulazione: una sorgente, e ciò che ne deriva

Da qui la tesi di questo documento. Il formato unico pieno di F§6 era troppo
forte: chiedeva che campo e memoria avessero *lo stesso* formato e basta. Ciò
che regge, dopo i §§4–6, è un'architettura a **due forme con una legge fra
loro**:

- una forma **sorgente**: gli schemi. Articolata, presentabile, ritirabile,
  lenta, esatta. È ciò che il sistema *sa* nel senso in cui può dire che cosa
  sa;
- una forma **derivata**: ciò che dagli schemi si ottiene consolidando i
  percorsi che ricorrono (T§6, il terzo regime). Rapida, opaca, e — questo è
  il punto — **sempre rigenerabile dalla sorgente**.

E una sola legge:

> **Nessuna disposizione orfana.** Tutto ciò che opera in forma derivata ha
> una sorgente da cui è stato ottenuto e da cui può essere rifatto. Quando la
> sorgente cambia, ciò che ne deriva decade.

Con questa legge le quattro leggibilità del §1 si distribuiscono così:

| | sorgente | derivato |
|---|---|---|
| L1 presente | quando richiamata | mai |
| L2 presentabile | sì | no — ma lo è la sua sorgente |
| L3 articolata | sì | no |
| L4 tracciabile | sì | attraverso la sorgente |

È la differenza che resta, dopo tutto, fra il sistema che la teoria descrive e
un LLM. Non che uno abbia un formato e l'altro due: **entrambi ne hanno due**.
È che in un LLM il derivato è tutto ciò che c'è, e nella teoria il derivato è
la copia veloce di qualcosa che esiste anche in chiaro.

Tre conseguenze.

**La spiegazione può essere fedele senza essere completa.** In un sistema con
sorgente, il resoconto di un procedere è ricavato dalla traccia sulle voci
usate. Poiché molte voci contribuiscono poco ciascuna (P3), la traccia intera
è lunga, e un resoconto breve è una **selezione** di essa. Resta un secondo
flusso, come in T§5 — ma è un flusso che *riassume* la traccia, non uno che
la *sostituisce*. È la differenza fra omettere e inventare.

**Leggibile non vuol dire percorribile da una persona.** Se la competenza
richiede milioni di schemi con i loro sostegni, la sorgente è leggibile *dal
sistema*, voce per voce, e *localmente* da chi lo ispeziona; non è
percorribile per intero da nessuno. La condizione è l'articolazione, non la
brevità. Vale la pena dirlo perché l'equivoco è facile: un sistema a schemi
non è un sistema che si capisce guardandolo.

**Il mantra che il progetto si è già dato è questa legge.** «Una vista è un
acceleratore dichiarato, mai una parte del significato»: tolta la
dichiarazione, il motore torna a derivare. È *nessuna disposizione orfana*
enunciata per un caso. La teoria la generalizza: non per le viste soltanto,
ma per ogni forma veloce di ogni conoscenza.

---

## 8. Che cosa resta aperto, e l'ipotesi scomoda

**8.1 Se le operazioni apprese possano essere dati.** Il §5 assume che le
licenze di instradamento — *a che cosa guardare, da dove portare* — possano
essere schemi interpretati da un nucleo fisso. In un LLM sono la parte più
grande di ciò che si impara, e sono operazioni, non contenuti. Non c'è un
argomento che lo vieti; c'è solo che nessun sistema articolato l'ha fatto a
quella scala. Se non regge, la sorgente contiene i contenuti e non le
operazioni, e le disposizioni tornano orfane proprio dove conta.

**8.2 Se esista una conoscenza che nasce solo derivata.** La legge del §7
presuppone che tutto ciò che si impara passi per la sorgente. Un sistema che
impara per accoppiamento in un mezzo discreto produce schemi per costruzione,
quindi sì. Ma è possibile che una parte della competenza — la più fine, quella
che D§3 lasciava nel residuo che il modello sostitutivo non cattura — si formi
solo dove le voci non sono separate. In quel caso il sistema articolato ha un
tetto, e sopra il tetto serve qualcosa che impari senza articolare.

**8.3 L'ipotesi scomoda.** È questa, e riguarda l'intera serie.

Tutto ciò che è stato scritto dal quarto documento in poi cerca il
corrispondente articolato di una cosa che i modelli hanno senza articolarla:
la somiglianza (il reticolo), la gradualità (il sostegno), la strozzatura
(l'economia), la rivedibilità (il ritiro per dipendenze), la pertinenza
(l'indice). Ogni volta il corrispondente esiste. Ogni volta è **un meccanismo
in più**.

È possibile che la non-articolazione non sia quattro vantaggi distinti ma
**uno solo, visto da quattro lati** — che un mezzo in cui le voci non sono
separate abbia la somiglianza, la gradualità, la pertinenza e la sensibilità
al contesto come *la stessa proprietà*, e che ricostruirle una per una in un
mezzo articolato produca un sistema che le ha tutte e in cui **non cooperano**
come cooperano quando sono una cosa sola.

Non è un'obiezione che so confutare, e non è nemmeno un'obiezione che so
rendere precisa. È la forma che prende, al livello della teoria, il risultato
negativo da cui la serie è partita (T§1): là un sistema costruito abilità per
abilità non converge perché le abilità non condividono un mezzo; qui una
teoria costruita corrispondente per corrispondente potrebbe non convergere per
la stessa ragione. La difesa che la serie ha è una sola, ed è la riduzione di
C§11 e F§7: se i corrispondenti sono davvero *conseguenze* di tre cose — un
formato, due operazioni, un criterio — e non aggiunte, allora cooperano perché
sono una cosa sola. Se invece sono aggiunte tenute insieme da un elenco,
l'ipotesi scomoda è vera.

Quale delle due sia, non si decide scrivendo.

**8.4 Che cosa mostrerebbe che questo documento è sbagliato**, in termini di
concetti: che si trovi nei modelli un insieme canonico di unità, indipendente
dal taglio — nel qual caso i pesi *sono* un libro e basta aprirlo; che esista
una competenza linguistica che peggiora ogni volta che la si rende
articolata, non per costo ma per natura; che un sistema con sorgente e
derivato, in cui il derivato decade al cambiare della sorgente, non riesca
mai a stare al passo con ciò che impara.

---

## 9. Che cosa questo documento cambia nei precedenti

- **F§6** («campo e memoria hanno lo stesso formato … niente di ciò che il
  sistema sa è illeggibile») è **indebolito e precisato**: due forme, sorgente
  e derivato, con la legge *nessuna disposizione orfana*; e leggibile è ciò che
  è stato appreso, non il nucleo che apprende (§5, §7).
- **F§3, F7** (autoinclusione): vale per l'appreso; il nucleo è fuori (§5).
- **F§8**, l'argomento della densità: confutava solo L1, che nessuno chiede
  (§1).
- **D§3** («la soluzione ha, almeno in parte, forma discreta») va letto con il
  §2.1: la forma discreta che si trova nei modelli **dipende dal taglio**. È
  un argomento a favore della possibilità di articolare, non dell'esistenza di
  un'articolazione vera.
- **T§2, fatto 6** e **T§5** («la spiegazione non è la traccia»): nel sistema
  della teoria la spiegazione è una selezione della traccia; resta distinta,
  smette di poter inventare (§7).
- **T§6**, i tre regimi: il terzo («in memoria») è la forma derivata; i primi
  due operano sulla sorgente. La legge del §7 è ciò che li tiene insieme.
- **La riduzione di F§7** riceve una riga: *schemi, in un campo e in una
  memoria dello stesso formato; due operazioni; un sostegno su ogni
  occupazione; si tiene ciò che accorcia* — **e ciò che è veloce è derivato, e
  ha una sorgente.**

---

## 10. Fonti

Rilette in questa sessione:
- Leask et al., *Sparse Autoencoders Do Not Find Canonical Units of Analysis*,
  2025 — la scomposizione dipende dalla dimensione del dizionario; nessun
  insieme canonico di unità.
  [arxiv.org/abs/2502.04878](https://arxiv.org/html/2502.04878v1)
- Nisbett e Wilson, *Telling More Than We Can Know: Verbal Reports on Mental
  Processes*, Psychological Review 1977 — da fonti secondarie, con le due
  cautele (lo scetticismo è sul *perché*; la revisione successiva di Wilson).
  [Johansson et al. 2006](https://www.lucs.lu.se/fileadmin/user_upload/lucs/2011/01/Johansson-et-al.-2006-How-Something-Can-Be-Said-About-Telling-More-Than-We-Can-Know.pdf)
- Elhage et al. 2021 (T§11), per l'assenza di una base privilegiata.

A memoria, non riverificate (per le prime tre la ricerca non ha restituito
fonti): la conoscenza tacita; sapere-che e sapere-come; il passaggio da
conoscenza dichiarativa a procedurale nell'acquisizione di un'abilità; il
regresso dell'inferenza resa premessa e quello del seguire una regola; la
macchina universale e l'interprete fisso; l'incontro incrementale di molti
schemi con molti fatti.

Dal progetto: `MANTRA.md` #20 («una vista è un acceleratore dichiarato, mai
una parte del significato»); `docs/kb-growth-dynamics.md`.
