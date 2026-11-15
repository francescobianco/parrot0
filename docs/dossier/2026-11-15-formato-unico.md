# Il formato unico

> **Statuto.** Teoria, sesto documento. Approfondisce la condizione che il
> quinto ([`2026-11-15-chiusura-sotto-astrazione.md`](2026-11-15-chiusura-sotto-astrazione.md),
> «C») poneva sul mezzo (C§5): *tutto ciò che il sistema produce deve stare
> nel campo nella stessa forma di ciò che riceve; un prodotto che ha bisogno
> di un lettore suo non è rientrato, è uscito.* Nessun codice, nessuna misura,
> nessun piano. «T» è la teoria dei flussi, «A» gli autoproblemi, «S»
> ancoraggio-accoppiamento-scala, «D» la soglia nel mezzo discreto.
>
> **Che cosa questo documento fa.** C§5 enunciava la condizione e ne dava la
> ragione. Qui si chiede *che cosa sia* quel formato: quali proprietà deve
> avere, qual è la sua forma minima, quali operazioni lo lasciano chiuso — e
> corregge la formulazione di C§5 in un punto, perché guardato da vicino
> **nemmeno un trasformatore ha un formato solo**.
>
> **Livelli.** §2 riporta ciò che è noto (due appigli riletti in questa
> sessione, gli altri a memoria). §3–§7 sono argomento mio. §8 dice dove può
> fallire.

---

## 1. Che cosa «formato» non significa

La prima cosa da togliere di mezzo è la lettura debole. «Formato unico» non
vuol dire *uniformità di scrittura*. Un sistema in cui tutto è scritto come
termini di una stessa sintassi ha uniformità di scrittura, e può avere
ugualmente cento formati nel senso che conta: basta che ogni specie di cosa
abbia una posizione privilegiata — il nome della relazione, il numero degli
argomenti, l'ordine — che il resto del sistema deve conoscere in anticipo per
leggerla.

Il senso che conta è un altro:

> Due cose hanno lo stesso formato quando **lo stesso circuito può prendere
> l'una dove prendeva l'altra**, senza sapere quale delle due ha davanti.

Il formato è definito dal circuito, non dalla sintassi. E il circuito della
teoria è uno, l'accoppiamento (S§2.2). La domanda di questo documento è
dunque: *che cosa deve esporre una cosa perché l'accoppiamento possa
prenderla?*

---

## 2. Che cosa è noto

### 2.1 Nel continuo: legare e sovrapporre senza cambiare tipo

Il problema di rappresentare una struttura — *questo* in *quel* ruolo — in un
mezzo fatto di vettori è stato studiato a fondo, ed è istruttivo per ciò che
mostra sul formato.

La prima soluzione legava un riempitivo al suo ruolo col prodotto esterno dei
due vettori. Funziona, ma **il risultato è più grande degli operandi**, e la
dimensione cresce esponenzialmente col numero di cose legate (Smolensky 1990).
Il prodotto di un legame non ha il formato di ciò che è stato legato: non può
essere legato a sua volta alle stesse condizioni. Non c'è chiusura.

Le soluzioni successive — raccolte sotto il nome di *architetture vettoriali
simboliche* — fanno una cosa sola in più: dopo aver legato, **riportano il
risultato nello spazio degli operandi**, con la stessa dimensione (Plate;
Kanerva; riletto in questa sessione da fonti secondarie). Un ruolo legato a un
riempitivo è un vettore come gli altri. Può essere sovrapposto ad altri, e può
essere legato ancora.

Il punto generale, che vale oltre i vettori: un formato è unico quando è
**chiuso sotto due operazioni** — una che *lega* (questo, in quel posto) e una
che *sovrappone* (questo e anche quello, insieme) — cioè quando entrambe
restituiscono qualcosa dello stesso tipo di ciò che hanno ricevuto.

### 2.2 Nella linguistica: un solo tipo di oggetto dal morfema alla frase

C'è una teoria del linguaggio il cui principio fondante è esattamente il
formato unico. Per la **grammatica delle costruzioni** l'unità di base della
lingua è la *costruzione*: un abbinamento di forma e significato, a vari
livelli di astrazione e complessità. Sono costruzioni le strutture di frase,
gli idiomi, le parole, perfino i morfemi; il lessico non è nettamente
distinto dal resto della grammatica, ma i due estremi formano un continuo, e
l'inventario è organizzato in una rete tassonomica (Goldberg 1995; riletto in
questa sessione da fonti secondarie). Va registrata anche la critica: c'è chi
osserva che nella pratica delle analisi una separazione di fatto fra sintassi
e lessico ritorna.

