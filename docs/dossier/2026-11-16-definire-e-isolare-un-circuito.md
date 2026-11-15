# Definire e isolare un circuito cognitivo

> **Statuto.** Teoria, diciottesimo documento. Nasce da un materiale che F. ha
> portato (16 novembre 2026): una rassegna, scritta con un altro assistente,
> dei lavori in cui dentro un trasformatore è stato identificato un algoritmo
> e si è mostrato che intervenire sulle sue componenti cambia causalmente il
> risultato. F.: *«qui c'è del materiale importante per la definizione e
> l'isolamento dei circuiti cognitivi»*. Nessun codice, nessuna misura, nessun
> piano. «T» è la teoria dei flussi, «S» l'accoppiamento, «M» l'inferenza
> macroscopica, «K» il circuito dinamico, «P» il paesaggio, «G» l'altezza dei
> gradini, «R» l'apprendimento come lettura, «Z» gli schemi di formazione.
>
> **Che cosa questo documento fa.** La serie ha usato la parola «circuito» per
> diciassette documenti senza dire quando una cosa *è* un circuito e come lo si
> stabilisce. Il materiale di F. dà ciò che mancava: **un criterio** e **un
> metodo**. Qui li si prende, li si mette nei termini della teoria, e si
> controlla la teoria contro di essi — trovando due conferme forti, una
> correzione, e una definizione.
>
> **Sul materiale.** È una sintesi di seconda mano, con rimandi alle fonti. Ho
> riletto in questa sessione ciò che uso di due dei cinque lavori (§2.2, §2.5);
> un terzo e parte di un quarto li avevo riletti nei giorni scorsi (§2.3,
> §2.6); il resto lo riporto dal materiale e lo segno. La rassegna contiene
> anche la proposta di un esperimento: la tratto al §8 come parte del
> materiale, non come un compito.

---

## 1. Che cosa mancava

In M§1 si era detto che in un LLM «non c'è un pezzo che sia la regola», e in
K§1 che il circuito è *l'istanza* che si costruisce per ogni ingresso. Ma la
teoria non diceva che cosa autorizzi a dire: *questo insieme di componenti è
il circuito di questo comportamento*. Senza un criterio, «circuito» è una
parola che si può appoggiare a qualunque descrizione plausibile — e la serie
ha già osservato che la descrizione plausibile è esattamente ciò che un
modello produce quando gli si chiede come ha fatto (T§2, fatto 6).

Il materiale di F. risponde con una scala e con tre requisiti.

---

## 2. Che cosa stabiliscono i cinque lavori

### 2.1 La scala dell'evidenza

Il materiale distingue quattro gradini, e la distinzione va adottata così
com'è, perché è la cosa più utile che contiene.

| gradino | che cosa si ha | che cosa dimostra |
|---|---|---|
| 1 | la risposta è corretta | il modello sa produrre l'uscita |
| 2 | un'informazione si può decodificare dagli stati interni | il modello *rappresenta* quella proprietà |
| 3 | intervenire su quella rappresentazione cambia il comportamento | la proprietà *contribuisce* al calcolo |
| 4 | un circuito è ricostruito e validato | si conosce una procedura interna che spiega una parte del calcolo |

Fra il secondo e il terzo c'è il salto che conta. Una sonda che legge una
rappresentazione non mostra che il modello la usi: mostra che c'è. Solo
l'intervento — cambio la rappresentazione, e il comportamento cambia nella
direzione prevista — la rende causa.

### 2.2 Un circuito per scegliere a chi (riletto in questa sessione)

Davanti a «*Quando Giovanni e Maria andarono al negozio, Giovanni diede una
bottiglia a…*» un piccolo modello completa con *Maria*. È stato ricostruito il
circuito che lo fa: **ventisei teste di attenzione in sette classi** (Wang et
al. 2022). Fra le classi:

- teste che rilevano il **nome ripetuto**;
- teste di **inibizione del soggetto**: sopprimono il nome che ha già un
  ruolo nella frase, così che non venga scelto;
