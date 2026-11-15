# L'altezza dei gradini

> **Statuto.** Teoria, undicesimo documento. Affronta l'unica domanda che il
> decimo ([`2026-11-15-paesaggio.md`](2026-11-15-paesaggio.md), «P») lasciava
> aperta (P§8.1): *quanto pagano, presi uno per uno, gli appigli che la lingua
> offre — sono abbastanza alti da essere visti da un passo discreto?* Nessun
> codice, nessuna misura, nessun piano. «T» è la teoria dei flussi, «A» gli
> autoproblemi, «S» ancoraggio-accoppiamento-scala, «D» la soglia nel mezzo
> discreto, «C» la chiusura sotto astrazione, «F» il formato unico, «I»
> l'illeggibilità dei pesi, «O» l'ipotesi scomoda, «N» la dinamica discreta.
>
> **Che cosa questo documento fa.** P diceva che questa non è una domanda sulla
> teoria ma sulla lingua. Qui la si tratta come tale: che cosa si sa di *come è
> distribuito* ciò che in una lingua si può imparare. Ne esce che «altezza» era
> una grandezza sola dove ne servono due, e che la risposta non è una soglia ma
> una **mappa**: quali gradini un passo discreto vede, quali no, e perché.
>
> **Livelli.** §2 riporta numeri riletti in questa sessione, con le cautele che
> le fonti stesse danno; i numeri sono ordini di grandezza, non misure mie. Il
> resto è argomento.

---

## 1. La domanda era mal posta in un punto

P§5.2 parlava di gradini «troppo bassi». Ma un gradino — una distinzione, uno
schema, ciò che una volta acquisito accorcia la descrizione — ha **due
dimensioni**, non una:

- quanto fa risparmiare **ogni volta che si applica** — la sua *alzata*;
- **a quanti casi** si applica — la sua *larghezza*.

Ciò che paga è il prodotto. Ma le due dimensioni non sono intercambiabili per
chi deve *accorgersi* del gradino, e la differenza è tutta lì. Ci sono quattro
tipi.

| | **stretto** (pochi casi) | **largo** (molti casi) |
|---|---|---|
| **alto** (risparmia molto ogni volta) | un fatto, un riferimento, un'espressione fissa | una regola di grammatica, una classe netta |
| **basso** (risparmia poco ogni volta) | rumore, o un'idiosincrasia | una tendenza: ciò che è *plausibile*, *tipico*, *nel tono* |

La domanda di P va rifatta per ciascuna casella.

---

## 2. Che cosa si sa di come è distribuito ciò che si può imparare

### 2.1 Non c'è una scala caratteristica

Le frequenze delle parole seguono una legge di potenza. In un corpus di circa
un milione di parole la più frequente da sola copre quasi il 7% del testo;
**135 parole coprono la metà**; le 2000 più frequenti arrivano intorno
all'80% (riletto in questa sessione; la legge è empirica e la sua causa non è
ben compresa).

La conseguenza che interessa è una proprietà delle leggi di potenza con questo
esponente: **ogni decade di rango porta circa la stessa quantità**. Le prime
dieci parole, quelle dalla decima alla centesima, quelle dalla centesima alla
millesima: ciascun gruppo pesa all'incirca uguale. Non esiste una frequenza
sotto la quale «resta poco». Qualunque taglio perde una frazione costante per
ogni decade che lascia fuori.

Vale per le parole; è ragionevole, e non lo ho verificato, che valga per le
costruzioni e per i fatti. Lo assumo come ipotesi di lavoro.

### 2.2 Il conteggio arriva lontano, e si ferma prima

Sullo stesso testo di cento milioni di caratteri, i compressori che predicono
il carattere seguente mescolando molti modelli di contesto arrivano a circa
**1,2–1,3 bit per carattere**; i modelli a trasformatore intorno a **1,0**
(riletto in questa sessione: circa 1,27 per uno, 1,17–1,20 per un altro,
0,97–0,99 per i trasformatori). Tre cautele: il confronto non è alla pari — i
primi sono compressori veri, che pagano anche il costo di ciò che producono;
le fonti non concordano sui decimali; e i migliori fra quei compressori
contengono già componenti neurali, quindi non rappresentano il «conteggio
puro».

Con queste cautele, l'ordine di grandezza dice due cose insieme. Partendo da
otto bit per carattere, **quasi tutta** la strada si fa con metodi che
contano contesti. E ciò che i modelli continui aggiungono in più è, in bit,
**poco**: qualche decimo.

