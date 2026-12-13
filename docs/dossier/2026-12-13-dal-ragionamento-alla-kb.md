# 59. Dal ragionamento alla conoscenza prolog-like e ritorno

> **Statuto.** Prima applicazione dei [sei livelli](2026-12-13-teoria-a-livelli.md).
> Un risultato condizionato su problemi finiti, una derivazione dalle
> clausole esistenti e una seconda discesa sull'apprendimento. Lettura
> statica di parrot0 a `d6233757`. Nessun comportamento misurato.
> Gli oggetti matematici qui sotto appartengono alla teoria. Nessuno
> viene introdotto nella KB come conoscenza che parrot0 possieda.

## I. L'abilità manifesta

**Trovare da sé il passaggio intermedio che rende possibile concludere.**
Si manifesta quando un soggetto dispone di più operazioni familiari, manca
la sequenza che le unisce e il soggetto la forma in funzione dello scopo.
Può trattarsi di un lemma, di una misura, di una distinzione fra concetti
o di una parte di un piano.

Isoliamo una componente. Le operazioni disponibili danno informazioni
sul mondo e lo lasciano invariato. Si deve decidere quali eseguire, in
quale ordine, quando fermarsi. Cambiando soltanto lo scopo deve poter
cambiare il primo passo. Cambiando soltanto i nomi deve restare possibile
lo stesso ragionamento. Lasciamo per ora dati lo scopo e il repertorio.

### Una distinzione che possiamo dimostrare prima di guardare parrot0

Tre grandezze binarie **p, q, r** possono assumere tutte le otto
combinazioni. Ciascuna lettura costa uno. Si dispone di due letture.
Si vuole determinare il valore di una delle due espressioni.

| Scopo | Se la condizione vale | Altrimenti | Unica prima lettura che garantisce di finire |
|---|---|---|---|
| A | Se p vale 0, il risultato è q | Il risultato è r | p |
| B | Se q vale 0, il risultato è p | Il risultato è r | q |

Per A, letto p, rimane da leggere il valore indicato da p. Chi comincia
da q, con una sola lettura residua, può leggere p e trovarlo uguale a 1,
ignorando r. Oppure può leggere r e trovarlo diverso da q, ignorando quale
dei due conti. Cominciare da r fallisce per simmetria. Per B si scambiano
p e q. Anche una coppia di letture decisa in anticipo fallisce in qualche
situazione. **La seconda operazione si forma in funzione del primo esito.**

In entrambi i problemi sono ignote le stesse grandezze. Ogni lettura
distingue quattro mondi dagli altri quattro. Ciascuna grandezza può
cambiare il risultato in qualche mondo. Persino l'elenco completo delle
grandezze rilevanti è identico. Un decisore a cui arrivino soltanto questi
dati deve prendere la stessa prima decisione nei due problemi. Almeno una
volta sbaglierà. Gli occorre anche la relazione fra **esito possibile di
un passo e lavoro che resterebbe da fare** per quello scopo.

Questo argomento esclude una rappresentazione insufficiente per qualunque
architettura. Non stabilisce come un sistema capace debba rappresentare
quella relazione. Potrebbe conservarla oppure ricostruirla dalla formula.

## II. Che cosa occorre calcolare

Riprendiamo [il capitolo 20, §§2 e 6](2026-12-13-pertinenza-e-scelta.md).
H è l'insieme non vuoto delle situazioni compatibili. A(h) contiene le
mosse finali che soddisfano l'impegno nella situazione h. Indichiamo con
C(H) l'intersezione di tutti gli A(h). Si può concludere subito se C(H)
contiene almeno una mossa. Una mossa finale può anche essere una
dimostrazione, se l'impegno richiede di fornirla.

Estendiamo il criterio da un'osservazione a una sequenza che dipende
dagli esiti. Per isolare la difficoltà assumiamo stati, mosse e osservazioni
finiti, esiti determinati dal mondo, strumenti sempre disponibili e
affidabili, costo unitario e nessun mutamento del mondo. Hₒᵥ è la parte di
H in cui l'osservazione o dà v. Definiamo W(H,b) come la possibilità di
garantire una conclusione entro b osservazioni.

    W(H,0)   ⇔   C(H) è non vuoto.
    W(H,b+1) ⇔   C(H) è non vuoto
                  oppure esiste un'osservazione o tale che,
                  per ogni suo esito v con Hₒᵥ non vuoto, vale W(Hₒᵥ,b).