- teste che **spostano il nome** rimasto verso l'uscita;
- teste che spostano il nome **in negativo**, contro la risposta giusta;
- teste **di riserva**: normalmente non fanno quel lavoro, ma se si tolgono le
  teste principali «si svegliano» e lo prendono in carico.

### 2.3 Un algoritmo ricostruito per intero (riletto nei giorni scorsi, M§2.2)

Una rete piccola addestrata sull'addizione modulare impara una procedura che
si può scrivere: rappresenta i numeri come fasi, e somma componendo rotazioni.
E la sua formazione attraversa tre fasi continue — memorizzazione, formazione
del circuito, pulizia (Nanda et al. 2023).

### 2.4 Uno stato del mondo che nessuno ha fornito (dal materiale; non riverificato)

Un modello addestrato solo su sequenze di mosse di un gioco da tavolo sviluppa
una rappresentazione interna dello **stato della scacchiera**. Non gli è stata
data; non è nell'ingresso. E modificandola, le mosse previste cambiano in modo
coerente con la scacchiera modificata — è il terzo gradino, non il secondo (Li
et al. 2023).

### 2.5 Un algoritmo comune a molti modelli (riletto in questa sessione)

Quarantaquattro modelli addestrati su addizione, sottrazione o entrambe — fra
cinque e quindici cifre, con pochissime teste e strati — **convergono su un
algoritmo logico comune**, con circuiti di riporto a cascata, e accuratezza
quasi perfetta nell'addizione (Quirke, Neo, Barez 2024; la versione più
recente del lavoro ha altro titolo e quarantanove modelli).

### 2.6 Due vie per una somma, e un racconto che non corrisponde (riletto nei giorni scorsi, T§2)

In un modello grande, sommando due numeri di due cifre, una via stima la
grandezza e un'altra determina la cifra finale. Interrogato su come ha fatto,
il modello descrive il procedimento scolastico col riporto.

### 2.7 I limiti che il materiale stesso dichiara

Vanno tenuti davanti. I circuiti del quarto gradino riguardano **compiti
circoscritti e modelli piccoli**. Per i modelli grandi e generali non si
possiede una ricostruzione dei meccanismi del ragionamento: le analisi ne
catturano una frazione, e alcuni circuiti interpretati possono risentire degli
strumenti usati per trovarli.

---

## 3. Il metodo

Il materiale descrive il procedimento con cui si passa dal secondo gradino al
terzo, e vale la pena dirlo nei suoi termini essenziali perché è **lo stesso
gesto** che la serie ha incontrato più volte sotto altri nomi.

Si prendono due ingressi che differiscono **in un punto solo** e danno
risposte diverse — una coppia minima. Si esegue il secondo, ma in un punto
interno si sostituisce ciò che c'era con ciò che c'era, nello stesso punto,
durante l'esecuzione del primo. Se la risposta si sposta verso quella del
primo, quel punto porta ciò che distingue i due casi.

Tre cose di questo metodo coincidono con ciò che la teoria aveva raggiunto per
altra via.

**È la coppia minima.** A§5.8 diceva che la lezione per contrasto — due frasi
uguali tranne un punto — è ciò che seleziona fra letture coerenti. E§5 che
un'ambiguità «propone la propria dimensione». Il metodo è la stessa cosa usata
per *trovare* invece che per *insegnare*: due casi che differiscono in un
punto dicono lungo che cosa guardare.

**È l'ablazione, resa più fine.** N§4 definiva il merito di una voce come ciò
che cambia togliendola. Sostituire invece di togliere è meglio: non rompe il
resto, e isola *che cosa* la voce portava.

**Non basta una volta.** Il materiale lo dice con precisione: una sostituzione
può aver trasferito molte altre informazioni insieme; servono controlli,
interventi più selettivi, ripetizioni su molti casi. È la ragione per cui il
merito va mediato (P§6.2).

---

## 4. Due conferme

### 4.1 L'algebra della teoria, trovata in un circuito vero

T§3 affermava che ogni competenza è composizione di poche operazioni:
*arricchire* un luogo, *instradare* da un luogo a un altro, *contrastare*, e
leggere l'uscita. Era un'astrazione dai fatti noti. Il circuito del §2.2
permette un controllo che la serie non aveva ancora fatto: **prendere un
circuito ricostruito pezzo per pezzo e vedere se le sue classi sono quelle
operazioni**.