### 2.3 Il poco è dove sta ciò che cerchiamo

*A memoria, non riverificato.* Nell'addestramento di un modello l'errore cala
in fretta all'inizio — ortografia, parole, sintassi — e poi molto lentamente,
per un tratto lunghissimo, durante il quale i guadagni in bit sono minimi e i
guadagni in capacità sono grandi: è in quel tratto che compaiono la coerenza a
lunga distanza, la conoscenza del mondo, il ragionamento.

Messo accanto al §2.2: **ciò che chiamiamo comprendere sta negli ultimi
decimi di bit.** La lunghezza, come grandezza, vi è quasi cieca: per essa quel
tratto vale poco.

Questo è un fatto scomodo per N, e va detto subito. N§3 faceva della lunghezza
la quantità unica che ogni passo fa calare. È ancora la quantità giusta — è la
stessa che un LLM riduce. Ma una dinamica che la segue **ottiene per prima, e
per molto tempo, ciò che pesa di più in bit**, e ciò che pesa di più in bit
non è ciò che conta di più.

---

## 3. Che cosa vede un passo discreto, casella per casella

La dinamica di N ha due sorgenti di mosse: l'**arresto** (ciò che resta
inspiegato propone lo schema che manca) e la **ricorrenza** (ciò che compare
insieme viene generalizzato). Ciascuna vede alcuni tipi di gradino e non altri.

### 3.1 Alto e largo: la grammatica

Si vede da entrambe le sorgenti, presto, con poco materiale. È ciò che D§2.2
chiamava il lato facile, ed è coerente col fatto che la struttura sintattica
compare di colpo e per prima (A§3). Qui il discreto non ha svantaggi.

### 3.2 Alto e stretto: i fatti, i riferimenti

Un fatto si applica raramente, ma quando si applica decide: senza di esso la
parola giusta è una fra migliaia, con esso è certa. È un gradino stretto e
**molto alto**.

Lo vede l'arresto, e lo vede **da un caso solo**: una parola del tutto
inattesa è un residuo grande, e un residuo grande è una proposta precisa
(N§5). Non serve che ricorra. È il tipo di gradino per cui un sistema
articolato è fatto: un fatto è uno schema esatto, si scrive in un atto, si
ritira in un altro.

Di questi gradini ce ne sono moltissimi — è la coda lunga del §2.1 — e
ciascuno va acquisito per conto suo. Il limite qui non è l'altezza: è **la
quantità di materiale e di memoria**. È un limite che un sistema simbolico
condivide con qualunque altro, e sul quale ha un vantaggio (la permanenza
immediata, F§6).

### 3.3 Basso e largo: le tendenze

È la casella difficile. Una tendenza si applica quasi ovunque e ogni volta
sposta poco: *questo verbo sta più spesso con cose di questa specie*, *in
questo registro è più probabile quest'altra parola*, *dopo questo ci si
aspetta più o meno questo*.

L'arresto **non la vede**. Ogni singolo caso in cui la tendenza avrebbe
aiutato lascia un residuo minuscolo: niente si è fermato, niente è rimasto
inspiegato in modo netto. Non c'è proposta.

La ricorrenza la vede **solo lungo le dimensioni che sta già contando**. Se il
reticolo contiene la classe giusta e la cornice giusta, la tendenza è un
conteggio su quella coppia, e si accumula senza difficoltà. Se la dimensione
lungo cui la tendenza corre non è fra quelle tabulate — se la classe che la
renderebbe visibile non esiste ancora — non c'è niente che la conti.

Qui sta il vantaggio residuo del continuo, e ora si può dire con esattezza:

> Un mezzo continuo somma errori minuscoli **lungo tutte le direzioni
> insieme**, senza dover prima ipotizzare lungo quale dimensione sommarli. La
> dimensione emerge come direzione. Un sistema articolato vede una tendenza
> solo se qualcuno — l'arresto, la ricorrenza, un interlocutore — gli ha già
> dato la dimensione lungo cui contarla.

Non è la somiglianza in generale (T§8), né la gradualità in generale (I§4).
È una cosa più stretta: **la scoperta di regolarità larghe e basse lungo
dimensioni che nessuno aveva proposto.**

### 3.4 Basso e stretto

Non paga, e non va cercato. Un sistema che lo acquisisce sta memorizzando
rumore. Vale la pena nominarlo solo perché un mezzo continuo lo acquisisce
comunque, in parte — ed è una delle forme della sua inaffidabilità.