Che cosa rende possibile trattare una parola e uno schema di frase come lo
stesso tipo di oggetto? Che uno schema è una costruzione **con dei posti
aperti**, e una parola è una costruzione **senza**. La differenza è di quanto
è specificato, non di che cosa è.

### 2.3 Nel simbolico: strutture parziali e le loro due operazioni

*A memoria, non riverificato in questa sessione* (la ricerca non ha restituito
fonti su questi due punti).

Le grammatiche a unificazione rappresentano tutto — parole, sintagmi, regole —
come **strutture di tratti**: insiemi di coppie *posto: valore*, in cui un
valore può essere a sua volta una struttura, e in cui la stessa sottostruttura
può comparire in due posti. I tipi di queste strutture sono ordinati in una
gerarchia che è un reticolo, e l'operazione che le combina è l'unificazione:
il risultato di due strutture compatibili è la struttura che contiene
l'informazione di entrambe.

L'operazione inversa è meno nota e qui è la più importante: la
**generalizzazione meno generale**. Date due strutture, restituisce la più
specifica che le copre entrambe — ciò che hanno in comune, con un posto aperto
dove differiscono. Anche questa esiste sempre, e insieme all'unificazione fa
delle strutture parziali un reticolo.

### 2.4 Che cosa dice l'insieme

Tre tradizioni indipendenti arrivano alla stessa forma: il formato che regge
tutto è una **struttura parzialmente specificata**, e ciò che lo rende unico è
essere chiuso sotto operazioni che restituiscono strutture dello stesso tipo.
Nessuna delle tre, da sola, ne ha fatto un sistema che impara: nel continuo
manca chi decide quali strutture formare; nel simbolico le strutture e i tipi
sono stati **scritti a mano**, e lì la vicenda è stata quella di un inventario
che cresce per decenni.

---

## 3. Le sette proprietà

Dalla domanda del §1 — che cosa deve esporre una cosa perché l'accoppiamento
la possa prendere — si derivano sette proprietà. Le prime tre vengono dal
circuito; le altre quattro dalle condizioni che i documenti precedenti hanno
posto.

**F1 — Indirizzabilità.** Ogni cosa, a ogni piano, deve poter essere
*indicata*: una parola, un sintagma, una classe, una cornice, un abbinamento,
una regolarità. Ciò che non si può indicare non può comparire come incognita.

**F2 — Nessuna posizione privilegiata.** Ogni cosa deve esporre, nello stesso
modo, *quali posti ha* e *che cosa li occupa*. Il nome di una relazione, il
numero dei suoi argomenti, il loro ordine sono posti come gli altri. Appena
una posizione è speciale, ciò che la occupa non è più raggiungibile dal
circuito: è un presupposto di chi legge.

**F3 — Chiusura.** Legare e sovrapporre devono restituire cose che hanno
ancora F1 e F2 (§2.1).

**F4 — Parzialità.** Una cosa con posti non occupati è una cosa legittima, non
una cosa rotta. È il luogo aperto di T§3.2, ed è ciò che A§2.2 chiedeva come
C2: senza, una soluzione parziale non esiste nel formato.

**F5 — Il sostegno sta nel legame.** Che *questo* occupi *quel* posto è più o
meno sostenuto, e il sostegno deve stare **dentro** il legame, non in un
registro accanto. In un vettore è la grandezza; qui dev'essere una proprietà
dell'occupazione stessa (T§3.4, D§6.2).

**F6 — Condivisione.** La stessa cosa deve poter occupare più posti senza
essere copiata. È ciò che fa di un pronome e del suo antecedente *una* cosa, e
di una struttura un grafo invece che un albero.

**F7 — Autoinclusione.** Ciò che si dice *di* una cosa — una regolarità, una
lezione, un sostegno, un'operazione del sistema — è anch'esso una cosa nello
stesso formato. Non esiste un formato per il discorso sulle cose distinto da
quello delle cose.

E una proprietà negativa, che vale quanto le altre:

**F0 — Il formato non fissa i posti.** Non stabilisce quanti posti ha una
cosa, né come si chiamano. Un inventario fisso di ruoli — agente, oggetto,
luogo — sarebbe una posizione privilegiata in un altro vestito: i ruoli sono
**classi di posti** (S§1.3, C§2), e devono poter essere prodotti.

