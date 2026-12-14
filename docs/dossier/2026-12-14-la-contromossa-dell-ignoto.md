# 73. La contromossa dell'ignoto

> **Come fa la ricerca a trovare da sé un caso in cui una struttura
> nuova e una scorciatoia danno risposte diverse?**
>
> Lettura statica a `cf85f59d` e deduzione su una famiglia finita.
> I testi provengono dal progetto. Le sostituzioni sono ipotesi e
> i giudizi semantici sulle varianti sono miei. Nessuna esecuzione
> di parrot0 né nuova interrogazione di un LLM.

Nel [capitolo 72](2026-12-14-il-generatore-delle-mosse.md) ho
sostituito *and* con *or* per mettere in difficoltà una lettura.
È un aiuto considerevole. Conoscevo già la parola che avrebbe
fatto cadere la regola più larga. Qui provo a toglierlo.

**La stessa operazione che ha aperto un posto nella regola può
aprire un posto nella prova.** Tengo ferma la regola proposta,
libero un dato che l'ha fatta riuscire e cerco altri valori per
cui le sue rivali si comportano diversamente. L'ignoto può così
presentare un'obiezione che acquista senso solo dopo la nascita
della regola.

Il [capitolo 28](2026-12-13-quale-esperienza-cercare.md) chiamava
*debito* i casi su cui le rivali compatibili dissentono. Qui ricavo
alcuni di quei casi dalle relazioni di parrot0. Uno costringe a
cambiare di nuovo la forma della mossa.

## I. Da un successo a quattro regole

Riparto da *a flat plate and a gnomon*. Conservo il soggetto già
risolto, il senso ristretto della [fonte](../../tests/fixtures/prose/ladder/r150.txt)
e i due gruppi nominali del 72. La domanda di lavoro è se, in questa
costruzione, il testo presenti **entrambi come parti**. Menzionare
due nomi è un impegno più debole.

Nella prova della coppia, il nodo del connettivo partecipa a più
controlli. Per ogni controllo positivo si possono mantenere fissi
alcuni valori e lasciare variare gli altri. Qui seguo tre controlli
su una stessa porzione di testo `s` fra i due gruppi.