---

## 4. Tre cose che spostano la mappa

La mappa del §3 non è fissa. Tre meccanismi, tutti già nella teoria, la
cambiano — e nessuno dei tre era stato visto in questa luce.

### 4.1 Molti gradini bassi diventano uno alto, attraverso una classe

Una tendenza fra singole parole è bassa. Ma se le parole stanno in una classe,
la stessa tendenza si scrive **una volta, sulla classe**, e raccoglie tutti i
casi dei membri (C§4). Mille regolarità minuscole, ciascuna sotto la soglia,
diventano uno schema solo che la supera largamente.

È ciò che un modello continuo fa quando rappresenta le parole in poche
dimensioni invece che una per una: spiega moltissime associazioni a coppie con
pochi numeri per parola. La classe è il corrispondente discreto. Quindi la
casella «basso e largo» **non è persa per principio**: è accessibile nella
misura in cui la tendenza *passa per una classe*.

La differenza che resta è di precisione. Un modello continuo dà a ogni parola
un'appartenenza graduata a molte dimensioni sovrapposte. Un reticolo dà
appartenenze nette a molte classi sovrapposte, con un sostegno. Il secondo
approssima il primo; ogni confine netto perde qualcosa, e ciò che perde è
proprio la parte fine della tendenza.

### 4.2 La soglia scende col materiale

Uno schema si tiene se ciò che fa risparmiare supera ciò che costa scriverlo
(N§3). Ciò che fa risparmiare cresce con quante volte si applica, cioè col
materiale; ciò che costa no. **Un gradino che con poco materiale è sotto la
soglia, con più materiale la supera.**

Unito al §2.1: poiché ogni decade pesa uguale, dieci volte più materiale rende
visibile una decade in più di gradini. Non c'è un punto di arrivo; c'è un
fronte che avanza, e avanza col logaritmo del materiale.

Vale lo stesso per un mezzo continuo, che non ha un costo di scrittura ma ha
bisogno di abbastanza casi perché una regolarità emerga dal rumore. Su questo
punto — l'altezza minima visibile per i gradini che si sanno contare — la
distanza fra i due è **più piccola di quanto P§5.2 lasciasse credere**.

### 4.3 La soglia scende con ciò che si sa

Questo è il punto più importante dei tre, e ribalta un'aspettativa.

Il costo di scrivere uno schema non è fisso: dipende da **quanto di esso è già
scritto altrove**. In un reticolo uno schema nuovo si descrive come una
piccola differenza da un antenato — *come quello, ma con questo*. Più il
reticolo è ricco, meno costa dire una cosa nuova.

Dunque l'altezza che conta — il rapporto fra ciò che un gradino rende e ciò
che costa acquisirlo — **cresce man mano che si sale**. Un gradino troppo
basso per chi sa poco è abbastanza alto per chi sa molto, non perché renda di
più ma perché costa meno.

Tre fatti già citati nella serie sono coerenti con questo: l'accelerazione del
vocabolario nei bambini (S§3); l'apprendimento da un solo esempio una volta
acquisita una regolarità di secondo ordine (D§5.3); e il fatto che nei modelli
le distinzioni fini compaiono **tardi** (§2.3). La scala fine non è
irraggiungibile: è raggiungibile *dopo*.

---

## 5. Il profilo che ne esce

Messe insieme le tre cose, la previsione di T§8 e P§7 — «corretto, spiegabile,
rigido» — si può sostituire con una più precisa.

Un sistema che impara con la dinamica di N acquisisce:

1. **presto e bene** ciò che è alto e largo: la grammatica, le classi nette;
2. **uno per uno, senza limite di principio**, ciò che è alto e stretto: i
   fatti, i riferimenti, le espressioni fisse — limitato dal materiale e non
   dall'altezza;
3. **progressivamente**, ciò che è basso e largo *lungo le dimensioni che il
   suo reticolo contiene* — sempre di più man mano che il reticolo cresce e il
   costo di scrivere scende;
4. **non acquisisce**, se non per approssimazione, ciò che è basso e largo
   lungo dimensioni che il reticolo non ha e che niente gli propone.

La casella 4 ha un nome nella lingua comune: è ciò che chiamiamo **senso
comune**, plausibilità, tatto — il giudizio graduato su ciò che è tipico, che
nessuno enuncia e che non produce mai un errore netto quando manca, ma una
stonatura.