**Perché basta.** A costo zero si sceglie una mossa comune. Al passo
successivo si conserva come prima osservazione una che soddisfa la
condizione. Qualunque esito arrivi, per induzione si dispone del seguito.
**Perché è necessario.** Un piano che garantisce la conclusione deve
concludere subito oppure cominciare con una certa osservazione. Ogni
suo ramo possibile deve dare la garanzia con una lettura in meno. Se
anche un solo ramo fallisce, il piano non dà la garanzia.

La dimostrazione costruisce anche il piano. Si cerca il minimo b entro
il limite assegnato e si conservano tutte le prime mosse che lo
realizzano. In caso di parità qualunque di esse soddisfa il contratto.
Zero mondi compatibili è un conflitto da riesaminare. Una situazione
senza mossa valida richiede di ampliare il repertorio o rivedere il fine.
L'esaurimento delle letture disponibili è un terzo esito ancora diverso.

Il limite b conta osservazioni esterne. La ricerca interna potrebbe
visitare fino a 2 elevato a |H| sottoinsiemi per ciascun valore di b.
Se si interrompe prima di esaurire la ricerca senza trovare un piano,
il verdetto sulla possibilità di riuscire resta aperto. Abbiamo una costruzione finita, con un costo
che può essere proibitivo.

### Quando si può escludere un'intera famiglia di osservazioni

Supponiamo che H si possa scrivere come prodotto X × Y. Ogni x ammesso
può presentarsi con ogni y ammesso. La validità delle mosse finali dipende
solo da x. Ogni osservazione disponibile legge una funzione della sola x
oppure della sola y. Valgono ancora le ipotesi del §II.

**Proposizione.** Si può ignorare tutta Y conservando il costo minimo nel
caso peggiore e, se serve osservare, tutte le prime mosse ottime.

**Dimostrazione.** Un piano che usa solo X vale per ogni y. Nell'altro
verso, preso un piano valido sul prodotto, fissiamo un qualunque y ammesso.
Ovunque il piano interroghi Y seguiamo il ramo di quell'y senza pagare
una lettura. Rimane un piano valido per ogni x, perché ciascuna coppia
(x,y) era possibile. La validità finale dipende solo da x. Il costo
massimo non cresce. Se la prima lettura fosse stata di Y avremmo
risparmiato almeno uno su ogni percorso, impossibile per un piano ottimo.
Se era di X la prima lettura rimane la stessa. Il ragionamento si ripete
dopo ogni lettura di X, che lascia ancora un prodotto.

Nel problema A, dopo aver letto p uguale a 0, r può uscire dalla ricerca.
Prima della lettura nessuna delle tre variabili ha questa proprietà.
Qui l'attenzione cambia come conseguenza del ragionamento stesso.

Come accertare la separazione senza elencare i mondi? Se il campo iniziale
è un prodotto e i vincoli sono una congiunzione, le variabili che appaiono
insieme in un vincolo vanno tenute insieme. Si parte dalle variabili
che determinano la validità delle mosse e si includono ripetutamente
quelle collegate da vincoli o da letture comuni, fino a stabilità. Le
componenti rimaste fuori soddisfano le ipotesi della proposizione, purché
il campo sia coerente e tutte le dipendenze siano rappresentate. Il
criterio è sufficiente. Può conservare variabili inutili.

La clausola sulla completezza pesa. Se y è una copia di x e soltanto y
è osservabile, una proprietà del solo x può essere decisa leggendo y.
Ignorare il vincolo che le lega distrugge l'unico piano. Una dipendenza
assente dal modello e una dipendenza dimostrata impossibile hanno quindi
conseguenze diverse per l'attenzione.

## III. Due circuiti che possono dare la stessa condotta

**Un circuito sulle situazioni.** L'impegno attiva le mosse finali. Ciascuna
esclude certe situazioni. Se ogni mossa è esclusa da qualche situazione,
si aprono rami per le osservazioni disponibili. Il risultato di ogni ramo
risale verso l'osservazione che lo ha aperto. Un solo ramo irrisolvibile
entro il limite la esclude. Una sola osservazione garantita basta a rendere
risolvibile il nodo. Eseguito il primo passo prescelto, l'esito reale
restringe H e il circuito rientra sul ramo rimasto.