| classe di teste nel circuito | nella teoria |
|---|---|
| rilevano il nome ripetuto | arricchimento: il luogo riceve «questa cosa è già comparsa» |
| inibiscono il soggetto | contrasto (P4): ciò che ha già un ruolo è tolto dai candidati |
| spostano il nome rimasto verso l'uscita | instradamento verso il luogo aperto |
| spostano in negativo | contrasto sull'uscita |
| di riserva | sostituti (P§3) |

Tutte e sette le classi sono istanze delle operazioni della teoria, e non ne
compare una che non lo sia. Un caso non è una legge. Ma è un caso in cui
l'algebra avrebbe potuto essere smentita — bastava una classe di componenti
che facesse qualcosa di non riconducibile — e non lo è stata.

### 4.2 L'esclusione è un circuito

La seconda conferma è più specifica, e riguarda il documento sull'accoppiamento.

S§2.2 dava le quattro mosse del circuito di accoppiamento; la terza era
l'**esclusione**: *ciò che è già abbinato viene tolto dalle altre
candidature* — se una cosa ha già un nome, la parola nuova non è il suo nome.
Era motivata dall'apprendimento delle parole nei bambini, e S§3 notava che i
modelli associativi la riproducono senza un principio dedicato.

Il circuito del §2.2 **è l'esclusione**. Due nomi; un luogo aperto, il
destinatario; uno dei due nomi occupa già un altro posto nella frase, il
soggetto. Che cosa fa il circuito? Rileva che quel nome è già impegnato, lo
toglie dai candidati, e ciò che resta va al luogo aperto. Non sceglie *Maria*:
**esclude Giovanni**.

La mossa che S postulava come elemento del circuito di base è dunque stata
trovata, come circuito, dentro un modello, e validata con interventi. E la
forma è proprio quella: non un'attrazione verso il giusto, ma un contrasto sul
già assegnato.

---

## 5. Una correzione, e ciò che i lavori aggiungono

### 5.1 Chi compensa non si vede togliendo uno

N§8 segnalava un pericolo senza soluzione: se molti contribuiscono poco,
togliere uno non cambia quasi niente, perché gli altri compensano. P§6.2 lo
riconduceva ai sostituti e proponeva il merito mediato sugli ordini.

Le teste di riserva del §2.2 mostrano che il fenomeno è **più forte** di come
era stato descritto. Non è che gli altri *facevano già* lo stesso lavoro: è
che ci sono componenti che **non lo fanno** finché le principali ci sono, e
**cominciano a farlo** quando vengono tolte. Il circuito si riorganizza sotto
l'intervento.

Questo corregge P§6.2 in un punto. Mediare il contributo sugli ordini
presuppone che il contributo di una voce sia una grandezza fissa da stimare.
Qui dipende da *che cosa manca*: è un contributo condizionato. La conseguenza
va oltre il calcolo del merito:

> **Un circuito non è l'insieme delle componenti che lavorano. È l'insieme di
> quelle che lavorerebbero.** Ciò che si isola intervenendo dipende
> dall'intervento.

È il lato sperimentale di K§1: i pesi sono un generatore, e l'istanza che ne
esce dipende da ciò che c'è nel campo — compreso ciò che l'esperimento vi ha
tolto.

### 5.2 I luoghi non sono solo ciò che è stato detto

T§3.2 definiva un luogo come «un'occorrenza di qualcosa nel discorso». Il §2.4
mostra che è troppo stretto. Le caselle di una scacchiera non sono occorrenze:
nessuno le ha nominate. Eppure il modello costruisce un posto per ciascuna, vi
tiene uno stato, e lo usa.

Vanno dunque ammessi **luoghi derivati**: posti per cose di cui si parla, non
solo per le parole con cui se ne parla. È ciò che il corpus dei piani chiamava
il passaggio «da parola a stato», e che la teoria dei flussi non aveva
raccolto. E dice dove sta il significato di M§5 — l'inferenza a livello del
testo è chiusa solo in parte: fra una mossa e la successiva il modello non
porta solo parole, porta lo stato.