E ha un nome nel corpus del progetto, che ci era arrivato per altra via.
`interlocutore-di-frontiera.md` dichiarava, fra i residui che nessun
intervento chiudeva, i *giudizi graduati e appresi su spazi troppo grandi per
essere enumerati*, e la *coda della conoscenza tacita*. La teoria arriva allo
stesso punto, con una ragione: non è un residuo perché è difficile, è un
residuo perché **è basso, largo, e corre lungo dimensioni che nessun arresto
propone**.

Detto in una frase: un sistema così avrebbe una comprensione **esatta** —
fatti, riferimenti, inferenze, grammatica — e una comprensione **graduata**
debole. Il contrario, quasi esatto, di un LLM, che ha una comprensione
graduata eccellente e un'esattezza inaffidabile.

---

## 6. Che cosa questo dice della dinamica

Il §2.3 va preso sul serio per N.

**La quantità unica è giusta, e ordina male.** La lunghezza è ciò che va fatto
calare; ma calarla in fretta significa prendere per prima la grammatica e per
ultimo, forse mai, ciò che sta negli ultimi decimi di bit. Un LLM ha lo stesso
ordine — lo si vede nel suo addestramento — e ci arriva perché non si ferma.
Per una dinamica discreta questo ha una conseguenza pratica di principio: **la
lunghezza dice in che direzione muoversi, non quando si è arrivati.** Non c'è
un punto in cui i guadagni smettono; diventano solo più piccoli, e la parte
che interessa sta dove sono più piccoli.

**L'arresto e la ricorrenza non bastano per la quarta casella.** Serve una
terza sorgente di dimensioni. Due candidati sono già nella teoria:

- *la chiusura sotto astrazione* (C): se le classi si formano raggruppando ciò
  che ha distribuzioni simili, allora una tendenza larga e bassa **è essa
  stessa** ciò che fa nascere la classe lungo cui la si conterà. La dimensione
  non viene proposta da un arresto: emerge da molte piccole somiglianze
  sommate. È il modo discreto di fare ciò che §3.3 attribuiva al continuo — e
  dipende da quanto ricco è il procedimento che forma le classi;
- *l'interlocutore*: una stonatura è ciò che una persona nota e un sistema no.
  «Non si dice così» è una lezione che consegna, in un colpo, una dimensione
  che nessun arresto avrebbe proposto. È il terzo ruolo che la serie riconosce
  a chi parla col sistema, dopo *far uscire da un minimo sbagliato* (N§7) e
  *fissare il sistema di riferimento* (P§1): **proporre le dimensioni lungo
  cui non si è mai fermato niente.**

---

## 7. Dove questo può essere sbagliato

**L'ipotesi sull'intera distribuzione.** Il §2.1 è verificato per le parole. Che
costruzioni e fatti seguano la stessa legge l'ho assunto. Se la coda dei fatti
fosse molto più pesante, la casella 2 da sola sarebbe irraggiungibile per
quantità.

**La lettura dei numeri del §2.2.** Sono ordini di grandezza da fonti che non
concordano e che confrontano cose non omogenee. La conclusione — che il
conteggio fa quasi tutta la strada in bit e il continuo aggiunge poco in bit —
regge a queste incertezze; la cifra esatta no.

**La separazione fra «esatto» e «graduato» può non reggere.** Il §5 le tratta
come due competenze. È possibile che la comprensione esatta *dipenda* da
quella graduata più di quanto sembri: che leggere correttamente una frase
ambigua richieda sapere che cosa è plausibile, e che senza la quarta casella
anche la prima — la grammatica applicata a frasi vere — si rompa spesso. In
quel caso il profilo del §5 non è «esatto ma poco graduato»: è «fragile
ovunque la frase è ambigua», che è molto peggio. È l'obiezione più seria a
questo documento.

**La terza sorgente può non esistere in forma discreta.** Che un procedimento
che forma classi per distribuzione produca le dimensioni giuste per le
tendenze fini è un'ipotesi. I precedenti noti producono classi sensate e
grossolane.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che nei
modelli le capacità tardive dipendano da gradini *alti e stretti* e non da
tendenze — nel qual caso la quarta casella conta meno di quanto qui si dice, e
il profilo è più favorevole; che le tendenze della lingua **non** passino per
classi, cioè che non esista una scomposizione in dimensioni discrete che ne
catturi la gran parte — nel qual caso §4.1 cade; che il costo di scrivere uno
schema non scenda col crescere del reticolo, ma salga, perché trovare
l'antenato giusto costa più di quanto si risparmia.

