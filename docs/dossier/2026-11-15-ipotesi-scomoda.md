# L'ipotesi scomoda

> **Statuto.** Teoria, ottavo documento. Affronta l'ipotesi che il settimo
> ([`2026-11-15-illeggibilita-dei-pesi.md`](2026-11-15-illeggibilita-dei-pesi.md),
> «I») dichiarava di non saper confutare né rendere precisa (I§8.3): *che la
> non-articolazione sia un vantaggio solo, visto da quattro lati, e che
> ricostruirlo corrispondente per corrispondente produca un sistema che li ha
> tutti e in cui non cooperano.* Nessun codice, nessuna misura, nessun piano.
> «T» è la teoria dei flussi, «A» gli autoproblemi, «S»
> ancoraggio-accoppiamento-scala, «D» la soglia nel mezzo discreto, «C» la
> chiusura sotto astrazione, «F» il formato unico.
>
> **Che cosa questo documento fa.** Rende precisa l'ipotesi; la mette alla
> prova contro la riduzione che la serie ha raggiunto; trova che nella forma
> in cui era stata enunciata **cade**, e che ne sopravvive una **più dura**,
> che sposta il problema da dove la serie lo ha cercato per sei documenti.
>
> **Livelli.** §2 e §6 riportano risultati riletti in questa sessione. Il
> resto è argomento mio, e il §7 è un'autocritica dell'intera serie.

---

## 1. L'ipotesi, resa precisa

I§8.3 la enunciava per immagine. Va detta in modo che possa essere vera o
falsa. Contiene due affermazioni.

**(a) Unità.** In un mezzo non articolato la somiglianza, la gradualità, la
pertinenza e la sensibilità al contesto non sono quattro proprietà: sono
**un oggetto**, visto da quattro lati.

**(b) Non ricomponibilità.** Un sistema articolato che ottiene le quattro con
quattro meccanismi — un reticolo, un sostegno, un indice, una presunzione con
contrasti — ha **quattro oggetti**, che possono non accordarsi; e ciò che nel
mezzo non articolato è coerenza per costruzione qui diventa una condizione da
mantenere, che può non reggere.

Le due vanno esaminate separatamente, perché la prima può essere vera senza
che la seconda lo sia.

---

## 2. Che cosa è «un oggetto solo», nel continuo

L'affermazione (a) non è un'impressione. Per un mezzo addestrato per gradiente
esiste un risultato che le dà forma: in un regime limite (reti molto larghe)
l'evoluzione della funzione calcolata dalla rete durante l'addestramento
**è governata da un nucleo** — una funzione di due ingressi — definito
dall'architettura; e lo stesso nucleo governa i valori della rete sugli
ingressi fuori dall'insieme di addestramento, cioè la generalizzazione (Jacot,
Gabriel, Hongler 2018; riletto in questa sessione dai riassunti).

Due cautele, dalle stesse fonti. Che il valore del nucleo fra due ingressi
misuri *quanto imparare sull'uno sposti la risposta sull'altro* è
l'interpretazione corrente, non la formulazione degli autori. E il risultato
esatto vale al limite: a larghezza finita il nucleo cambia durante
l'addestramento, e c'è chi sostiene che il regime limite non spieghi il
successo delle reti profonde.

Con queste cautele, il risultato dice che cosa sia l'oggetto unico: **una
struttura di somiglianza fra ingressi che è, insieme e inseparabilmente,**

1. *la misura di quanto due casi sono vicini* (somiglianza);
2. *il canale lungo cui ciò che si impara su un caso passa agli altri*
   (generalizzazione);
3. *ciò che decide quale parte di ciò che si sa tocca un caso* (pertinenza);
4. *una grandezza continua* (gradualità).

Il punto non è che siano quattro cose buone. È che **la struttura in cui un
ingresso trova ciò che lo riguarda è la stessa lungo cui l'apprendimento si
propaga**. Uso e apprendimento non possono trovarsi in disaccordo su che cosa
sia simile a che cosa, perché non ci sono due nozioni di somiglianza. È questo
che «cooperano» voleva dire.