### 5.3 Lo stesso circuito in molte reti

Il §2.5 porta un fatto che pesa su P§1. Lì si diceva che «lo stesso posto» va
inteso come equivalenza di funzione, perché reti diverse hanno strutture
diverse. Quarantaquattro modelli addestrati separatamente convergono invece
su **un algoritmo comune**.

Non contraddice P§1: i pesi restano diversi. Ma dice che, almeno per compiti
netti, la convergenza non è solo di funzione — è **di algoritmo**. Fra
l'identità dei pesi (che non c'è) e l'equivalenza del comportamento (che c'è)
esiste un livello intermedio, quello della procedura, e a quel livello reti
diverse arrivano nello stesso posto. È il livello a cui un circuito *può
essere definito*, ed è il §6.

È anche il sostegno più diretto che la serie abbia trovato per M§6: se i
quanti stanno nei dati, ci si aspetta che chi impara dagli stessi dati trovi
gli stessi quanti.

---

## 6. La definizione

Con la scala del §2.1 e ciò che i lavori chiedono per dire «circuito», la
teoria può darsi la definizione che le mancava.

> Un **circuito cognitivo** è una descrizione, a un livello aggregato, di come
> un sistema produce un comportamento su una **classe** di ingressi, tale che:
>
> 1. *(fedeltà)* le componenti nominate, da sole, riproducono il
>    comportamento;
> 2. *(completezza)* non c'è, fuori da esse, niente che vi contribuisca;
> 3. *(minimalità)* ciascuna è necessaria: tolta, il comportamento cambia;
> 4. *(portata)* è detto su quale classe di ingressi vale, e fuori da quella
>    non si afferma niente;
> 5. *(specie)* è enunciata su specie di elementi, non su elementi.

I primi tre sono i criteri con cui il circuito del §2.2 è stato validato
(così li riporta il materiale; non li ho riletti sulla fonte). Gli ultimi due
li aggiunge la teoria.

**La portata** è M§5: un circuito è una teoria efficace, e una teoria efficace
senza il suo regime di validità è un'affermazione falsa.

**La specie** è ciò che distingue un circuito da una scorciatoia (T§1.1). Una
tabella che a questa frase fa corrispondere *Maria* soddisfa fedeltà,
completezza e minimalità sulla classe di una frase sola. È un circuito solo
ciò che dice *il nome che non ha ancora un ruolo*.

Tre osservazioni sulla definizione.

**La completezza è in tensione con §5.1.** Se esistono componenti che
lavorerebbero solo in assenza di altre, «non c'è niente fuori che contribuisca»
dipende da che cosa si è tolto. La completezza va intesa *sotto intervento*:
il circuito comprende anche ciò che subentrerebbe.

**La fedeltà è la chiusura.** È M§2.3 con un altro nome: un livello è chiuso
quando le sue variabili bastano a prevedere e a intervenire. Un circuito
fedele è un livello chiuso, su quella classe.

**La minimalità era già del progetto.** `docs/autocorrezione.md` definisce una
riparazione promuovibile come un insieme minimo di anomalie tale che,
togliendone una qualunque, l'obbligo del turno non si chiude più. È la
minimalità, enunciata per le riparazioni due mesi prima di questo documento.

---

## 7. Isolare un circuito in un sistema articolato

Tutto il metodo del §3 è nato per sistemi in cui niente è leggibile: si
interviene perché non si può guardare. In un sistema articolato si può
guardare. Che cosa resta del metodo?

**Resta tutto, e costa meno.** Una coppia minima sono due turni che
differiscono per una parola. Togliere una componente è ritirare uno schema.
Sostituire è rileggere il turno con un riempitivo cambiato. E la traccia dice
*prima* dell'intervento quali schemi hanno preso parte. È ciò che I§1 chiamava
tracciabilità nell'uso.