---

## 8. Che cosa questo documento cambia nei precedenti

- **P§5.2 e P§7** («gradini troppo bassi»): l'altezza è due grandezze, alzata e
  larghezza; la difficoltà riguarda **una** casella, ciò che è basso e largo
  lungo dimensioni non proposte (§3.3).
- **P§5.1–5.2** (i sostegni vedono tutto, la struttura no): precisato. I
  sostegni vedono qualunque gradino *lungo una dimensione che esiste*; la
  struttura deve fornire la dimensione.
- **N§3** (la lunghezza come quantità unica): confermata come direzione,
  ridimensionata come guida. **Ordina per bit, non per importanza** (§2.3,
  §6).
- **N§5** (due sorgenti di mosse): ne serve una terza per le dimensioni che né
  arresto né ricorrenza propongono (§6).
- **C§4** («l'astrazione abbassa la soglia»): è ciò che rende accessibile la
  casella basso-e-largo, ed è il punto da cui dipende quanto (§4.1).
- **T§8, P§7** («corretto, spiegabile, rigido»): sostituito dal profilo del
  §5 — esatto e poco graduato — con la riserva del §7 che i due possano non
  essere separabili.
- **O§7** («la forma è quasi indifferente»): la risposta è una divisione. Per
  ciò che è alto, la forma articolata è un vantaggio; per ciò che è basso e
  largo lungo dimensioni non proposte, la forma conta poco e la dinamica
  molto.
- **Il ruolo dell'interlocutore**: se ne aggiunge un terzo (§6).
- **`interlocutore-di-frontiera.md`**, i residui dei giudizi graduati e della
  conoscenza tacita: la teoria li ritrova e ne dà la ragione (§5).

---

## 9. Dove è arrivata la serie

Vale la pena dirlo, perché questo documento chiude una linea.

Il punto esposto è stato inseguito per sette documenti, e ogni volta si è
ristretto: *il mezzo discreto raggiunge la soglia?* → *ha i legami per
somiglianza?* → *il formato lo consente?* → *l'illeggibilità è necessaria?* →
*i corrispondenti cooperano?* → *la dinamica scende nello stesso posto?* → *il
paesaggio ha appigli?* → *sono abbastanza alti?*

La risposta, a questo punto, non è un sì né un no. È una **divisione del
territorio**: per tre caselle su quattro non c'è un ostacolo di principio —
c'è materiale da avere e una dinamica da far girare. Per la quarta c'è una
ragione precisa per cui un sistema articolato è svantaggiato, due candidati
per ridurre lo svantaggio, e un dubbio serio sul fatto che la quarta sia
separabile dalle altre.

Oltre questo punto non credo si possa andare ragionando. Ciò che resta sono
domande sulla lingua — come sono distribuiti i suoi gradini, quanto le sue
tendenze passano per classi, quanto la lettura esatta dipende dal giudizio
graduato — e a quelle non risponde una teoria.

---

## 10. Fonti

Rilette in questa sessione:
- La legge di Zipf e la copertura: circa il 7% per la parola più frequente,
  135 parole per metà di un corpus di un milione, intorno all'80% con 2000.
  [en.wikipedia.org/wiki/Zipf's_law](https://en.wikipedia.org/wiki/Zipf%27s_law)
- I risultati su cento milioni di caratteri di testo: circa 1,27 bit per
  carattere per un compressore a mescolamento di contesti, 1,17–1,20 per un
  altro (le fonti discordano), 0,97–0,99 per i trasformatori; confronto non
  alla pari.
  [arxiv.org/abs/1911.05507](https://arxiv.org/pdf/1911.05507),
  [bellard.org/nncp](https://bellard.org/nncp/nncp_v2.1.pdf)

A memoria, non riverificate (per le prime due la ricerca non ha restituito
fonti): l'efficacia dei modelli a conteggio con moltissimo materiale; le
classi di parole ottenute raggruppando per distribuzione, e il loro confronto
con le rappresentazioni continue; l'andamento dell'errore durante
l'addestramento e l'ordine in cui compaiono le capacità; le stime
dell'entropia della lingua.

Dal progetto: `docs/plans/interlocutore-di-frontiera.md` (i residui R2 e R6:
giudizi graduati, conoscenza tacita).