L'affermazione (a) è dunque vera, e ha un contenuto preciso.

---

## 3. La verifica: nella teoria ridotta c'è un oggetto solo?

L'affermazione (b) dice che nel sistema articolato gli oggetti sono quattro.
Questo va controllato contro la teoria *com'è dopo le riduzioni* (C§11, F§7),
non contro il modo in cui i documenti l'hanno costruita — un corrispondente
alla volta, nell'ordine in cui i problemi comparivano.

La teoria ridotta ha: schemi; due operazioni, specificare e generalizzare; un
sostegno su ogni occupazione; un criterio di permanenza. Le due operazioni
generano sugli schemi un **ordine**: uno schema sta sopra un altro quando è
più generale e lo copre. È il reticolo di C§2, visto sul formato (F§5).

Si prendano ora le quattro proprietà, e si chieda dove stanno.

**La somiglianza.** Due cose sono simili secondo dove si incontrano nel
reticolo (C§2.3). Sta nell'ordine.

**La pertinenza.** Quali schemi riguardano ciò che è ora nel campo? Tutti e
soli quelli che lo coprono: i suoi **antenati** nel reticolo. Non serve un
criterio di pertinenza distinto dall'ordine: essere pertinente a un caso *è*
stargli sopra. L'indice di I§4.2 non era un meccanismo in più: è un modo di
trovare gli antenati.

**La generalizzazione.** Quando un caso nuovo entra, che cosa tocca? Aggiunge
sostegno ai suoi antenati, e forma nuovi punti d'incontro con i casi vicini.
Ciò che si impara da un caso passa dunque **alle cose che condividono con esso
degli antenati** — cioè alle cose simili, nel senso appena detto. Il canale
dell'apprendimento è l'ordine.

**La gradualità.** È il sostegno sugli schemi (T§3.4, F§3, F5): sta sui nodi
dell'ordine.

**La sensibilità al contesto.** Lo specifico contrasta il generale (C§6.3): è
una proprietà dell'ordine.

**La corrispondenza parziale.** Un caso che *quasi* combacia con uno schema
non gli sta sotto. Ma i due hanno un antenato comune: lo schema con aperto il
luogo dove differiscono. La corrispondenza parziale è corrispondenza esatta
con una generalizzazione, e la sua misura è quanto si è dovuto aprire. Sta
nell'ordine.

Cinque proprietà, un posto. Nella teoria ridotta l'oggetto è **uno**:

> **il reticolo degli schemi con i loro sostegni.**

È il corrispondente discreto del nucleo del §2, e ha la proprietà che contava:
la struttura in cui un caso trova ciò che lo riguarda (gli antenati) è la
stessa lungo cui ciò che si impara si propaga (gli antenati). **Uso e
apprendimento non hanno due nozioni di somiglianza.**

### 3.1 Che cosa segue, e la condizione sotto cui vale

L'affermazione (b), così com'era enunciata, **cade**. Nella teoria ridotta i
quattro corrispondenti non sono quattro meccanismi: sono quattro letture di
una struttura. Erano parsi aggiunte perché sono stati trovati uno per volta.

Ma cade *a una condizione*, e la condizione è un vincolo vero. Vale solo se il
reticolo con i sostegni è **l'unica** struttura — se somiglianza, pertinenza,
propagazione e grado vengono *letti da essa* e non tenuti ciascuno in un
posto suo. Un sistema che realizza la somiglianza con una tabella, la
pertinenza con un indice costruito su altre chiavi, il grado con un contatore
a parte, e le eccezioni con una lista, ha di nuovo quattro oggetti: può avere
ciascuno giusto e l'insieme incoerente. La teoria ridotta non lo vieta
abbastanza chiaramente, e va detto:

> **Unicità della struttura.** Somiglianza, pertinenza, propagazione
> dell'apprendimento e grado non sono quattro funzioni da realizzare: sono
> quattro domande rivolte a un solo ordine. Qualunque seconda struttura che
> risponda a una di esse per conto proprio reintroduce l'ipotesi scomoda.

