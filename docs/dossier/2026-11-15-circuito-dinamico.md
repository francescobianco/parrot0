# Il circuito dinamico

> **Statuto.** Teoria, quattordicesimo documento. Sviluppa un'ipotesi di F.
> (15 novembre 2026), seguito diretto di
> [`2026-11-15-inferenza-macroscopica.md`](2026-11-15-inferenza-macroscopica.md)
> («M»):
>
> *«La natura del continuo, con la nucleazione e la struttura del ragionamento
> fine, è quello che rende gli LLM in grado di gestire il mai visto. Quello che
> abbiamo è un circuito che si trasforma mentre processa l'input. Sembra una
> metamorfosi della rete stessa, ma non lo è: la rete non cambia i suoi pesi
> dinamicamente all'inferenza. Quello che si sta ipotizzando è un circuito
> cognitivo dinamico adattivo, con gate e operatori che indirizzano le scelte:
> un modello rudimentale. Ma scommettiamo sul fatto che la natura ripeta se
> stessa a tutti i livelli in cui essa è sezionata.»*
>
> Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei flussi, «A»
> gli autoproblemi, «C» la chiusura sotto astrazione, «F» il formato unico,
> «N» la dinamica discreta, «G» l'altezza dei gradini, «E» esatto e graduato.
>
> **Che cosa questo documento fa.** Dà forma all'ipotesi in tre passi: dice
> che cosa sia, esattamente, il circuito che «si trasforma» se i pesi non
> cambiano; enuncia il modello rudimentale; e prende sul serio la scommessa
> sull'autosomiglianza, trovando che ha una formulazione precisa — *ciò che a
> un livello è imparare, al livello sopra è inferire* — e un punto in cui, per
> un sistema articolato, si spezza.
>
> **Livelli.** §2 riporta due risultati riletti in questa sessione. Il §3 e il
> §4 sono formalizzazione dell'ipotesi di F. Il §5 è la scommessa, dichiarata
> come tale. Il §6 è dove non regge.

---

## 1. Che cosa si trasforma, se i pesi non cambiano

L'osservazione di F. è esatta in entrambe le metà. Durante l'inferenza i pesi
sono fermi: la rete non si modifica. E tuttavia per ogni ingresso **il calcolo
che avviene è un altro**. Non è una contraddizione, e la distinzione che la
scioglie è il primo risultato del documento.

In una rete ci sono due cose che si usa chiamare «circuito».

- **Il generatore.** I pesi. Fissi. Non sono *un* circuito: sono ciò da cui i
  circuiti si ottengono.
- **L'istanza.** Per un dato ingresso, *quali* vie sono attive, *da dove*
  viene portato che cosa, *quali* contributi sono accesi. Questo è un circuito
  in senso proprio: ha una topologia, e la topologia dipende dall'ingresso.

La dipendenza dall'ingresso entra in due punti, che sono le due operazioni di
T§3.3 viste nel loro lato dinamico.

**L'instradamento è calcolato dal contenuto.** A quale posizione una testa di
attenzione guarda non è scritto nei pesi: è il risultato di un confronto fra
ciò che c'è, adesso, nelle posizioni. I pesi fissano *il criterio* del
confronto; il *collegamento* che ne esce è nuovo a ogni ingresso. I
collegamenti effettivi di un trasformatore sono una funzione di ciò che vi
scorre.

**L'accensione è calcolata dal contenuto.** Ogni unità non lineare è una
**porta**: accesa o spenta secondo ciò che riceve. Un ingresso sceglie un
insieme di porte aperte, e con le porte fissate ciò che resta è un calcolo
molto più semplice.

Dunque il «circuito che si trasforma mentre processa» esiste, ed è l'istanza.
E c'è una terza proprietà, che è quella che F. coglie con «mentre processa»:

**L'istanza si costruisce a strati, e ogni strato decide il successivo.** Le
porte e i collegamenti del secondo passaggio dipendono da ciò che il primo ha
scritto. Il circuito non viene scelto e poi eseguito: **si costruisce
eseguendosi**. A metà calcolo non esiste ancora la sua seconda metà.