---

## 4. La forma minima

### 4.1 Che cosa c'è prima dei ruoli

Se F0 vieta di dare i ruoli, che cosa sono i «posti» prima che un ruolo sia
stato prodotto? La risposta è nel seme di A§5.3: prima di ogni ruolo esistono
solo **due relazioni fra occorrenze**, ed entrambe sono date senza
comprensione.

- *Ordine*: questa occorrenza viene prima di quella, o le sta accanto.
- *Contenimento*: queste occorrenze stanno insieme in un tratto — una frase,
  un turno, una situazione.

Tutto il resto — soggetto, oggetto, agente, classe, cornice — è **prodotto**
a partire da queste due. Il formato, al fondo, è poverissimo: *occorrenze in
ordine, dentro tratti*. È un testo. Ed è coerente con ciò che un LLM riceve:
una sequenza, e niente altro.

### 4.2 Lo schema

Sopra quel fondo, l'oggetto che soddisfa F1–F7 è uno solo, e le tre tradizioni
del §2 lo hanno chiamato in tre modi. Lo chiamo **schema**:

> Uno **schema** è una configurazione di luoghi, ciascuno occupato da
> qualcosa di determinato, oppure aperto e ristretto a una classe, con il
> sostegno di ogni occupazione, e con la possibilità che lo stesso luogo
> compaia in più posti.

Tutto ciò che la teoria ha nominato finora è uno schema, e differisce dagli
altri solo per **quanto è specificato**.

| ciò che i documenti chiamavano | come schema |
|---|---|
| un'occorrenza (una parola detta) | uno schema senza luoghi aperti, in un punto del discorso |
| una frase letta | uno schema i cui luoghi sono tutti occupati |
| un luogo aperto, una domanda | uno schema con un luogo non occupato |
| una cornice | uno schema con più luoghi aperti, ristretti a classi |
| una classe di riempitivi | ciò che ha occupato lo stesso luogo aperto di uno schema |
| una classe di posti (un ruolo) | luoghi aperti di schemi diversi che accettano le stesse cose |
| un attributo | uno schema a due luoghi, uno dei quali è la cosa |
| una licenza di instradamento | uno schema con un luogo che compare due volte |
| un contrasto | uno schema il cui sostegno è negativo |
| una regolarità di secondo ordine | uno schema i cui luoghi sono occupati da schemi |
| una lezione | un'occorrenza di uno schema, detta da qualcuno |

Le tre forme di conoscenza ammesse da T§7.3 — attributi, licenze, contrasti —
erano tre perché non era ancora stato trovato che sono **una, con tre gradi di
specificazione**.

### 4.3 Come entra la chiusura orizzontale senza oggetti nuovi

C§3.2 diceva che una sequenza che occupa il posto di un luogo solo «diventa un
luogo». Detta così sembra chiedere un oggetto nuovo — il sintagma — accanto
alle parole, cioè un secondo formato.

Non lo chiede, e l'evidenza sui modelli suggerisce come. Nel richiamo di un
fatto ciò che si sa del soggetto si accumula **sull'ultimo dei suoi token**
(T§2, fatto 3): un nome di più parole non ha una rappresentazione sua, è
portato da una delle sue occorrenze. L'unità composta non è un nodo in più: è
**un luogo arricchito da ciò che gli si è attaccato**, che per questo *vale
come* l'unità.

È la differenza fra un'analisi a costituenti, che aggiunge nodi per i
sintagmi, e una a dipendenze, in cui una parola sta per tutto ciò che regge.
Il formato unico sta dalla seconda parte: **non si aggiungono specie di luogo,
si arricchiscono i luoghi che ci sono.**

---

## 5. Le due operazioni che lasciano chiuso il formato

Uno schema ammette due operazioni, e ciascuna restituisce uno schema. Sono le
due di §2.3, ora riconoscibili per ciò che fanno nella teoria.

**Specificare (unificare).** Due schemi compatibili si combinano nello schema
che contiene l'informazione di entrambi: un luogo aperto dell'uno viene
occupato da ciò che l'altro porta. È ciò che accade quando uno schema in
memoria incontra ciò che è nel campo — cioè **l'arricchimento e
l'instradamento** di T§3.3, visti sul formato. È il verso in cui la
conoscenza viene *usata*.