È, a guardarla, la stessa regola di P1 (mezzo unico) e di F§6 (formato unico),
un piano più su: **struttura unica**.

---

## 4. Che cosa sopravvive

Sarebbe comodo fermarsi qui. Ma il confronto col §2 mostra tre differenze che
la riduzione non tocca, e sono più serie della forma che l'ipotesi aveva.

### 4.1 Il nucleo si muove; il reticolo, come?

Nel continuo la struttura di somiglianza **non è data: è appresa**. A larghezza
finita cambia durante l'addestramento (§2), e cambia in una direzione precisa:
verso la struttura che *serve a prevedere*. Le cose diventano simili quando
trattarle come simili riduce l'errore. La somiglianza è plasmata dall'utilità.

Nel reticolo la somiglianza dipende da *quali posti contano* — quali cornici,
quali attributi. E quelli, nella teoria, vengono scelti per **frequenza**
(D§5.4) e trattenuti per **economia** (C§6.2). La frequenza non è l'utilità:
una distinzione rara può essere decisiva, una regolarità frequente può non
servire a niente. L'economia è più vicina all'utilità — ciò che accorcia
prevede — ma sceglie fra ciò che la frequenza ha già proposto.

Questa è la prima differenza che resta: **nel continuo ciò che conta come
simile è plasmato da ciò che serve; nel discreto è proposto da ciò che
ricorre.** Che i due coincidano abbastanza spesso è un'ipotesi sul linguaggio,
non una proprietà della teoria.

### 4.2 Un solo segnale attraversa tutti i piani

Nel continuo un errore all'uscita corregge **tutto ciò che vi ha contribuito, a
ogni piano, nello stesso passo** e in proporzione al contributo. I piani bassi
vengono modellati da ciò che serve ai piani alti. È ciò che T§7.1 chiamava
«merito lungo il percorso», e che la serie ha poi lasciato da parte.

Nella teoria, i piani nascono dal basso: le classi dalle parole, le cornici
dalle classi (C§4). Che cosa garantisce che le classi formate al piano basso
siano quelle che servono al piano alto?

La teoria ha due risposte, ed entrambe sono incomplete.

*L'economia è globale per definizione.* Si tiene ciò che accorcia la
descrizione **di tutto** (C§6.2): una classe bassa che rende più brevi le
cornici alte è premiata per questo. Ma una definizione globale non è una
procedura globale: trovare l'insieme di astrazioni che accorcia di più il
tutto è una ricerca combinatoria, e C§9 la dichiarava miope.

*La traccia dà il percorso.* Qui il sistema articolato ha qualcosa che il
continuo non ha. Poiché ogni assestamento ricorda i propri sostegni (D§6.2),
un fallimento in alto si può **far risalire** a ciò su cui poggiava. È
l'assegnazione del merito in forma discreta, ed esiste *perché* il sistema è
tracciabile (I§1, L4). Ma il percorso non basta: fra dieci sostegni, quale
era quello sbagliato? Il gradiente non sceglie — corregge tutti un poco. Il
corrispondente discreto è indebolire un poco il sostegno di tutti: possibile,
perché il sostegno è graduato. Che questo converga come converge il gradiente,
non lo so.

Questa è la seconda differenza: **la coerenza fra i piani.** Non è un quinto
corrispondente da trovare. È la domanda se un sistema che sale per piani
arrivi allo stesso punto di uno in cui tutti i piani si aggiustano insieme.

### 4.3 Discesa contro ricerca

La terza differenza sta sotto le prime due. Imparare, nel continuo, è
**scendere**: piccoli passi, ciascuno indicato dal segnale, in uno spazio in
cui dal punto dove si è si arriva quasi sempre a un punto migliore. Imparare
in uno spazio di ipotesi discrete è, in generale, **cercare**: ci sono molte
mosse, nessuna è indicata, e ci si può fermare in un punto da cui ogni mossa
peggiora.