**Un circuito sulle espressioni.** Si conserva la relazione che definisce
il risultato. Per ogni osservazione candidata la si specializza sotto
ciascun esito possibile. Un'espressione costante sul campo rimasto chiude
quel ramo. Altrimenti l'espressione residua diventa il nuovo compito. Per A,
fissare p lascia q oppure r. Fissare q lascia ancora da discriminare p
e, in un ramo, r. Lo stesso criterio del §II si applica ai residui.

Quando una specializzazione descrive esattamente il corrispondente
sottoinsieme di situazioni e conserva le stesse mosse valide, i due
circuiti danno la stessa garanzia. La dimostrazione è per induzione su b
usando il §II. Il primo può lavorare con una tabella di casi priva di
formula. Il secondo può sfruttare una formula breve senza espandere tutti
i casi. Un risultato esatto su A e B da solo lascerebbe aperta la scelta
fra le due spiegazioni. Per attribuire un circuito occorre risalire a
che cosa dipende da che cosa, come chiede il
[capitolo 18](2026-11-16-definire-e-isolare-un-circuito.md).

## IV. Come si forma una condizione intermedia

Per una relazione funzionale nota f e un insieme R di risultati ammessi,
la condizione sugli ingressi è la **controimmagine**

    D_f(R) = { z per cui f(z) appartiene a R }.

Non occorre che f sia invertibile. Se il risultato si ottiene applicando
prima g e poi f, vale

    D_(f ∘ g)(R) = D_g(D_f(R)).

Infatti g(z) deve essere uno degli ingressi ammessi da f. D_f(R) è
l'oggetto intermedio prodotto dal ragionamento. Si è ricavato dallo scopo
e dalla relazione già nota, senza memorizzare prima ogni possibile
sottoscopo. Nell'altro verso, se Z contiene gli ingressi ancora possibili,
la condizione è acquisita quando Z è contenuto in D_f(R), confutata
quando i due insiemi sono disgiunti, aperta negli altri casi, con Z
non vuoto. Nel §I, per stabilire se l'esito debba essere 1, R contiene
solo 1. Leggere una variabile restringe Z.

Per una somma con un addendo noto k e un limite superiore B, la
controimmagine è la condizione sull'altro addendo x ≤ B − k. Lungo una
catena la condizione si trasporta un passo alla volta. In una prova con
più premesse occorre invece trovare istanze che le rendano vere insieme.
Se una mossa può produrre più esiti fuori dal nostro controllo, la
garanzia richiede che **tutti** gli esiti possibili siano ammessi e
che la mossa sia eseguibile. Una sola istanza favorevole sarebbe troppo
poco. Il tipo di relazione decide quale operazione è legittima.

## V. Che cosa la rappresentazione deve conservare

La formula del §IV ha un punto delicato. z può essere un'intera tupla.
Consideriamo il requisito x + y ≤ 1.

| Coppie ammesse | Valori possibili di x | Valori possibili di y | Requisito |
|---|---|---|---|
| (0,1), (1,0) | 0, 1 | 0, 1 | Garantito |
| (0,0), (1,1) | 0, 1 | 0, 1 | Aperto |

Conservando soltanto i valori possibili di ciascun ruolo le due righe
diventano identiche. Anche avendo la formula esatta si perde la possibilità
di decidere nel primo caso. Occorre la compatibilità fra i riempitivi,
oppure una via per ricostruirla. In una prova lo stesso difetto si presenta
se una premessa è vera per un individuo e l'altra per un individuo diverso
e si dimentica che il testimone doveva essere lo stesso.

Sono emersi due requisiti distinti. Qui serve conservare **quali valori
possono stare insieme**. Al §I serviva conservare **quali obblighi restano
dopo ogni esito**. La prima informazione può essere perfetta e la seconda
mancare. Si possono conoscere tutti i mondi e ignorare ancora quale
osservazione convenga fare.

## VI. Che cosa si trova risalendo dalle clausole di parrot0

La lettura riguarda le regole citate nella KB del progetto. Un nome
presente in un file testimonia una rappresentazione. Una variabile che
passa fra obiettivi collegati testimonia una dipendenza dichiarata.
Per affermare che il percorso si attivi, termini e prevalga nel profilo
completo servirebbe un'altra evidenza. La distinzione vale anche al
contrario. Una via non individuata qui rimane da accertare.

### Una parte del ragionamento ha già una realizzazione riconoscibile