**Ma la traccia non è il circuito**, e il §5.1 dice perché. La traccia di un
turno elenca ciò che ha lavorato *in quel turno*: è un'istanza (K§1). Un
circuito è enunciato su una classe, e comprende ciò che lavorerebbe. Fra la
traccia e il circuito c'è la stessa distanza che c'è fra una lettura e uno
schema — e la si copre nello stesso modo: mettendo insieme molte tracce e
generalizzando ciò che hanno in comune (R§2, il secondo piano).

Ne segue una cosa che riguarda il progetto. La traccia di un turno è sempre
stata usata come strumento **per chi sviluppa**: per capire perché un turno è
andato com'è andato. Letta con la definizione del §6, è **la materia prima con
cui un sistema potrebbe isolare i propri circuiti**. Le tracce sono gli episodi
del secondo piano visti dal lato del come; i circuiti sono ciò che il secondo
piano ne ricava.

E c'è un quinto criterio che un sistema articolato può soddisfare e un LLM no:
il circuito isolato può essere **detto al sistema stesso**, e il sistema può
confrontarlo con ciò che fa. In un LLM chi isola il circuito e chi lo possiede
sono due.

---

## 8. Sull'esperimento che il materiale propone

Il materiale si chiude proponendo un esperimento: prendere una rete aritmetica
per cui esista già una spiegazione pubblicata, seguire il percorso da un
ingresso alla risposta, cambiare un operando, e cercare **la prima differenza
interna che determina causalmente il cambio di risposta**.

Lo registro come parte del materiale. Non l'ho eseguito, e non rientra in ciò
che F. ha chiesto alla serie — teoria, non codice. Due osservazioni, però,
perché riguardano la teoria.

*È l'esperimento giusto per ciò che vuole mostrare.* «La prima differenza
causalmente determinante fra due casi che differiscono in un punto» è la
definizione operativa di ciò che, in questa serie, si è chiamato di volta in
volta bivio, residuo con una forma, dimensione proposta.

*Ha un gemello che non richiede una rete.* La stessa domanda — *qual è la
prima cosa che deve essere diversa perché la risposta cambi?* — si può porre a
un sistema articolato su due suoi turni. Lì la risposta non va cercata con
interventi alla cieca: sta nel confronto di due tracce. Che un sistema sappia
**dare da sé quella risposta su di sé** è una formulazione molto precisa di
ciò che il primo dossier chiamava accorgersi di dove ci si è fermati.

---

## 9. Dove le tre ipotesi del materiale incontrano la serie

Il materiale distingue tre ipotesi su che cosa faccia un LLM, e conviene
metterle accanto ai termini di questa serie, perché coincidono quasi
esattamente.

| nel materiale | nella serie | stato dell'evidenza |
|---|---|---|
| **A** — imitazione superficiale: correlazioni fra sequenze | la scorciatoia (T§1.1) | c'è, e convive con il resto (T§2, fatto 5) |
| **B** — simulazione computazionale: circuiti che approssimano le operazioni che hanno generato le tracce | i quanti che stanno nei dati (M§6); il circuito come teoria efficace (M§5) | quarto gradino, per compiti circoscritti |
| **C** — composizione dinamica di procedure, anche con passi intermedi e rientro | il circuito dinamico (K); il rientro (T§3.5) | suggerita, non dimostrata in generale |

Il giudizio del materiale su C — *non dimostrata in modo generale e
affidabile* — è lo stesso a cui K§8 arrivava dall'interno della teoria:
attribuire ai modelli una capacità generale di comporre sul mai visto è più di
quanto si sappia. Due percorsi indipendenti, la stessa cautela.

E la frase con cui il materiale chiude il punto — *non dobbiamo identificare
il ragionamento con la sua verbalizzazione* — è T§5: la spiegazione non è la
traccia.

---

## 10. Dove questo può essere sbagliato

**La corrispondenza del §4.1 può essere troppo facile.** «Arricchire,
instradare, contrastare» sono categorie larghe. Che sette classi di teste vi
rientrino può dire che l'algebra è giusta, o che è abbastanza generica da
accogliere qualunque cosa. Sarebbe una conferma vera solo se la teoria
avesse *previsto* quali classi trovare; le ha riconosciute a cose fatte.