Il reticolo attenua il problema — specificare e generalizzare sono passi
piccoli, e danno allo spazio una vicinanza — ma non lo toglie.

---

## 5. Una risorsa che non si era vista: gran parte della costruzione non è una ricerca

Il §4.3 sembra una condanna. Va guardato meglio, perché la teoria contiene
qualcosa che lo ridimensiona, e che nessuno dei documenti precedenti ha messo
in luce.

Il reticolo dei concetti **non si cerca: si calcola** (C§2.1). Data la tabella
di chi è comparso dove, il reticolo è determinato; non c'è niente da scegliere
e nessun punto in cui fermarsi male. Il sostegno è un **conteggio**: si
accumula, e l'ordine in cui i casi arrivano non lo cambia. Le cornici
frequenti si ottengono per **estensione monotona** (D§5.4): si parte dalle
piccole, si tengono quelle che ricorrono abbastanza, si estendono solo quelle
— anche questo è determinato dalla soglia e dai dati.

Dunque la parte centrale della costruzione — *quali schemi esistono, come sono
ordinati, quanto sono sostenuti* — **non è un'ottimizzazione**. È una funzione
di ciò che si è visto. Non ha minimi locali perché non ha un paesaggio: ha un
risultato.

La differenza del §4.3 riguarda allora una parte più piccola di quanto
sembrasse. La ricerca resta in due punti soli:

- **quali schemi tenere**, dato che tenerli tutti è impossibile (C§6): è qui
  che entra l'economia, ed è una scelta;
- **come leggere un caso**, cioè quale fra le analisi possibili di una frase:
  ma questa è la ricerca *nell'uso*, e anche un LLM la fa — è l'assestarsi di
  T§3.7.

Tutto il resto è accumulo. E l'accumulo ha le stesse garanzie del gradiente —
anzi di più: con abbastanza casi il conteggio converge, qualunque sia
l'ordine.

Il prezzo è quello del §4.1, e adesso si vede perché. **Ciò che si ottiene
senza cercare è ciò che ricorre; ciò che serve senza ricorrere va cercato.**
La teoria sostituisce una discesa guidata dall'utilità con un'enumerazione
guidata dalla frequenza, e paga la differenza fra le due.

---

## 6. I precedenti, onestamente

L'apprendere su un reticolo, con le due operazioni, è stato tentato. Va
guardato senza indulgenza.

*Riletto in questa sessione.* Gli **spazi delle versioni**: si tiene l'insieme
delle ipotesi coerenti con gli esempi, rappresentato dai suoi due confini — le
più generali e le più specifiche — e ogni esempio li avvicina. Tre limiti noti:
sono vincolati a considerare solo ipotesi *strettamente coerenti* con i dati,
e quindi non reggono il rumore; se i confini si incrociano lo spazio
**collassa**, e non resta nessuna ipotesi; e lo spazio occupato dai confini
può essere esponenziale (Mitchell; le fonti secondarie concordano).

*A memoria, non riverificato* (la ricerca non ha restituito fonti): la
programmazione logica induttiva, che cerca nel reticolo delle clausole con
operatori di raffinamento, e in cui inventare un predicato nuovo — la
chiusura di C§3 — è rimasto il problema difficile; i sistemi a classificatori,
con regole dotate di forza e un merito distribuito all'indietro lungo la
catena che ha portato al risultato; la contrapposizione, nell'elaborazione del
linguaggio, fra catene di stadi ottimizzati separatamente e sistemi addestrati
da un capo all'altro, risolta a favore dei secondi; l'addestramento strato per
strato, che funzionò e fu poi superato dall'addestramento congiunto.

Che cosa ha la teoria che questi non avevano? Contro i tre limiti degli spazi
delle versioni: il **sostegno graduato e ritirabile** al posto della coerenza
stretta (regge il rumore, non collassa: indebolisce); l'**economia** al posto
del tenere tutto. Sono risposte pertinenti a difetti reali.