In [decisions.p0, righe 46–89 e 158–162](../../kb/core/decisions.p0)
la relazione `decision_formula` indica il ruolo risultato e i due ruoli
addendi. Il soggetto resta lo stesso durante la discesa. Il termine
`goal` porta il confronto, la soglia e i ruoli attraversati.
`decision_operator_monotone(add)` è un fatto. La scelta di sottrarre
l'addendo noto è scritta nel corpo di una regola. La monotonia da sola
non insegnerebbe come calcolare la controimmagine di un operatore nuovo.

Si può ricavare una proprietà per **tutte le catene additive** nelle
seguenti condizioni. Formula unica a ogni passo, cammino finito senza
cicli, un addendo numerico noto con valore unico e l'altro ancora ignoto
a ogni biforcazione, foglia finale ignota e senza formula, aritmetica
esatta nel campo considerato, guardie soddisfatte e ricerca completa.

- Alla foglia, `decision_residual_in` produce `need` con il ruolo, il
  confronto e la soglia ricevuti.
- A un nodo interno, una delle due clausole simmetriche conserva il
  confronto, sottrae l'addendo noto dalla soglia e prosegue sull'altro
  ruolo con lo stesso soggetto.
- Per induzione, per un limite superiore B la condizione alla foglia è
  x ≤ B meno la somma degli addendi noti. È precisamente la composizione
  del §IV. Il termine intermedio viene formato durante la derivazione.

Questo è già un risultato utile per la teoria di implementazione.
La regola generale per questa famiglia è scritta. La specifica catena
e la specifica soglia residua possono essere nuove. **L'autore ha dato
la legge di un passo. La composizione ricava le condizioni successive.**
Non occorre postulare una facoltà ulteriore per spiegare questa parte.

Con due addendi ignoti si produce `need_sum`. Il termine conserva il ruolo
della somma e il vincolo. `decision_need_words` può ritrovare gli addendi
attraverso `decision_formula`. Ciò evita di spezzare arbitrariamente il
requisito. Resta da stabilire da dove vengano le combinazioni ammissibili
del §V e come vengano usate.

### Tre usi diversi dell'informazione mancante

| Percorso dichiarato | Che cosa arriva al passo successivo | Fino a dove si può risalire |
|---|---|---|
| [decisioni, righe 119–144 e 269–279](../../kb/core/decisions.p0) | `decision_finding` raccoglie reperti, `decision_pick` sceglie lo stato. Da uno stato aperto `decision_owed_role` risale ai ruoli ancora dovuti | In presenza di una soglia dichiarata, `issue_state` può considerare risolta una questione anche se manca il valore esatto |
| [decisioni, righe 86–89, 202–241 e 282–285](../../kb/core/decisions.p0) | La candidatura a chiedere usa `decision_missing`, che discende alle foglie ignote. `decision_asks_list` le raccoglie. Le preferenze possono far prevalere un altro tipo di mossa | Se prevale la sola richiesta, la lista alimenta le questioni. Il testo può esporre anche il residuo. La scelta delle foglie segue una via distinta dal calcolo della soglia |
| [indagine, righe 44–55](../../kb/core/inquiry.p0) | `observation_splits` usa `observes` e due `candidate_world` della stessa situazione. `discriminating_action` conserva l'azione | Una proposizione è visibile in un mondo e la ricerca della stessa visibilità fallisce nell'altro. Interpretare questo come vero e falso richiede un'ipotesi di completezza |

Nel terzo percorso è sufficiente una coppia separata. Il §II richiede
che per almeno una osservazione ogni esito raggiungibile lasci il problema
risolvibile entro il costo residuo. Nel §I tutte le letture separano una
coppia e una sola garantisce la conclusione. Riunire le tre liste di
candidati lascerebbe intatto questo problema.

Nelle clausole esaminate non ho individuato una derivazione che, partendo
dal residuo, produca le alternative pertinenti con le rispettive mosse
valide e ne usi i seguiti per scegliere l'osservazione. È una proprietà
da cercare anche in rappresentazioni diverse, per esempio attraverso la
specializzazione di un'espressione. Il [capitolo 29, §4](2026-12-13-giro-intero.md)
chiedeva già da dove venissero i mondi. Ora sappiamo che **anche ricevendo
tutti i mondi resterebbe un passaggio da spiegare**.

## Seconda discesa. Acquistare una relazione che prima mancava

La prima discesa ha lasciato fisso il repertorio. Applichiamo lo stesso
criterio a un cambiamento del repertorio.