**Generalizzare (ciò che è comune).** Due schemi si riducono a ciò che hanno
in comune, con un luogo aperto dove differiscono. È ciò che accade quando la
stessa configurazione ricorre in due situazioni diverse — cioè **l'accumulo e
l'intersezione** dell'accoppiamento (S§2.2), visti sul formato. È il verso in
cui la conoscenza viene *prodotta*.

Con questo la teoria acquista una simmetria che non aveva:

| | nel campo (uso) | sul formato (costruzione) |
|---|---|---|
| una cosa sola | arricchire | specificare |
| due cose | instradare | generalizzare |

E «astrarre» smette di essere una parola vaga. L'intersezione attraverso le
situazioni che S§2.2 descriveva a parole — *ciò che resta costante quando il
resto cambia* — è un'operazione esatta: la generalizzazione meno generale di
due schemi. Il reticolo di C§2 non è allora una struttura da costruire a
parte: è **ciò che queste due operazioni generano da sole** sugli schemi che
si sono visti.

---

## 6. La correzione: un LLM ha due formati

C§5 diceva che in un trasformatore il formato unico «è soddisfatto
gratuitamente». È vero a metà, e l'altra metà cambia la conclusione.

Dentro un passaggio, sì: ciò che uno strato scrive è, per il successivo,
indistinguibile da un ingresso. **Il campo** ha un formato solo.