> I pesi non sono un circuito. Sono un **generatore di circuiti**. L'inferenza
> non percorre un circuito: ne **istanzia** uno, per questo ingresso, mentre
> lo usa.

---

## 2. Che cosa si sa

### 2.1 I pesi veloci

L'idea che una rete abbia, accanto ai pesi lenti che cambiano con
l'addestramento, dei **pesi veloci** che cambiano durante l'elaborazione è
stata formulata esplicitamente: i pesi veloci conservano memorie temporanee
del passato recente, e sono un modo — plausibile anche per un cervello — di
realizzare quell'attenzione al passato che i modelli di sequenza usano. In
quella formulazione l'attività nascosta non viene copiata e conservata, ma
depositata in una matrice di pesi che decade in fretta; e l'intensità con cui
si guarda a un momento passato è data dal confronto fra lo stato corrente e
quello di allora (Ba, Hinton, Mnih, Leibo, Ionescu 2016; riletto in questa
sessione).

È la formulazione che corrisponde all'intuizione di F.: **l'attenzione è una
rete i cui collegamenti cambiano mentre lavora**, senza che i pesi lenti
vengano toccati.

### 2.2 Dentro l'inferenza c'è un apprendimento

Il secondo risultato è quello su cui poggia la scommessa del §5. Quando un
trasformatore impara dal contesto — pochi esempi nel testo, e poi un caso
nuovo — che cosa fa? Per casi semplici (regressione lineare) è stato mostrato,
per costruzione e per confronto, che **il passaggio in avanti realizza
un'ottimizzazione**: un solo strato di attenzione produce la stessa
trasformazione dei dati di un passo di discesa del gradiente su una perdita
costruita dagli esempi nel contesto. I modelli addestrati risultano, in questo
senso, ottimizzatori che imparano un modello *dentro* il proprio passaggio in
avanti (von Oswald et al. 2023; Akyürek et al. 2023; riletti in questa
sessione). Un lavoro successivo estende l'idea a modelli autoregressivi su
compiti semplici.

Cautela, dalle stesse fonti: il risultato è stabilito per modelli lineari e
compiti di regressione. Che valga per ciò che fa un modello grande sul
linguaggio è un'estrapolazione.

Preso per ciò che vale, dice una cosa notevole: **l'addestramento lento ha
prodotto un sistema la cui inferenza è, essa stessa, un apprendimento veloce.**

*A memoria, non riverificato* (la ricerca non ha restituito fonti): le
previsioni di un modello, lette strato per strato, si precisano
progressivamente — sono vaghe in basso e nette in alto.

---

## 3. Il modello rudimentale

F. propone un modello: *un circuito cognitivo dinamico adattivo, con gate e
operatori che indirizzano le scelte*. Lo si può enunciare con i termini che la
teoria ha già, e conviene farlo, perché si vede che cosa aggiunge.

**Gli elementi.**

- *Luoghi* (T§3.2): le occorrenze a cui l'informazione si attacca.
- *Porte*: condizioni che accendono o spengono un contributo. Una porta legge
  il campo e decide se ciò che controlla prende parte. Nella teoria è il
  sostegno che supera, o no, un contrasto (T§3.4).
- *Operatori*: ciò che sposta. Portano qualcosa da un luogo a un altro secondo
  la corrispondenza fra un bisogno e un'offerta (T§3.3).