Che cosa *non* cambia? Il §4.2. Ogni precedente che ha costruito i piani dal
basso è stato superato da un sistema in cui i piani si aggiustano insieme.
Non è una dimostrazione. È una regolarità, e va chiamata col suo nome: **è
sfavorevole.**

---

## 7. Dove si è spostata l'ipotesi — e un'autocritica della serie

Raccogliendo. L'ipotesi scomoda diceva: *i corrispondenti non cooperano*. Il
§3 mostra che, nella teoria ridotta, cooperano perché sono uno. Ciò che
sopravvive non riguarda più **che forma ha ciò che si sa**: riguarda **come ci
si arriva**.

Detta senza riguardi:

> Può darsi che ciò che gli LLM hanno risolto non sia la forma della
> comprensione ma **il modo di arrivarci** — un apprendimento in cui ciò che
> conta come simile è plasmato da ciò che serve, e in cui un solo segnale
> aggiusta tutti i piani insieme. E può darsi che, risolto quello, la forma
> sia quasi indifferente.

Questa è l'ipotesi scomoda nella sua forma vera, ed è più scomoda della
precedente, per una ragione che riguarda questi documenti.

Si rilegga la serie. Il primo testo (T) dedicava una sezione alla costruzione
dei circuiti (T§7) e sei alla forma del mezzo. Il secondo (A) poneva al centro
esattamente la costruzione: *un autoproblema si risolve solo per
approssimazioni, e ciò che conta sono le condizioni sotto cui l'iterazione
converge.* Dopo di che, cinque documenti di seguito — la soglia, la chiusura,
il formato, l'illeggibilità, e in parte l'accoppiamento — hanno lavorato sulla
**forma del punto fisso**: di che cosa è fatta la conoscenza, in che formato,
con che ordine. Sull'**iterazione** — quanto si muove a ogni passo, in che
direzione, che cosa garantisce che i passi si accordino fra i piani — la
serie ha detto poco, e sempre di passaggio.

È una deriva riconoscibile, ed è la stessa che F. aveva indicato all'inizio
nel codice: lavorare su ciò che si sa descrivere invece che su ciò che è
difficile. Una forma si descrive; una dinamica no, o molto meno. E così la
teoria ha oggi un resoconto **buono dello stato a cui si arriva** e uno
**debole di come ci si arriva** — che per un autoproblema è l'ordine sbagliato
delle priorità, perché in un autoproblema *il come è il problema*.

### 7.1 Che cosa resta in piedi

Non tutto va rimesso in discussione. Tre cose reggono.

**La forma non è indifferente a un sistema che non ha il gradiente.** Per un
LLM può esserlo, perché la dinamica fa il lavoro qualunque forma le si dia
entro certi limiti. Per un sistema che deve accumulare e scegliere, la forma
decide *che cosa è accumulabile*: il §5 esiste solo perché la conoscenza è in
schemi ordinati. La forma non sostituisce la dinamica; è ciò che rende
possibile una dinamica senza gradiente.

**Il §5 è un risultato.** Che gran parte della costruzione sia calcolo e
conteggio, e non ricerca, non dipende da nessuna ipotesi sul linguaggio.

**Il §3 è un risultato.** L'unicità della struttura è una condizione netta, e
dice che cosa non fare.

### 7.2 La biforcazione

Da qui le strade sono due, e la teoria non ha argomenti per scegliere.

**Prima strada: trovare una dinamica discreta con le due proprietà.** Che ciò
che conta come simile sia plasmato dall'utilità, e che i piani si aggiustino
insieme. I materiali ci sono — l'economia come criterio globale, la traccia
come percorso del merito, il sostegno graduato come ciò che si può correggere
un poco. Manca sapere se, messi insieme, facciano ciò che fa il gradiente.

**Seconda strada: accettare che la dinamica sia quella degli LLM, e chiedere
alla forma un altro compito.** Non costruire la comprensione, ma **renderla
articolata dopo**: prendere una competenza nata non articolata e darle una
sorgente (I§7). I§2.1 dice che non c'è un'articolazione canonica; ma una
legge come *nessuna disposizione orfana* non ne richiede una canonica — ne
richiede una *sufficiente*, che il sistema sappia ritirare e rifare. Su questa
strada parrot0 non sarebbe un'alternativa a un LLM: sarebbe ciò che a un LLM
manca.