Ma ciò che il modello *sa* non sta nel campo: sta nei **pesi**. E i pesi non
hanno il formato del campo. Non possono essere letti dal modello come legge
un ingresso; non vengono scritti dallo stesso movimento che scrive nel campo,
ma da un processo diverso — la correzione per gradiente — che opera da fuori
del passaggio. Un trasformatore ha **due formati**, e un ponte fra i due che
va in un solo verso alla volta: dai pesi al campo a ogni passaggio (è
l'arricchimento), dal campo ai pesi solo durante l'addestramento.

Tre conseguenze.

**La chiusura sotto astrazione di un LLM è di due specie diverse.** Quella
*dentro* un passaggio, fra gli strati, è gratuita e avviene nel campo. Quella
che produce conoscenza duratura — le classi, le cornici, i circuiti — non è
fatta dal campo: è fatta dal gradiente, in un altro formato. I documenti
precedenti le hanno trattate come una.

**Ciò che un LLM impara dal contesto resta nel campo, e per questo svanisce.**
Non ha modo di passare ai pesi senza un addestramento (T§8). È il prezzo dei
due formati.

**Un substrato simbolico può avere ciò che un LLM non ha.** Se la memoria è
fatta di schemi e il campo è fatto di schemi, **il ponte non serve**: ciò che
si assesta nel campo *è già* nel formato della memoria, e ciò che è in memoria
può comparire nel campo come qualunque altra cosa. È la «permanenza
immediata» che T§8 metteva fra i vantaggi senza spiegarla: non è una proprietà
del simbolico in generale, è una conseguenza **possibile** del formato unico,
e solo di quello.

La condizione di C§5 va dunque riscritta, ed è più forte di come era:

> **Formato unico, precisato.** Il campo e la memoria hanno lo stesso formato:
> la memoria è fatta di schemi che il campo ha contenuto, e ogni cosa in
> memoria può essere *presente* nel campo come un'occorrenza. Niente di ciò
> che il sistema sa è, per il sistema, illeggibile.

L'ultima frase è F7 detta sulla memoria. Un LLM non la soddisfa: non può
guardare ciò che sa, può solo usarlo e parlarne. È la ragione per cui la sua
spiegazione non coincide con la sua traccia (T§2, fatto 6), ed è il punto in
cui un sistema a formato unico sarebbe *diverso* da un LLM e non una sua
approssimazione.

---

## 7. Che cosa ne segue per la teoria

**La «porta» fra sapere e dire è una proprietà del formato.** Se ogni cosa in
memoria può comparire nel campo, allora può essere *nominata*, *interrogata* e
*corretta* con lo stesso movimento con cui si legge una frase. Che la
conoscenza debba essere nominabile, e la condotta oggetto di discorso, non
sono requisiti da aggiungere: sono F7.

**Insegnare e imparare da sé diventano lo stesso atto.** Una lezione è
un'occorrenza di uno schema detta da qualcuno (§4.2); un accoppiamento
produce uno schema da ciò che ricorre. In entrambi i casi nel campo compare
uno schema, e ciò che ne segue è identico. La differenza fra i livelli L0–L5 e
L6 (S§6) non è di meccanismo: è **da dove viene lo schema** — da una voce o
dalla ricorrenza.

**Il residuo ha una forma esatta.** P9 chiedeva che ogni flusso che non arriva
lasci «la forma di ciò che gli è mancato». Nel formato quella forma è definita:
è **lo schema con il luogo rimasto aperto**. Non serve un formato per le
lacune: una lacuna è uno schema non finito, ed è per questo che la stessa
operazione che legge può completarla.

**La riduzione di C§11 si stringe ancora.** Erano tre cose: un mezzo a formato
unico, un movimento, un criterio di permanenza. Il movimento — l'accoppiamento
— è ora due operazioni sul formato (specificare, generalizzare) più il
sostegno che le pesa; il criterio di permanenza sceglie quali schemi tenere.
La teoria si può enunciare così:

> **Schemi, in un campo e in una memoria dello stesso formato; due operazioni
> che li specificano e li generalizzano; un sostegno su ogni occupazione; e si
> tiene ciò che accorcia.**

---

## 8. Dove può fallire

**Il costo dell'incontro.** Trovare dove uno schema parziale combacia con ciò
che è nel campo è, in generale, un problema combinatorio: è il prezzo di F2 e
F6 insieme. Le tradizioni simboliche lo hanno pagato caro. La sola difesa
strutturale è nel fondo del §4.1: se i luoghi sono occorrenze **in ordine**,
gli schemi sono soprattutto sequenze con buchi, e l'incontro è molto meno
costoso che fra grafi qualunque. Non so se quel caso favorevole regga quando
gli schemi salgono di piano.

**La generalizzazione può dare troppo.** Ciò che due schemi hanno in comune
può essere quasi niente — uno schema così aperto da combaciare con tutto. È il
problema della classe troppo larga di C§9, visto sull'operazione. Lo trattiene
solo l'economia (C§6.2): uno schema che combacia con tutto non accorcia
niente.

**L'autoinclusione può non chiudersi.** F7 dice che un sostegno è una cosa, e
dunque ha sostegni, che sono cose. Il regresso si ferma solo se il sostegno
resta una proprietà del legame (F5) e diventa una cosa **solo quando viene
nominato** — quando qualcuno chiede *perché*. È una risposta ragionevole; non
ho un argomento che mostri che basta.

**Ciò che non è uno schema.** Un numero, una durata, l'esecuzione di un
calcolo non sono configurazioni di luoghi. Devono stare *dentro* un luogo come
valori opachi con operazioni proprie. Finché sono pochi e fissi, non rompono
il formato; se crescono, sono formati in più che rientrano dalla finestra.

**La povertà del fondo.** Il §4.1 riduce i posti primitivi a ordine e
contenimento. È il fondo di un testo. Per un sistema che dovesse ancorarsi ad
altro che alla lingua — a ciò che fa, a un mondo — servirebbero altre
relazioni primitive, e non so se entrino nello stesso fondo o ne aprano un
altro.

**La lezione delle tradizioni che ci sono arrivate.** Le grammatiche a
unificazione e la grammatica delle costruzioni avevano il formato, il reticolo
e l'unificazione. Non hanno prodotto sistemi che comprendono. È possibile che
mancasse loro solo ciò che D e C aggiungono — la generalizzazione come
operazione attiva, il sostegno ritirabile, l'economia, la scala. È anche
possibile che il formato discreto abbia un limite che nessuna di quelle
aggiunte toglie. Questo documento non lo decide.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che esista
una specie di conoscenza linguistica non riducibile a una configurazione con
luoghi aperti; che le due operazioni, applicate agli schemi di una lingua
vera, generino un reticolo che non contiene le classi che i parlanti
mostrano di avere; che un sistema con campo e memoria nello stesso formato
risulti *incapace* di ciò che un sistema a due formati fa — cioè che la
separazione fra ciò che si sa e ciò che si sta elaborando non sia un limite
degli LLM ma una condizione della loro competenza.

L'ultima possibilità è la più seria e merita di essere detta bene. Può darsi
che l'illeggibilità dei pesi non sia un difetto: che comprendere richieda una
conoscenza **così fitta** che, se fosse presente nel campo come occorrenza,
lo sommergerebbe. In quel caso il formato unico pieno è impossibile, e la
condizione giusta è più debole: non «tutto ciò che si sa è leggibile», ma
«tutto ciò che si sa è *richiamabile* quando serve» — che è l'arricchimento,
e niente di più.

---

## 9. Letto nel progetto

Una lettura concettuale, breve.

parrot0 possiede **tre oggetti che sono quasi schemi**, costruiti in momenti
diversi per scopi diversi, ciascuno col suo lettore: la *forma di turno* (una
sequenza di pezzi, alcuni fissi, alcuni aperti e ristretti a una classe); il
*frame* della lettura (un predicato con i suoi posti, alcuni mancanti); il
*fatto come nodo a ruoli aperti* (`due-strutture-kb-viva.md`). Sono la stessa
cosa — una configurazione parzialmente specificata — in tre formati. E
accanto a loro restano il fatto ordinario, in cui il nome della relazione è
una posizione privilegiata (contro F2), e la regola.

Possiede anche, in piccolo, le due operazioni: l'unificazione è il suo
motore; e qualcosa che somiglia alla generalizzazione compare nel «contatto»
(l'intersezione fra episodi) e nella «quasi lezione». La prima è generale e
serve tutto; la seconda è locale e serve due casi.

Letto col §6, ha però dalla sua una cosa che pochi sistemi hanno: **campo e
memoria sono nello stesso mezzo**. I fatti del turno e i fatti che sa sono
fatti. È il vantaggio possibile del simbolico (§6), ed è già lì — ma poiché
ciò che sta nel campo e ciò che sta in memoria sono nello stesso mezzo e *non*
nello stesso formato (un nodo della lettura non è un fatto del mondo, una
forma non è una frase), il vantaggio non viene riscosso.

---

## 10. Che cosa questo documento cambia nei precedenti

- **C§5** («il formato unico è gratuito in un trasformatore») è corretto: lo
  è nel campo; fra campo e pesi i formati sono due (§6).
- **C§5, P1 precisato** diventa: *campo e memoria nello stesso formato* (§6).
  È più forte, ed è una proprietà che un LLM non ha.
- **T§7.3** (tre forme di conoscenza: attributi, licenze, contrasti): sono una
  forma, lo schema, a tre gradi di specificazione (§4.2).
- **T§8** (la permanenza immediata come vantaggio del simbolico): non è del
  simbolico, è del formato unico (§6).
- **T§3.3 e S§2.2**: le due operazioni nel campo e le mosse dell'accoppiamento
  sono le due operazioni sul formato, viste nell'uso e nella costruzione (§5).
- **C§3.2** (la chiusura orizzontale «fa di una sequenza un luogo»): non crea
  un luogo, arricchisce un luogo che c'è (§4.3).
- **C§9** («il formato unico può costare l'esattezza»): la risposta è nel
  §4.2 — ciò che ogni specie aveva di proprio è *contenuto* dello schema, non
  formato — con il residuo dichiarato dei valori opachi (§8).
- **P9** riceve la sua forma esatta: il residuo è uno schema non finito (§7).

---

## 11. Fonti

Rilette in questa sessione, da fonti secondarie:
- Smolensky 1990 sulle rappresentazioni a prodotto tensoriale; Plate sulle
  rappresentazioni olografiche ridotte; Kanerva sul calcolo iperdimensionale —
  il legame che conserva la dimensione contro quello che la fa crescere.
  [redwood.berkeley.edu — VSA models](https://redwood.berkeley.edu/wp-content/uploads/2021/08/Module2_VSA_models_slides.pdf)
- Goldberg 1995 e la grammatica delle costruzioni: abbinamenti di forma e
  significato a ogni livello, il continuo fra lessico e grammatica; e la
  critica di Boas sulla separazione che ritorna nella pratica.
  [cambridge.org — Constructionist Approaches](https://www.cambridge.org/core/elements/constructionist-approaches/4F37E9A2B97EB663F532B4068702055C)
- Geva et al. 2023 (T§11), per l'accumulo sull'ultimo token del soggetto.

A memoria, non riverificate (per le prime due la ricerca di questa sessione
non ha restituito fonti): la generalizzazione meno generale e il reticolo dei
termini (Plotkin); le strutture di tratti tipate, l'unificazione e la
gerarchia dei tipi (Kay, Shieber, Carpenter; le grammatiche a unificazione);
l'analisi a dipendenze contro quella a costituenti; la complessità
dell'incontro fra strutture parziali.

Dal progetto: `docs/plans/due-strutture-kb-viva.md` (il fatto come nodo a
ruoli aperti; le definizioni come espressioni);
`docs/plans/quadro-preliminare-kb-viva.md` (i nomi delle relazioni come
argomenti di altre relazioni); `docs/parrot-p0-syntax.md` §9 (le forme di
turno).