**Il circuito di un ingresso.** L'insieme delle porte aperte e degli operatori
che hanno agito. È un grafo sui luoghi. Per una frase è, alla lettera, la sua
lettura (A§5.2: «un'analisi a dipendenze è il grafo degli instradamenti che
l'hanno letta»).

**Le tre proprietà che lo fanno dinamico.**

1. *Dipende dal contenuto.* Quali porte e quali operatori lo decide ciò che è
   nel campo, non una scelta fatta prima.
2. *Si costruisce per stadi.* Ciò che uno stadio scrive è ciò che lo stadio
   dopo legge per decidere le proprie porte.
3. *È graduato finché non si legge l'uscita.* Porte mezze aperte, vie
   concorrenti: le alternative convivono (P3), e l'istanza si definisce
   precisandosi.

**Che cosa aggiunge alla teoria.** In sé niente di nuovo: è T§3 guardato come
*oggetto prodotto* invece che come regime. Ma questo sguardo dà tre cose che
prima mancavano.

*Il circuito di un ingresso è una cosa.* Si può conservare (è la traccia),
confrontare con un altro, generalizzare. Due letture che hanno lo stesso grafo
con riempitivi diversi sono **lo stesso circuito** — e ciò che hanno in comune
è uno schema (F§5).

*Uno schema è un circuito congelato; un circuito è uno schema scongelato.* Il
consolidamento di T§7.4 — ciò che ricorre come percorso diventa memoria — è il
passaggio dal primo al secondo; il richiamo è il passaggio inverso. Generatore
e istanza non sono due specie di oggetto: sono **la stessa cosa a due
velocità**.

*Il mai visto ha un posto.* Lo spazio delle istanze è enormemente più grande
del generatore. Un ingresso mai visto non richiede un circuito che esista già:
richiede che il generatore sappia **istanziarne uno nuovo**. È qui che sta la
capacità di gestire il nuovo, e il §4 dice in quali modi.

---

## 4. Come si gestisce il mai visto

L'ipotesi di F. attribuisce questa capacità al continuo e alla nucleazione. Va
scomposta, perché sono tre capacità diverse, e solo una dipende dal continuo
nel senso forte.

**Per composizione.** Parti note in una combinazione mai vista. Le porte e gli
operatori sono gli stessi; il grafo è nuovo. Non richiede continuità: richiede
che le parti siano **ricombinabili** — che ciò che una produce abbia la forma
di ciò che un'altra accetta. È la chiusura di C e il formato unico di F. Un
sistema articolato lo fa per costruzione, ed è anzi il suo punto forte.

**Per vicinanza.** Un ingresso che non combacia con niente di noto, ma è
*vicino* a qualcosa di noto. In un mezzo continuo porte e collegamenti
dipendono dal contenuto con continuità: un ingresso un poco diverso istanzia
un circuito un poco diverso. Il nuovo riceve una **mescolanza** dei circuiti
dei suoi vicini. Questa è la parte che il continuo dà gratis, e la nucleazione
di M è il suo corrispondente nel tempo: nel calcolo, un'interpretazione
*comincia* come sovrapposizione debole di molte e si precisa.

In un mezzo articolato le porte sono nette. Il corrispondente esiste ed è già
nella teoria: ciò che non combacia con uno schema combacia con un suo
**antenato** — lo schema reso più generale aprendo il luogo dove differisce
(O§3). Il nuovo riceve il circuito del più vicino dei suoi antenati. È
vicinanza, ma a gradini: si degrada per generalizzazione invece che per
sfumatura.

**Per adattamento al contesto.** Il compito stesso è nuovo, ed è definito da
ciò che è stato detto poco prima. Qui il generatore non istanzia soltanto un
circuito: **viene configurato** da ciò che precede. È il fenomeno del §2.2, ed
è il livello di mezzo della scommessa che segue.

---

## 5. La scommessa: la natura ripete se stessa

F. scommette che la stessa forma ricorra a ogni livello in cui il fenomeno
viene sezionato. È una scommessa — lo dice lui — e come tale va trattata:
resa abbastanza precisa da poter essere sbagliata.

### 5.1 I tre livelli

Sezionando per **velocità**, in un LLM ci sono tre livelli, e in ciascuno c'è
la coppia generatore/istanza del §1.

| livello | che cosa è fermo | che cosa si forma | in quanto tempo |
|---|---|---|---|
| **lento** | l'architettura | i pesi | l'addestramento |
| **medio** | i pesi | lo stato del contesto: che cosa si sta facendo, di che cosa si parla | una conversazione |
| **rapido** | i pesi e il contesto | il circuito di questa parola | un passaggio |

A ogni livello, ciò che si forma **nuclea** dentro ciò che è fermo: comincia
come sovrapposizione debole e si precisa. Nel lento, è la formazione dei
circuiti (M§2.2: tre fasi continue). Nel rapido, è il precisarsi
dell'interpretazione da uno strato all'altro. Nel medio, è l'apprendimento dal
contesto.

### 5.2 La forma esatta della scommessa

Il §2.2 permette di dire la scommessa in un modo che non è una metafora:

> **Ciò che a un livello è imparare, al livello sopra è inferire.**

L'addestramento (imparare, al livello lento) produce pesi la cui inferenza è
un apprendimento dal contesto (imparare, al livello medio). L'apprendimento
dal contesto produce uno stato la cui «inferenza» è l'istanziazione del
circuito della parola seguente. A ogni gradino, il prodotto di un
apprendimento è un generatore; e ciò che quel generatore *fa* è un
apprendimento più veloce.

È un'autosomiglianza in senso proprio: non «le cose si somigliano», ma **la
stessa relazione fra due velocità, ripetuta**. E ha una conseguenza che la
rende più di un'osservazione: se è vera, **non servono tre meccanismi**.
Serve uno, applicato a tre velocità, con un modo di passare ciò che si forma
al livello veloce nel livello lento (consolidare) e viceversa (richiamare).

### 5.3 I tre livelli, in un sistema articolato

Qui la scommessa incontra il progetto, e l'incontro è notevole. parrot0 ha,
per disegno, **esattamente questi tre livelli**:

| livello | in parrot0 |
|---|---|
| lento | la base di conoscenza |
| medio | la sessione: i turni conservati, le questioni aperte («la sessione è il prompt») |
| rapido | la lettura del turno |

E la teoria aveva già i tre regimi di T§6 — in memoria, in lunghezza, in
profondità — che sono gli stessi tre, visti dal lato di *dove sta
l'intermedio*.

Ciò che la scommessa aggiunge è un vincolo forte, che il progetto non
rispetta e la teoria non aveva enunciato:

> I tre livelli devono essere fatti **dello stesso meccanismo**. Leggere un
> turno, tenere una conversazione e accrescere la conoscenza sono la stessa
> operazione a tre velocità — non tre sottosistemi.

È F§6 (campo e memoria nello stesso formato) reso dinamico: non basta che
abbiano lo stesso formato; devono essere mossi dallo stesso movimento.

E dà alla scala dei livelli L0–L6 del progetto una lettura che non aveva.
Insegnare parlando *è* il livello medio: ciò che si dice in una conversazione
configura il sistema per quella conversazione, come gli esempi nel contesto
configurano un modello. La differenza con un LLM è ciò che accade *dopo*: in
un LLM lo stato del contesto svanisce; in un sistema a formato unico può
**scendere** nel livello lento. È il vantaggio di F§6, e nella scommessa ha un
nome preciso: **un sistema in cui il livello medio consolida nel lento.**

---

## 6. Dove l'autosomiglianza si spezza

Una scommessa onesta dice dove potrebbe perdere. Ci sono tre punti, e il terzo
è quello che conta per noi.

### 6.1 In un LLM, il livello lento non è come gli altri

Ai livelli medio e rapido il calcolo va in una direzione sola: dal basso
all'alto, un passaggio. Al livello lento c'è un segnale che torna indietro e
corregge tutto ciò che ha contribuito. Il §2.2 dice che il passaggio in avanti
*può riprodurre* l'effetto di un passo di correzione; non dice che i due
processi siano lo stesso. L'autosomiglianza vale per la **forma** — generatore,
istanza, nucleazione — non per il **meccanismo**.

### 6.2 I tre livelli non hanno la stessa capacità

Un contesto è corto; i pesi sono enormi. Ciò che il livello medio può formare
è una configurazione di ciò che il lento già contiene, non qualcosa di
paragonabile. La somiglianza è di forma, non di scala.

### 6.3 In un sistema articolato si spezza fra il rapido e il lento

Questo è il punto. M distingueva la **nucleazione** (una struttura che
comincia senza essere proposta) dalla **proposta** (una struttura formulata e
poi messa alla prova), e diceva che un sistema articolato ha solo la seconda.
Alla luce dei tre livelli, non è del tutto vero — ed è vero in modo diseguale.

**Al livello rapido un sistema articolato ha qualcosa di molto vicino alla
nucleazione.** Leggere una frase non richiede di proporre una lettura intera:
le parti sono piccole — le parole, i tratti, gli schemi che potrebbero
applicarsi — e si possono tenere tutte insieme, con le alternative che
convivono e si restringono a vicenda finché il campo si assesta (P3, E§4).
Un'interpretazione comincia come molte interpretazioni parziali sovrapposte.
Non è continuo, ma ha la stessa forma: nessuno formula la lettura prima che la
lettura ci sia.

**Al livello lento no.** Perché una struttura nuova nasca nella conoscenza
serve una sorgente che la formuli (ricorrenza, arresto, bivio, interlocutore:
N§5, E§7).

Perché la differenza? La risposta è nella scommessa stessa, ed è la parte più
utile di questo documento.

> **Al livello rapido la nucleazione è possibile perché il livello lento ha già
> costruito le parti.** Una lettura può assestarsi senza essere proposta perché
> gli schemi fra cui assestarsi esistono. Ciò che rende possibile nucleare a un
> livello è il generatore del livello sopra.

In un LLM la catena ha un fondo: al livello lento le «parti» sono i parametri
stessi, grezzi, e lì la nucleazione è fatta dal gradiente su un mezzo
continuo. In un sistema articolato la catena, al livello lento, **non ha parti
sotto di sé**: gli schemi non sono fatti di qualcosa di più piccolo fra cui
assestarsi.

La scommessa di F. indica come rimediare, ed è una conseguenza non banale:
**dare al livello lento un generatore suo.** Cioè un insieme di parti —
operazioni che formano schemi: aprire un luogo, fonderne due, comporre una
sequenza, raffinare una classe (F§5, C§3) — fra cui uno schema nuovo possa
*assestarsi* come una lettura si assesta fra gli schemi. Imparare uno schema
diventerebbe **leggere l'esperienza**, con gli operatori di formazione al
posto degli schemi e la base dei casi visti al posto della frase.

È ciò che A§2.3 chiedeva con il criterio del ponteggio — *la capacità che il
sistema usa per imparare è la stessa che sta imparando?* — e che C§7 intuiva
dicendo che la chiusura è «l'accoppiamento applicato fra piani». Qui prende la
sua forma: **l'apprendimento è una lettura di livello superiore**, e la
scommessa dice che dovrebbe essere fatta dello stesso meccanismo della lettura
ordinaria.

Che questo dia al livello lento una nucleazione vera, o solo una proposta a
grana più fine, non lo so. La differenza fra le due, dopo questo documento, è
più sottile di come M la presentava: una proposta fatta di parti abbastanza
piccole e abbastanza numerose, tenute tutte insieme, è indistinguibile da
fuori da una nucleazione.

---

## 7. Che cosa ne segue

**L'unità della teoria passa dalle operazioni al livello.** T aveva due
operazioni; F le ritrovava sul formato; ora la stessa coppia
generatore/istanza ricorre a tre velocità. Se la scommessa regge, la teoria ha
**una sola cosa**: un generatore che istanzia, per assestamento, qualcosa che
— conservato — diventa generatore al livello sotto.

**Il «circuito cognitivo dinamico» di F. è il nome giusto per l'oggetto che la
serie cercava.** Non il circuito fisso (che non c'è, M§1), non la regola (che
è una teoria efficace, M§5): l'istanza che si costruisce eseguendosi.

**La differenza con un LLM si sposta ancora.** Non «discreto contro continuo»,
non «proposta contro nucleazione» senza qualifiche: un LLM nuclea a tutti e tre
i livelli e non consolida dal medio al lento; un sistema articolato potrebbe
nucleare al rapido, proporre al lento, e **consolidare fra tutti**. Sono due
architetture diverse dello stesso schema a tre livelli, con i punti forti in
posti diversi.

---

## 8. Dove questo può essere sbagliato

**L'autosomiglianza può essere una somiglianza.** Tre cose che hanno la forma
«generatore e istanza» non sono per questo la stessa cosa. La scommessa ha
contenuto solo se un meccanismo scritto per un livello **funziona** a un
altro; finché non accade, è un'analogia ordinata.

**Il risultato del §2.2 è stretto.** Che l'inferenza contenga un apprendimento
è mostrato per la regressione lineare. La forma esatta del §5.2 poggia lì.

**Il generatore del livello lento può non esistere.** Il §6.3 chiede un
insieme di operazioni di formazione abbastanza ricco da far assestare uno
schema senza formularlo. È ciò che la programmazione induttiva e i suoi
parenti hanno cercato, con risultati limitati (O§6).

**«Gestire il mai visto» può essere meno di quanto sembra.** Gli LLM gestiscono
bene il nuovo che è una ricombinazione o una vicinanza di ciò che hanno visto,
e male il nuovo che non lo è. Attribuire loro una capacità generale sul mai
visto è più di quanto si sappia.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che i tre
livelli di un modello, guardati da vicino, usino meccanismi che non hanno
niente in comune oltre al nome; che in un sistema articolato il livello rapido,
fatto delle stesse operazioni del lento, non legga; che ciò che si forma al
livello medio non possa scendere nel lento senza cambiare natura — che una
cosa detta in una conversazione e una cosa saputa siano, irriducibilmente, due
specie.

---

## 9. Che cosa questo documento cambia nei precedenti

- **M§1** («non c'è un pezzo che sia la regola»): precisato. Non c'è nei pesi;
  c'è, per ogni ingresso, come **istanza** (§1).
- **M§4 e M§7** (nucleazione contro proposta): la distinzione resta, ma è
  **diseguale per livello**. Al rapido un sistema articolato ha quasi una
  nucleazione; al lento ha solo proposta — perché nucleare a un livello
  richiede il generatore del livello sopra (§6.3).
- **T§6** (i tre regimi): sono i tre livelli della scommessa; e fra loro ci
  sono due passaggi, consolidare e richiamare.
- **F§6** (campo e memoria nello stesso formato): reso dinamico — stesso
  formato **e stesso movimento** (§5.3).
- **A§2.3** (il criterio del ponteggio) e **C§7** (la chiusura come
  accoppiamento fra piani): prendono la forma *l'apprendimento è una lettura
  di livello superiore* (§6.3).
- **T§7.4** (nascita di un circuito: arresto, composizione in lunghezza,
  riconoscimento del ricorrente, consolidamento): è il percorso dal rapido al
  lento attraverso il medio.
- **La scala L0–L6**: insegnare parlando è il livello medio; ciò che distingue
  un sistema a formato unico da un LLM è che il medio consolida nel lento
  (§5.3).
- **`PRINCIPLES.md`**, il corollario sulla struttura frattale («ogni piccola
  parte è essa stessa un sistema locale»): lì era un'intuizione
  architettonica. Qui ha una formulazione che può essere sbagliata (§5.2).

---

## 10. Fonti

Rilette in questa sessione:
- Ba, Hinton, Mnih, Leibo, Ionescu, *Using Fast Weights to Attend to the
  Recent Past*, NIPS 2016.
  [arxiv.org/abs/1610.06258](https://arxiv.org/pdf/1610.06258)
- von Oswald et al., *Transformers learn in-context by gradient descent*, ICML
  2023. [arxiv.org/abs/2212.07677](https://ar5iv.labs.arxiv.org/html/2212.07677)
- Akyürek et al., *What learning algorithm is in-context learning?
  Investigations with linear models*, ICLR 2023.
  [arxiv.org/abs/2211.15661](https://arxiv.org/abs/2211.15661)
- Nanda et al. 2023 (già citato in M), per le tre fasi della formazione.

A memoria, non riverificate (la ricerca non ha restituito fonti): il
precisarsi delle previsioni da uno strato all'altro; le reti come famiglie di
calcoli semplici selezionati dalle porte; i limiti della generalizzazione dei
modelli fuori da ciò che hanno visto.

Dal progetto: `PRINCIPLES.md` (la struttura frattale; «la sessione è il
prompt» in `kb/core/discourse.p0` §6).