| Livello | Una forma circoscritta di apprendimento |
|---|---|
| I | Dopo aver riconosciuto una corrispondenza fra due relazioni, usare l'una per leggere casi nuovi dell'altra. Saper rivedere la corrispondenza |
| II | Tenere distinte coincidenza sui casi visti, equivalenza generale e inversione degli argomenti. Conservare da che cosa dipende l'autorizzazione al riuso |
| III | Dalle coincidenze nasce una proposta. Una conferma può renderla operante. Un controesempio riapre il giudizio |
| IV | Accoppiare coppie nei due versi, evitare di contare nuovamente la stessa evidenza conservata, confrontare con una soglia, distinguere assenso, rifiuto e smentita |
| V | Occorrono identità delle relazioni, orientamento, coppie osservate, stato della proposta e origine del legame in uso |
| VI | In [bridges.p0, righe 80–214](../../kb/core/bridges.p0) si seguono `bridge_pair_here`, `bridge_episode`, `bridge_proposal`, `bridge_settle_one`, `bridge_write` e il ritiro tramite `bridge_withdraw_item` e `bridge_unwrite` |

Qui i nomi delle relazioni candidate sono variabili. La forma della
generalizzazione è data in anticipo, diretta o inversa. La soglia
autorizza una proposta. L'assenso esterno autorizza la scrittura di
`predicate_same_of` o `predicate_reverse_of`. Per il ritiro il percorso
richiede il contrassegno `bridge_discovered` e un controesempio. La
distinzione dell'origine ha quindi un effetto sulla dinamica.

Questa famiglia mostra come possa crescere la conoscenza senza che
l'autore abbia elencato le coppie di predicati. Ci dice anche quale parte
dell'intelligenza rimane fuori dalla spiegazione. Chi conferma il ponte
può sapere che le relazioni coincidono anche sui casi mai visti. Se si
toglie quell'apporto, qualsiasi insieme finito di coincidenze in un dominio
aperto è compatibile con una divergenza domani. Occorrono altri vincoli
sulle ipotesi o un uso dichiaratamente rivedibile. Un circuito autonomo
potrebbe cercare dove le due ipotesi conducono a conclusioni diverse.
Ritroviamo il problema del §I, ora con ipotesi sulle regole al posto di
situazioni del mondo.

Anche [episodes.p0, righe 18–33 e 60–95](../../kb/core/episodes.p0) conserva
candidati, mosse, aspettativa ed esito. La forma usata per richiamare un
precedente conserva verso, stato e genere di premessa. Può servire a
richiamare cautela. Da quella sola forma non si ricostruisce quale passo
abbia prodotto l'errore. [derivation.p0, righe 8–55](../../kb/core/derivation.p0)
offre altre distinzioni, fra prove alternative, dipendenze congiunte,
assenze, aggregati e incompletezza. Per attribuire l'errore occorre
stabilire quale derivazione e quali legami appartenessero proprio alla
formazione di quell'episodio.

## Che cosa sappiamo della distanza

| Pretesa | Giudizio consentito oggi |
|---|---|
| Comporre passi noti producendo un sottoscopo nuovo | Una legge locale è riconoscibile nella KB e se ne deriva una proprietà per catene additive sotto ipotesi esplicite |
| Stabilire quale passo renda possibile il seguito | Abbiamo un criterio costruttivo per una famiglia finita. Sono presenti percorsi pertinenti. È aperta la corrispondenza fra quel criterio e la loro composizione |
| Ampliare il repertorio di relazioni | Esiste una forma circoscritta di proposta, conferma e ritiro. L'origine dei tipi di proposta e il giudizio del maestro restano dichiarati |
| Trasferire il modo di formare passaggi fra domini nuovi, a costo sostenibile | Restano da spiegare la formazione delle alternative, la ricerca selettiva e la revisione del generatore. Manca una base per stimare la distanza da un LLM di frontiera |

Il prossimo problema teorico è **come riconoscere il campo in cui le
dipendenze sono abbastanza conosciute per autorizzare una riduzione**.
Il §II dà una prima legge di selezione in un campo chiuso. Il §IV può
produrre un vincolo nuovo che obbliga a riaprire quel campo. Occorre
spiegare da dove venga la garanzia di separazione, a quali premesse sia
legata e che cosa accada alla ricerca se una di esse cade. È una domanda
comune ad attenzione, ragionamento e apprendimento. Da qui si può
proseguire sulla carta, prima di decidere se in parrot0 occorra costruire
qualcosa.