| Controllo | Che cosa si conserva del caso iniziale |
|---|---|
| `I` | La stessa superficie, *and* |
| `C` | Un token nella [classe interrogata dal lettore della coppia](../../kb/core/input-structure.p0#L516) |
| `G` | Una [lettura grammaticale](../../kb/core/english-grammar/reading.p0#L190) sull'intero intervallo con la stessa coppia di valori `coordination, conjunction` |

Il tipo e il valore in `G` vengono da una delle letture di *and*.
La KB gli riconosce anche [una funzione negli intervalli di quantità](../../kb/core/english-grammar/function-words.p0#L206).
Si possono provare entrambe. Seguo la prima perché su questi dati
produce anche un'altra superficie condivisa con `C`.

Prendo tutte le congiunzioni non vuote dei tre controlli. Sono sette.
Sui dati lessicali qui considerati, dove vale `I` valgono già `C`
e `G`. Le quattro congiunzioni che contengono `I` danno quindi la
stessa colonna. Restano **quattro previsioni distinte**.

1. Richiedere la superficie iniziale, `I`.
2. Accettare la classe di una parola, `C`.
3. Richiedere insieme la classe e la lettura, `C ∧ G`.
4. Accettare la lettura sull'intero intervallo, `G`.

Le quattro ipotesi mantengono le stesse condizioni esterne sui
termini. Qui ciascuna propone il suo controllo come condizione
necessaria e sufficiente per dire sì nel campo scelto. Chi si limita
a proporre un caso sufficiente può tacere altrove. Il suo silenzio
non sarebbe un no. La famiglia di controlli e il tipo di giudizio
richiesto sono miei.

## II. Come si generano le prove

Per `C` leggo le [nove righe di `conjunction`](../../kb/core/lexicon.p0#L1009).
Per `G` risalgo dal [tipo e valore](../../kb/core/english-grammar/function-words.p0#L1209)
al significato e da questo alle [cinque espressioni](../../kb/core/english-grammar/constructions.p0#L116).
Prima di disporre di un nodo da leggere si possono consultare le
righe lessicali che alimentano [l'indice per prima parola](../../kb/core/english-grammar/reading.p0#L130).
Ogni espressione suggerisce un tratto da cercare in memoria o da
inserire in una **copia ipotetica** della frase. Restano da
verificare lingua, attacco e ammissibilità di quella variazione.

Le due liste condividono due elementi. Le dodici superfici distinte
si raggruppano secondo le previsioni delle quattro regole.

| Superfici ricavate dai fatti espliciti | `I` | `C` | `C ∧ G` | `G` |
|---|---|---|---|---|
| *and* | sì | sì | sì | sì |
| *plus* | no | sì | sì | sì |
| *or*, *e*, *ed*, *o*, *oppure*, *whereas*, *yet* | no | sì | no | no |
| *as well as*, *along with*, *together with* | no | no | no | sì |

La tavola conta forme negli elenchi citati. Un no è la previsione
della regola su quegli elenchi. Nulla autorizza a trattare *oppure*
come connettivo inglese o *whereas* come intercambiabile con *or*.
Una nuova lezione può cambiare la tavola. Anche una nuova lettura
di una parola già presente può cambiarla.

Ci sono due vie di insegnamento distinguibili. Per una parola nuova,
la [lezione sulla classe](../../tests/p0t/reasoning/kb_conjunction.p0t#L24)
può darle `C`. Una [lezione sulla lettura](../../kb/core/english-grammar/reading.p0#L309)
con il [nome della coordinazione](../../kb/core/english-grammar/function-words.p0#L1210)
può darle `G`. Date entrambe le lezioni, ritirare soltanto la seconda
riporta la parola nella riga `C` senza `G`, se quella lezione ne era
l'unico sostegno. Lo stesso ingresso cambierebbe così il confronto
fra le ipotesi senza modificare il motore. È una previsione condizionata
al buon esito dei due insegnamenti.

**Che cosa mette in primo piano proprio *or*?** Per i membri di `C`
si cercano letture di coordinazione della stessa lunghezza. *And*
e *plus* danno `conjunction`, *whereas* e *yet* danno
[`contrast`](../../kb/core/english-grammar/constructions.p0#L130),
*or* dà `alternative`. Fra questi valori solo l'ultimo incontra
una riga di [`construction_commitment`](../../kb/core/english-grammar/constructions.p0#L564).
Espone anche [due alternative e la loro portata](../../kb/core/english-grammar/constructions.p0#L456).
La preferenza per una differenza che arriva fino all'impegno è
una mia proposta generale. Applicandola a queste righe compare *or*.
*Plus* è l'unico membro oltre *and* nell'intersezione.

Fra le tre espressioni lunghe, due hanno anche una
[lettura di accompagnamento](../../kb/core/english-grammar/function-words.p0#L660)
sull'intero intervallo. Se si cerca prima un confronto che non
richieda di sciogliere anche quel dubbio, resta *as well as*.
Il prefisso [*as well*](../../kb/core/english-grammar/discourse.p0#L7)
ha altre letture. Per questo occorre conservare dove finisce ciascuna.

## III. Una contromossa che cambia il generatore

Il risultato più utile è la terza prova. Nella
[coordinazione della KB](../../kb/core/input-structure.p0#L610)
c'è un unico nodo `CId`. Lo stesso nodo è dopo il primo nome e
prima del secondo. Un controllo più accurato sulla sua parola non
permette di consumare *as well as* come espressione intera.

La KB sa già leggere intervalli. Per proporre la prova al §II è
bastato vedere che nella stessa classe di lettura c'è una voce
di tre parole. **La struttura mancante è il legame dei due estremi
con i due usi del connettivo nella regola della coppia.**

### Come riutilizzare il modo in cui si è trovata la mossa

Nella [clausola del verbo](../../kb/core/input-structure.p0#L597)
la variabile modificata dal 72 ricorre in tre premesse positive.
Una la fornisce, altre due la usano. Della trasformazione posso
conservare i predicati, i numeri degli argomenti o solo il fatto
che una stessa variabile ricorre tre volte e che ho separato
l'ultimo uso. Sono generalizzazioni diverse dello stesso episodio.

Considero la terza. Per ogni variabile enumero le terne delle sue
occorrenze nelle premesse positive, in ordine di premessa. Con
`n` occorrenze ci sono `n(n−1)(n−2)/6` terne. Tengo per prime,
a pari costo, quelle che esauriscono le occorrenze positive della
variabile, come nell'episodio di partenza. Testa e premesse negative
restano vincoli della lettura e sono fuori da questo conto.

| Clausola | Variabili con almeno tre occorrenze positive | Terne | Nel primo gruppo |
|---|---|---|---|
| [Asserzione](../../kb/core/input-structure.p0#L597) | `Scope` 4, `Language` 5, `RId` 3 | 4 + 10 + 1 = 15 | `RId` nelle premesse 4, 6, 7 |
| [Coordinazione](../../kb/core/input-structure.p0#L610) | `Scope` 5, `Language` 3, `CId` 3 | 10 + 1 + 1 = 12 | `Language` in 1, 2, 3 e `CId` in 2, 4, 5 |

Così nella seconda clausola **il connettivo compare fra le prime
due terne su dodici**, anche se i predicati sono cambiati. Nella
prima i posti erano 4, 3, 3. Ora sono 3, 3, 2. Chi avesse conservato
anche i numeri dei posti avrebbe perso l'occasione. Ho scelto io
quale generalizzazione seguire. Il conto ordina i punti da aprire
in queste due clausole, prima di contare le relazioni da provare
in ciascun punto. La posizione di `Language` fra le prime due
mostra il costo di quell'astrazione. Una quarta occorrenza del
connettivo lo sposterebbe indietro senza invalidare la mossa.

### Che cosa produrre al posto di un nodo

Ripeto l'operazione del §II del 72. Distinguo i due usi di `CId`
e cerco un legame fra i posti ottenuti. Fra le forme disponibili
compare `span(A,B)`. Nella candidata seguente `X,Y` sono i nodi
dei due gruppi nominali, `A` e `B` gli estremi dell'indizio.

```text
input_node_before(T,X,A)
grammatical_cue(input(T),span(A,B),coordination,K)
input_node_before(T,B,Y)
```

L'ordine è quello [degli intervalli](../../kb/core/input-structure.p0#L584).
Queste due disuguaglianze confrontano gli inizi. Per escludere
sovrapposizioni servono anche le lunghezze. Tengo qui i due gruppi
separati dall'intero connettivo. Il controllo di vicinanza del 72
può ora partire da `B`. La [lettura dell'espressione](../../kb/core/english-grammar/reading.p0#L181)
segue i token contigui. Per *and* e *plus* i due estremi coincidono.
Per *as well as* sono le due diverse occorrenze di *as*. Per *or*
coincidono, ma cambia `K`.

Se mantengo la premessa `input_coordination_node` e aggiungo il
controllo grammaticale sullo stesso token, ottengo `C ∧ G`.
Per `G` apro anche la richiesta a cui rispondeva quella premessa.
Al posto del singolo nodo, la nuova via fornisce gli estremi e
conserva `span(A,B)` con `K` nella prova della coppia. La condizione
sulla lingua resta disponibile nella lettura di partenza. In questa
variante il connettivo può essere letto anche dove nessuna delle
tre parole di *as well as* appartiene a `C`. È una nuova ipotesi
sulla coppia, che non eredita la validità della precedente.

In *or rather* si può avere una lettura breve
di alternativa e una [più lunga di riformulazione](../../kb/core/english-grammar/constructions.p0#L144).
L'estensione dell'indizio da sola non ne decide la portata.

Questo mostra anche un rischio della potatura. Se avessimo trattato
il fallimento di `C` come prova che **nessuna** coordinazione fosse
possibile, avremmo scartato l'intera ultima riga della tavola. Il
fallimento resta conclusivo per ogni ramo che richiede `C`.

## IV. Una partita finita

Ora separo la capacità di proporre la prova dal potere di giudicarla.
Suppongo una fonte indipendente che possa dire sì o no su una
variante alla volta, per lo stesso impegno e a parità di contesto.
Ogni consultazione costa uno. Suppongo inoltre, per il solo conto,
che una delle quattro colonne descriva tutti i giudizi. Le sole prove
ammesse riguardano le singole superfici della tavola. L'ignoto
può restituire ogni esito compatibile con quelli precedenti.

**Per identificare la colonna nel caso peggiore servono esattamente
tre consultazioni.** Se la colonna è `C ∧ G`, differisce da `I`
solo sulla riga di *plus*, da `C` solo sulla riga di *or*, da `G`
solo sulla riga delle espressioni lunghe. Ogni strategia che ometta
una riga lascia una rivale. Una consultazione per ciascuna delle
tre righe basta. La prova vale se per ciascuna c'è almeno un caso
legittimo e accessibile. *And* non può separare alcuna coppia.

| Colonna seguita dalla fonte | *or*, *plus*, *as well as* | *as well as*, *plus*, *or* |
|---|---|---|
| `I` | 2 | 2 |
| `C` | 1 | 3 |
| `C ∧ G` | 3 | 3 |
| `G` | 3 | 1 |

Ci si ferma appena rimane una colonna. Se valgono i giudizi che darei
io in queste varianti, *plus* sì, *or* no, *as well as* sì, rimane
`G`. Con due sole consultazioni il primo ordine lascia `C ∧ G` e
`G`. Il secondo può fermarsi dopo una. L'ordine cambia il costo e
ciò che si riesce a stabilire con risorse limitate. A ricerca
completa il verdetto coincide.

Se la ricerca si fermasse alle sole parole, `C ∧ G` e `G`
coinciderebbero su **tutti** i casi di quel primo elenco. Si può
risparmiare lavoro calcolando una volta sola le loro previsioni,
purché si conservino entrambe le ragioni e il limite «un token».
Quando entra la prima espressione lunga, è proprio quel limite
a indicare quale equivalenza riaprire.

### Quando l'ordine si può ricavare dal valore dei seguiti

Nel caso peggiore i due ordini pareggiano. Qualunque ordine delle
tre righe distingue prima o poi tutte le colonne e per `C ∧ G`
deve arrivare in fondo. Come decidere quale provare per prima se
interessa il costo medio?

Ognuna delle tre prove può isolare una sola colonna in un passo.
*Plus* con un no isola `I`, *or* con un sì isola `C`, *as well as*
con un sì isola `G`. Nell'altro esito si elimina quella colonna e
si prosegue. Sia `pᵢ` la probabilità della colonna isolabile dalla
prova `i` nella famiglia di episodi che si sta considerando.
Sia `cᵢ` il costo positivo della prova, fisso e indipendente dall'ordine.

Confronto due prove consecutive `i,j`. Anticipare `i` risparmia il
costo `cⱼ` quando vale la sua colonna. Anticipare `j` risparmia `cᵢ`
quando vale l'altra. Negli altri casi si pagano entrambe e resta lo
stesso seguito. **Conviene mettere prima `i` se `pᵢ cⱼ > pⱼ cᵢ`.**
Scambiando ogni coppia fuori ordine si ottiene un ordine ottimo
per questa famiglia, a rapporto `pᵢ/cᵢ` decrescente. La colonna
`C ∧ G` paga tutte e tre le prove in qualunque ordine.

Con costi unitari, fra i due ordini della tabella il primo risparmia
due consultazioni quando vale `C` e ne perde due quando vale `G`.
Per scegliere fra i due basta confrontare queste due probabilità.
**Che un LLM scelga spesso *or* come prima prova non misura la
probabilità che il giudizio indipendente confermi `C`.** Il conto
indica quale informazione manca per preferire quell'ordine. Se una
prova modifica il costo o l'ammissibilità delle altre, lo scambio
non è più giustificato e bisogna confrontare i piani interi.

**Se l'impegno è più piccolo, il conto cambia.** Per decidere il solo
caso di *or* si può consultare quella riga e fermarsi. Per elencare
i due nomi già riconosciuti non serve neppure quella consultazione.
E per escludere `C` come regola generale basta una sola disgiunzione
ben stabilita che ammetta una delle due parti senza l'altra. La
[lettura esclusiva di *or*](../../kb/core/english-grammar/discourse.p0#L400)
è rivedibile. L'obiezione vale anche per la disgiunzione inclusiva.

Fuori dal conto, le quattro colonne sono ipotesi. Una regola che
ricordasse i soli tre successi potrebbe ancora coincidere con `G`
sui casi giudicati. Se la fonte dice sì sia a *or* sia a *as well as*,
nessuna colonna regge. Occorre riaprire la famiglia e controllare
anche se abbiamo conservato lo stesso impegno. Se manca una fonte
indipendente, rimangono un dissenso preciso e la descrizione di una
prova utile. Rileggere la clausola che ha prodotto la previsione
non fornisce da sé quel giudizio.

## V. Che cosa può opporre il testo vero

Nel [paragrafo sulla meridiana](../../tests/fixtures/prose/ladder/r150.txt)
la ricerca di *or* trova *The gnomon may be a rod, wire, or elaborately
decorated metal casting*. Ci sono tre voci e c'è *may*. Nella
[lettura di possibilità](../../kb/core/document-claims.p0#L685)
la [politica sull'impegno](../../kb/core/english-grammar/discourse.p0#L412)
trattiene l'affermazione di attualità. Questa frase, da sola, non
isola l'effetto di *or*. Una lettura prudente potrebbe esserlo
soltanto per via di *may*.

La ricerca di *as well as* incontra nel
[testo sull'erosione](../../tests/fixtures/prose/ladder/r420.txt)
una struttura ancora più istruttiva.

> Off-site effects include sedimentation of waterways and eutrophication
> of water bodies, as well as sediment-related damage to roads and houses.

La [domanda sulle conseguenze](../../tests/fixtures/prose/ladder/r420.q#L9)
ammette *sedimentation* o *eutrophication*. Il
[criterio di correzione](../../scripts/prose-probe.sh#L263) può
dare il punto avendo omesso tutto ciò che segue la virgola. Due
[domande successive](../../tests/fixtures/prose/ladder/r420.q#L51)
chiedono che cosa venga danneggiato e di quale danno si tratti.
Offrono controlli sul seguito. Anche rispondere *roads* e *houses*
non prova di aver collocato il danno fra le conseguenze. Potrebbe
bastare leggere i nomi vicini a *damage*. C'è anche una lettura
rivale già a livello di parola. Come *plate*, [*damage* è registrato
fra i verbi](../../kb/core/english-grammar/verbs.p0#L4025).
Bisogna giustificare la lettura nominale in questo punto.

Infine [*Water clocks, along with sundials, are possibly the oldest
time-measuring instruments*](../../tests/fixtures/prose/ladder/r464.txt)
sposta l'indizio dalla parte del soggetto. Le
[due domande](../../tests/fixtures/prose/ladder/r464.q#L10),
[con e senza *possibly*](../../tests/fixtures/prose/ladder/r464.q#L24),
ammettono gli stessi nomi. Qui si possono trasferire gli estremi
dell'intervallo. Mancano ancora il legame al soggetto e la portata
della [possibilità](../../kb/core/english-grammar/function-words.p0#L279).

## VI. Che cosa rimane della partita

Conserverei nella IR le ipotesi, la differenza di previsioni, i casi
legittimi trovati e chi ha giudicato che cosa. Se si ritira il
giudizio su *as well as*, con i due altri giudizi del §IV tornano
`C ∧ G` e `G`. Se invece si ritira una lezione sulla forma, vanno
ricalcolate le previsioni che ne dipendevano. Il testo osservato e
il giudizio ricevuto restano due informazioni distinte.

La [potatura ricorsiva del 71](2026-12-14-il-confine-mobile.md)
vale anche nella ricerca di una prova. Una consultazione non
consentita va esclusa pure se è un mezzo di un sottopiano. Per
escludere tutta una riga occorre sapere che non rimangono casi
ammissibili consultabili per altre vie. Se cambia la norma, si
riesaminano quei limiti. Un dubbio sull'accesso non decide la
grammatica della frase.

### Quando l'ignoto può restare tale

La [trascrizione sui due libri](../../tests/sym/reference-2026-08-31-minimax-m2.5.md#L30)
illustra perché la prima azione di un LLM e il valore del suo
seguito vanno tenuti separati. Suppongo che si voglia un luogo
unico e che il chiarimento risolva sempre il riferimento. Spostando
il libro blu sul tavolo insieme al rosso, il costo minimo in domande
passa da uno a zero. Il secondo caso è una variazione sulla carta.
La trascrizione mostra che cosa il modello ha fatto nel primo.
Il conto viene dalle risposte possibili e dal costo assunto.

Si può ricavare una mossa anche per questo problema. Siano `X,Y`
i due referenti ammessi, esaustivi. Copio due volte la prova del
luogo, lasciando distinti i referenti. Fra le condivisioni del 72
c'è quella che impone lo **stesso risultato** alle due prove e
lascia separati i percorsi che lo giustificano.

```text
comune(X,Y,Z)  ⇔  esistono U,V tali che
                  within_route(X,Z,U) ∧ within_route(Y,Z,V)
```

Lo si vede su dati già nella KB. Se i due referenti sono `rome`
e `paris` e basta indicare un continente comune, la
[relazione di percorso](../../kb/core/place-questions.p0#L16)
ammette `europe` con [due intermedi diversi](../../kb/core/world-facts.p0#L1686),
`via(italy)` e `via(france)`. La candidata che identifica anche
gli intermedi perde queste due prove. Il controllo sul tipo di
risultato può usare [`continent_of`](../../kb/facts/geography-world.p0#L844).
Se si chiede il paese, `europe` non soddisfa più l'impegno.

Una risposta comune e ammissibile basta anche quando ciascun
referente ammette più risposte. Per affermare che decidere il
referente è indispensabile occorre invece escludere **tutte** le
risposte comuni ammesse. Una ricerca senza risultato su percorsi
di due passi non garantisce tale esclusione. E se ci sono tre
referenti occorre uno stesso risultato per tutti e tre. Tre prove
a coppie potrebbero avere ciascuna un risultato diverso. La
condivisione che bloccava la lettura diretta della meridiana qui
consente di risparmiare una domanda.

**Risultato per il generatore.** Da una lettura riuscita e da una
famiglia di controlli si possono ricavare sia le regole rivali sia
le prove sulle quali divergono. La prova più utile può richiedere
di cambiare la rappresentazione stessa della mossa. La dimostrazione
finita assume il campo delle ipotesi e la disponibilità dei giudizi.
I tre testi mostrano dove queste assunzioni diventano impegnative.

**Prossima domanda.** Nella frase sull'erosione, come si ricava
che il danno è un altro effetto e che le strade e le case sono ciò
che il danno riguarda? La ricerca deve confrontare le diverse
possibilità di attacco. Quale prova, indipendente dalla regola che
le ha proposte, permette di preferirne una o impone di tenerne
aperte due?

Il [capitolo 74](2026-12-14-quale-legame-verificare.md) ricava la
strategia su una famiglia di alberi e la confronta con le prove
accessibili nel caso reale.