**I casi sono tutti del lato facile.** Nomi da scegliere, cifre da sommare,
mosse da prevedere: compiti netti, in cui la risposta è una. È ciò che G
chiamava gradini alti. Dei gradini bassi e larghi — il giudizio su ciò che è
tipico — nessuno dei cinque lavori isola un circuito, e può darsi che lì non
ce ne sia uno da isolare.

**La definizione può non avere istanze nei modelli grandi.** Fedeltà,
completezza e minimalità insieme sono state raggiunte in reti piccole. Se nei
modelli grandi ogni circuito ha riserve, e le riserve ne hanno altre, la
completezza non si chiude mai e la definizione descrive un limite, non un
oggetto.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che in un
circuito ricostruito compaia una classe di componenti che non è né
arricchimento, né instradamento, né contrasto; che reti addestrate sullo
stesso compito netto arrivino ad algoritmi *diversi* — allora il §5.3 è un
fatto dell'aritmetica e non dei dati; che in un sistema articolato due tracce
di turni che differiscono per una parola differiscano in così tanti punti che
«la prima differenza» non sia individuabile.

---

## 11. Che cosa questo documento cambia nei precedenti

- **La serie intera**: «circuito» ha ora una definizione (§6) e una scala
  dell'evidenza (§2.1). Le affermazioni di T§2 vanno lette sapendo a quale
  gradino stanno: quarto per compiti circoscritti in reti piccole; «prove di
  esistenza» per i modelli grandi.
- **T§3, T§4** (le operazioni): confermate su un circuito ricostruito, con la
  riserva del §10 (§4.1).
- **S§2.2** (l'esclusione come mossa dell'accoppiamento): trovata come
  circuito in un modello (§4.2). È la conferma più specifica che la serie
  abbia.
- **N§4, N§8, P§6.2** (il merito): il contributo di una voce è condizionato a
  ciò che manca; un circuito comprende ciò che subentrerebbe (§5.1).
- **T§3.2** (il luogo come occorrenza nel discorso): esteso ai **luoghi
  derivati** — posti per ciò di cui si parla (§5.2).
- **P§1** («lo stesso posto» come equivalenza di funzione): fra pesi e
  comportamento c'è il livello della procedura, e lì reti diverse convergono
  (§5.3).
- **M§5** (il circuito come teoria efficace) e **M§2.3** (la chiusura):
  entrano nella definizione come portata e fedeltà (§6).
- **I§1** (la tracciabilità): la traccia è un'istanza, non il circuito; è la
  materia da cui un sistema articolato ricaverebbe i propri (§7).
- **K§8** (la cautela sul mai visto): coincide con il giudizio del materiale
  sull'ipotesi C (§9).

---

## 12. Fonti

Dal materiale portato da F., con le fonti che esso indica.

Rilette in questa sessione:
- Wang, Variengien, Conmy, Shlegeris, Steinhardt, *Interpretability in the
  Wild: a Circuit for Indirect Object Identification in GPT-2 small*, 2022 —
  le ventisei teste, le classi, le teste di riserva e quelle negative, da
  fonti secondarie concordi; i tre criteri di validazione non sono stati
  riletti sulla fonte. [arxiv.org/abs/2211.00593](https://arxiv.org/pdf/2211.00593)
- Quirke, Neo, Barez, *Arithmetic in Transformers Explained*, 2024 (ora
  *Understanding Addition and Subtraction in Transformers*).
  [arxiv.org/abs/2402.02619](https://arxiv.org/abs/2402.02619)

Rilette nei giorni scorsi, in questa stessa sessione di lavoro: Nanda et al.
2023 (M§11); Anthropic 2025 sull'addizione e sul racconto che non corrisponde
(T§11).

Riportate dal materiale e non riverificate: Li et al. 2023 sulla
rappresentazione della scacchiera; Olsson et al. 2022 sulle sequenze ripetute;
la descrizione del metodo di sostituzione delle attivazioni.

Dal progetto: `docs/autocorrezione.md` §14 (la riparazione come insieme
causale minimo); `docs/plans/da-parola-a-stato.md`; `CLAUDE.md` (la traccia
del turno).