Le due non si escludono per sempre, ma chiedono lavori diversi, e la serie ha
finora scritto come se esistesse solo la prima.

---

## 8. Che cosa deciderebbe

In termini di concetti, non di misure.

A favore della prima strada: che si trovi una regolarità per cui, nel
linguaggio, *ciò che ricorre* e *ciò che serve* coincidono quasi sempre —
allora il §4.1 è piccolo, e l'accumulo basta; che il merito distribuito lungo
la traccia, con sostegni graduati, abbia una proprietà di convergenza
dimostrabile.

A favore della seconda: che le competenze acquisite tardi dai modelli
dipendano da distinzioni rare e decisive, che nessuna soglia di frequenza
farebbe emergere; che la coerenza fra i piani risulti, in ogni sistema che la
ottiene, da un aggiustamento congiunto e mai da una salita.

Contro entrambe, e contro la teoria: che la comprensione dipenda da una
proprietà del continuo che non è né la somiglianza né la dinamica — qualcosa
che questa serie non ha ancora nominato.

---

## 9. Che cosa questo documento cambia nei precedenti

- **I§8.3**: l'ipotesi nella forma «i corrispondenti non cooperano» è
  confutata *per la teoria ridotta*, alla condizione di **unicità della
  struttura** (§3.1). Ne sopravvive una più dura, sulla dinamica (§7).
- **I§4.2** (la pertinenza come costo di un indice): la pertinenza non è un
  meccanismo, è l'essere antenato (§3). Resta il costo di trovare gli
  antenati.
- **C§11, F§7** (la riduzione): va aggiunta l'unicità della struttura, senza
  la quale la riduzione è nominale.
- **D§5.4** (le cornici per frequenza) e **C§6.2** (l'economia): insieme non
  equivalgono all'utilità; lo scarto fra *ciò che ricorre* e *ciò che serve* è
  un debito dichiarato (§4.1).
- **T§7.1** («merito lungo il percorso»): era la cosa giusta, enunciata e poi
  lasciata. Il §4.2 la riprende: la traccia dà il percorso, non la
  ripartizione.
- **C§4** («la torre si arrampica da sola»): vero per l'accumulo; non dice
  niente sul fatto che i piani bassi siano quelli che servono agli alti
  (§4.2).
- **A§2** (le condizioni di risolvibilità): erano condizioni sul *seme* e sul
  *residuo*. Ne manca una sulla **direzione** del passo: che ogni
  approssimazione si muova verso ciò che serve, e non solo verso ciò che
  ricorre.
- **L'intera serie** va letta sapendo che ha sviluppato la forma molto più
  della dinamica (§7).

---

## 10. Fonti

Rilette in questa sessione, dai riassunti:
- Jacot, Gabriel, Hongler, *Neural Tangent Kernel: Convergence and
  Generalization in Neural Networks*, NeurIPS 2018 — con le due cautele (il
  risultato esatto vale al limite; la lettura «imparare su un caso sposta
  l'altro» è un'interpretazione).
  [arxiv.org/abs/1806.07572](https://arxiv.org/abs/1806.07572)
- Mitchell sugli spazi delle versioni e l'eliminazione dei candidati; i limiti
  (coerenza stretta, collasso, confini esponenziali), da fonti secondarie.
  [Hirsh, Theoretical Underpinnings of Version Spaces](https://ijcai.org/proceedings/1991/97)

A memoria, non riverificate (la ricerca non ha restituito fonti): la
programmazione logica induttiva, gli operatori di raffinamento, l'invenzione
di predicati; i sistemi a classificatori e la ripartizione del merito lungo la
catena; le catene di stadi contro l'addestramento da un capo all'altro;
l'addestramento strato per strato; la somiglianza come condivisione di tratti
contro la somiglianza come distanza.
