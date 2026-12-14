# 76. Di chi è l'ultima parola?

> **Come si riconosce che più parole di un elenco condividono la
> parola che lo chiude? Da dove può venire la prova, se nessuno ha
> fornito la lista degli aggettivi?**

> Most reefs grow best in warm, shallow, clear, sunny, and agitated water.

Un LLM legge cinque proprietà di una sola acqua. Poche righe dopo,
nello [stesso testo](../../tests/fixtures/prose/ladder/r300.txt),
*fish, mollusks, worms, …* è un elenco di animali e nessuno legge
*fish* come una qualità dei molluschi. Le due liste hanno la stessa
forma. Parole singole, virgole, una congiunzione, due parole in coda.

Il [capitolo 75](2026-12-14-dove-finisce-il-gruppo.md#vii-che-cosa-controllare-su-un-turno)
ha trovato la finestra `[24,71)` e ha lasciato aperto chi leghi i
cinque aggettivi a *water*. Qui cerco che cosa distingue le due
liste per chi possiede soltanto il testo e le classi di oggi.

> **Statuto.** Lettura statica a `aad023d3`, profilo [agi](../../kb/profiles/agi.p0).
> Non ho eseguito parrot0. Le classi delle parole sono ricavate dai
> fatti dichiarati, con un conto mio sul testo. Le viste del turno
> vivo possono differire. Distinguo ciò che le clausole prevedono,
> ciò che conto sul testo e le ipotesi che aggiungo io.

## I. Che cosa sanno oggi le clausole di quelle parole?

Intervalli in byte nella frase, fine esclusa, come nel 75.

| Parola | Intervallo | Classi che decidono la prova del nome nudo |
|---|---|---|
| *best* | `[16,20)` | [Avverbio del verbo](../../kb/core/grammar.p0#L1154). Supera comunque la prova del nome nudo |
| *in* | `[21,23)` | Preposizione |
| *warm* | `[24,28)` | [Verbo di relazione](../../kb/core/english-grammar/verbs.p0#L1444) |
| *shallow* | `[30,37)` | Nessuna. Nome nudo per esclusione |
| *clear* | `[39,44)` | Nessuna. Nome nudo per esclusione |
| *sunny* | `[46,51)` | Nessuna. Nome nudo per esclusione |
| *agitated* | `[57,65)` | Forma in [*-d*](../../kb/core/grammar.p0#L2117) del verbo [*agitate*](../../kb/core/english-grammar/verbs.p0#L1436) |
| *water* | `[66,71)` | Nessuna. Nome nudo per esclusione |

**Il nome nudo è definito per esclusione.** La [regola](../../kb/core/input-structure.p0#L254)
chiede che la parola non sia funzionale, né preposizione, né
subordinante, né chiusura insegnata, né gerundio, né forma verbale,
né numero. La classe [`adjective`](../../kb/core/grammar.p0#L1538)
ha quattro membri e nessuno è in questa frase.

La KB sa altre cose di queste parole, e nessuna entra in quella
prova. [*Water*](../../kb/core/english-grammar/nominals.p0#L112)
ha una lettura di massa. *Best* è il [superlativo di *good*](../../kb/core/scales.p0#L162).
*Shallow* è il [contrario di *deep*](../../kb/machinery/lexical-relations.p0#L231).
*Clear* compare in una [relazione con preposizione](../../kb/core/english-grammar/predication.p0#L513),
*clear about*. Esistono anche classi di aggettivi di grandezza e
di valutazione. Il sapere c'è in parte. Manca chi lo porti alla
formazione delle entità.

Ne seguono tre conseguenze, tutte condizionali alle vie che ho letto.

- *Shallow*, *clear* e *sunny* hanno lo stesso statuto di *fish* e
  *mollusks*. Una virgola da ogni lato li isola, e un nome nudo
  isolato [diventa un'entità](../../kb/core/input-structure.p0#L171).
- *Warm* e *agitated* se ne distinguono per una ragione estranea alla
  frase. Sono anche verbi. Dopo una preposizione la parola [occupa
  un posto di nome](../../kb/core/input-structure.p0#L507) e non fa
  da operatore. Resta una parola non letta.
- Chi cerca l'entità più vicina dopo *in* incontra *shallow* a 30.
  Fra i due c'è *warm*, e la [guardia sulle parole non lette](../../kb/core/input-structure.p0#L356)
  ferma il legame.

La [cornice con il sintagma preposizionale](../../kb/core/input-structure.p0#L1462)
chiede inoltre la preposizione subito dopo il verbo. Dopo *grow*
c'è *best*, che è la prima entità dopo il verbo. La [via degli
elenchi di oggetti](../../kb/core/input-structure.p0#L996), già
seguita nel [72](2026-12-14-il-generatore-delle-mosse.md) e nel
[74](2026-12-14-quale-legame-verificare.md), parte dallo stesso
punto e si ferma a *warm*. **La lettura prevista oggi per questa
frase è `grow(reefs, best)`.** Un [commento del 19 settembre](../../kb/core/input-structure.p0#L1148)
ricorda la stessa lettura nata sulla domanda. Altre vie possono
arrivare alla frase. Il fatto
`growed_in(reefs, warm)` citato nel [75, §III](2026-12-14-dove-finisce-il-gruppo.md#due-modi-di-mentire-sul-taglio)
viene da una di quelle e precede lo stato che leggo.

**Nessuna delle cinque parole riceve il ruolo che ha nella frase.**
Tre sono nomi per mancanza d'altro, due sono verbi. La differenza
fra le due liste del testo, per queste clausole, non esiste ancora.

*Warm* e *agitate* sono dichiarati [transitivi](../../kb/core/english-grammar/verbs.p0#L1446).
Una lettura verbale di *agitated water* darebbe a *water* il posto
di oggetto. Sarebbe l'attacco giusto per la ragione sbagliata. Sta
fuori dalla famiglia di letture che conto nel §II.

Lo stesso effetto tocca parole che io leggo come nomi. *Groups*,
*scales*, *conditions*, *heat* ed *estimates* hanno una radice fra
i verbi di relazione, quindi interrompono la sequenza in cui stanno.
*Water conditions* e *ocean heat content* non si formano.

## II. Quante letture ha un elenco che finisce con due parole?

Chiamo `x1 … xn` le voci dell'elenco e `H` la parola che segue
l'ultima voce a distanza di uno spazio. Nella prima lista `n = 5`,
`x5` è *agitated* e `H` è *water*. Una voce **condivide** `H` se
potrebbe stare al posto di `xn`, subito prima di `H`. Una voce che
non condivide è un gruppo compiuto.

Senza altri vincoli ogni voce prima dell'ultima sceglie per conto
suo. Sono `2^(n-1)` letture, sedici per l'acqua.

**Ipotesi del suffisso, mia.** Se una voce è un gruppo compiuto,
lo sono anche tutte quelle che la precedono. Una lettura è allora
un numero `k`, la prima voce che condivide. Restano `n` letture.
La giustifico così. Una voce compiuta posta fra una voce che
condivide e `H` farebbe coordinare un modificatore con un gruppo
intero. Non ho una prova che l'inglese lo escluda sempre.

| `k` | Lettura della frase sui coralli | Che cosa risponde alla [domanda 52](../../tests/fixtures/prose/ladder/r300.q#L52) |
|---:|---|---|
| 1 | Cinque proprietà della stessa acqua | Tutte e cinque |
| 2 | Un luogo *warm*, poi un'acqua con quattro proprietà | Quattro, senza *warm* |
| 3 | Due luoghi, poi un'acqua con tre proprietà | Tre |
| 4 | Tre luoghi, poi *sunny and agitated water* | Due |
| 5 | Quattro luoghi, poi *agitated water* | Una |

La famiglia assume che l'ultima voce modifichi `H`. Il §I ha
appena mostrato che le clausole non lo concedono ad *agitated*.
È una lettura mia.

La lettura in cui ogni voce modifica la successiva, *fish* dei
*mollusks*, sta fuori dalla famiglia. Per il motore modificatore e
testa si toccano. La [regola della sequenza](../../kb/core/input-structure.p0#L202)
esige un solo spazio, e fra *fish* e *mollusks* c'è una virgola.
È una regola del motore. L'inglese ammette modificatori separati
da virgole.
Nella lettura `k = 1` nessuno chiede a *warm* di toccare *water*.
Gli si chiede di poter stare dove sta *agitated*.

### Che cosa porta la domanda

La [domanda 52](../../tests/fixtures/prose/ladder/r300.q#L52) è
*in what water do coral reefs grow best?* Il posto vuoto viene
[dopo una preposizione](../../kb/core/input-structure.p0#L530) e
precede *water*. Nella domanda tocca entrambi i vicini. Nella frase
c'è un solo *in* e un solo *water*. Fra i due resta `[24,65)`.

| Vicino del posto vuoto nella domanda | Parola che lo tocca nella frase |
|---|---|
| *in*, a sinistra | *warm*, perché `23 + 1 = 24` |
| *water*, a destra | *agitated*, perché `65 + 1 = 66` |

**Nessuna parola della frase tocca entrambi.** Il posto vuoto
corrisponde all'intero residuo. Così si ottengono le cinque parole
senza una lista di aggettivi. Si ottengono per differenza fra la
domanda e la frase.

La domanda però non sceglie `k`. In ogni riga della tabella *in*
regge un elenco che finisce con un gruppo di testa *water*. Dice
un'altra cosa, utile per il [pilastro](../../TODO_TEORY.md#0-come-un-problema-dirige-lattenzione).
Con l'impegno «di' in che acqua», il valore di `k` cambia la
risposta. Lo stesso vale per la [domanda 21](../../tests/fixtures/prose/ladder/r300.q#L21),
*in what kind of water*. Con l'impegno della [domanda 20](../../tests/fixtures/prose/ladder/r300.q#L20),
*where*, ogni `k` dà gli stessi cinque nomi di luogo o di proprietà.
La dipendenza da esaminare nasce dalla prima domanda e non dalla
seconda.

## III. Due prove che il testo contiene già

Cerco regolarità che si possano contare sulle sequenze del testo
senza conoscere le classi delle parole dell'elenco. L'idea che la
categoria di una parola si ricavi dal posto che occupa è già nel
[testo sugli autoproblemi e la grammatica](2026-11-15-autoproblemi-e-grammatica.md),
con le cornici frequenti. Qui la applico a un elenco e conto.

**Prova A, il prefisso che si può togliere.** In una sequenza
`W R`, con `W` di una o più parole, se `R` compare altrove come
sequenza intera, `W` è stato aggiunto a qualcosa che sta in piedi
da solo. È un sostegno alla lettura di `W` come modificatore in
quel punto. Non esclude niente.

**Prova B, il plurale dentro una sequenza.** Una parola con la
marca del plurale chiude la sequenza. Se la marca cade prima della
fine, quella parola non modifica ciò che segue. È un'esclusione.
Nel conto la marca è una regola mia, il finale in *-s* esclusi
*-ss* e *-ous*. La [vista del numero](../../kb/core/grammar-judgement.p0#L19)
della KB è più larga. Accetta ogni suffisso dichiarato e i plurali
irregolari, fra cui [`plural_of(fish, fish)`](../../kb/core/grammar.p0#L1561).

### Il conto

Ho diviso il testo in sequenze di parole separate da un solo
spazio, tutte nomi nudi secondo i fatti dichiarati. Ho approssimato
le forme verbali con i [quattro suffissi](../../kb/core/grammar.p0#L2114)
sui verbi di relazione. **L'oggetto contato è più largo della
sequenza del motore.** Il [token nudo](../../kb/core/input-structure.p0#L183)
sta fuori da ogni sintagma con articolo, e sette delle mie quaranta
sequenze seguono un articolo. Conto parole, e *world's* per il
motore sono due token.

| Grandezza | Valore |
|---|---:|
| Sequenze di almeno due parole | 40 |
| Posti non finali | 54 |
| Posti non finali con la marca del plurale | 4 |
| Ultime parole con la marca | 23 su 40 |

Uno dei quattro è *world's*, un genitivo che il flusso di token
separa. Gli altri tre sono questi.

| Sequenza ottenuta | Parola marcata | Che cosa è entrato dopo |
|---|---|---|
| *coral reefs first* | *reefs* | [*first*](../../kb/core/lexicon.p0#L1316), che non è in una classe funzionale |
| *million years ago* | *years* | *ago*, senza classe |
| *cold water coral reefs exist* | *reefs* | *exist*, che non è fra i verbi di relazione |

**Le tre eccezioni sono tre sequenze che hanno inghiottito una
parola estranea al nome.** Tolto il genitivo, la regolarità tiene
in 50 posti su 53, e dove cede indica un errore di formazione. Tagliando alla marca
si ottiene *cold water coral reefs* e resta fuori *exist*. La
parola rimasta fuori è il verbo della frase in un caso su tre.
Negli altri due il verbo è *appeared*, più avanti. La marca dice
dove tagliare. Non dice che cosa sia il resto.

La prova A, sulle stesse sequenze.

| Parola | Sequenza | Resto che compare da solo | Esito |
|---|---|---|---|
| *shallow* | *shallow coral reefs* | *coral reefs*, quattro volte | Sostegno |
| *sponge* | *sponge reefs* | *reefs* | Sostegno |
| *stony* | *stony corals* | *corals* | Sostegno |
| *cold water* | *cold water coral reefs*, dopo il taglio di B | *coral reefs* | Sostegno |
| *coral* | *coral reefs*, *coral polyps* | *reefs*, *polyps* | Sostegno |
| *deep* | *deep water* | *water* | Sostegno |
| *warm*, *clear*, *sunny*, *agitated* | Una sola occorrenza ciascuna | | Tace |
| *fish*, *mollusks*, *worms*, … | Una sola occorrenza ciascuna | | Tace |

Le due prove si aiutano. Prima del taglio la quarta riga non si
vede, perché la sequenza lunga non ha un resto che compaia da solo.
La prova A sostiene allo stesso modo *shallow* e *coral*. Non
separa una proprietà da un nome usato come modificatore.

**Condizioni.** Il conto è mio e approssima le viste. Una classe
diversa per *first*, *ago* o *exist* nel turno vivo cambia la terza
tabella. La prova B è una regolarità dell'inglese con eccezioni
note, come *sports car*. In questo testo non ne ho trovate. La
prova A sostiene un uso e non una classe. *Water* è testa in
*deep water* e prefisso in *cold water coral reefs*.

### Le due prove sugli elenchi del testo

Prendo cinque elenchi del testo che finiscono con più di una
parola e che so descrivere con `x1 … xn H`. Nel secondo considero
*other* come ultima voce e *cnidarians* come `H`. Nel quinto le
voci e `H` hanno due parole, e la definizione del §II va allargata.

| Elenco | `n` | Letture non escluse da B | Sostegno di A | Come lo leggo io |
|---|---:|---|---|---|
| *warm, shallow, clear, sunny, and agitated water* | 5 | 1…5 | a `k ≤ 2` | 1 |
| *fish, mollusks, …, tunicates and other cnidarians* | 8 | 8 | | 8 |
| *tourism, fisheries, and shoreline protection* | 3 | 3 | | 3 |
| *the microbial and sponge reefs* | 2 | 1, 2 | | 1 |
| *deep water and cold water coral reefs* | 2 | 1, 2 | | 1 |

Nel secondo e nel terzo una voce marcata, *tunicates* e *fisheries*,
sta subito prima dell'ultima. Con l'ipotesi del suffisso tutto ciò
che precede è compiuto.

**Che cosa impedisce di fare di *fish* una proprietà dipende da
quale marca si usa.** Con la mia regola del finale *fish* non è
marcato. Lo ferma la marca delle sei voci che lo separano dalla
coda, e senza l'ipotesi del suffisso resterebbero due letture.
Con la vista della KB *fish* è marcato da un fatto dichiarato e
l'ipotesi non serve. Quel fatto però vale per ogni occorrenza. La
vista non distingue il plurale invariato dal singolare, e in
*fish stocks* escluderebbe a torto.

Nel primo elenco B tace. A sostiene *shallow*, la seconda voce, e
con l'ipotesi del suffisso sostiene tutte le letture con `k ≤ 2`.
**Non esclude le altre tre.** Per escludere `k = 3` servirebbe
mostrare che *shallow* non può stare da solo, e A non lo mostra.

Sugli ultimi due le prove tacciono. Il sostegno di A a *sponge* e
a *cold water* riguarda l'ultima voce, che condivide in ogni lettura.

Ho lasciato fuori altri elenchi. *(1997 and 2003 estimates)* ha la
stessa forma con due numeri, e `H` è per la KB una forma verbale.
Le due prove tacciono. L'elenco delle minacce ha parentesi, e
*sunscreen use* vi precede *harmful land-use practices* senza marca.
Io lo leggo separato e le prove non lo separano. *Injection wells
and cesspools* e *sea anemones and jellyfish* pongono la domanda
speculare, sulla prima parola. Non l'ho modellata.

Due elenchi decisi su cinque, entrambi per esclusione. Uno con un
sostegno parziale. Due intatti. Non ho trovato nel testo una
sequenza o un elenco che contraddica B o l'ipotesi del suffisso.

## IV. Che cosa decide di *warm*?

Per l'impegno di trovare **una lettura sostenuta** bastano
`k = 1` e `k = 2`. Le altre restano non escluse. Fra le due
sostenute la differenza è una sola parola.

| Fonte | Che cosa dà per *shallow* | Che cosa dà per *warm* |
|---|---|---|
| Prova A nel testo | *shallow coral reefs* | Niente |
| [Contrari](../../kb/machinery/lexical-relations.p0#L231) e una sequenza del testo | `opposite(deep, shallow)` e *deep water* | `opposite(cold, hot)` e *cold water*. *Warm* non è in nessuna coppia |
| Classe dichiarata | Nessuna | Verbo |
| Posto nella frase | Dopo una virgola | Subito dopo *in*, un [posto di nome](../../kb/core/input-structure.p0#L507) |

La seconda riga è una proposta mia. Due contrari stanno sulla
stessa scala e possono occupare lo stesso posto davanti a un nome.
Con questa regola *shallow* avrebbe un secondo sostegno,
indipendente dal primo e relativo proprio a *water*. Per *warm*
manca un fatto. La [lezione parlata](../../kb/core/lexicon.p0#L3593)
che scrive un contrario esiste. Una frase vera che collochi *warm*
fra *cold* e *hot* darebbe a `k = 1` un sostegno che il testo da
solo non offre. La regola che lo usa resta da giustificare.

Senza quella lezione che cosa si può concludere? Applico la
[distinzione del capitolo 60](2026-12-13-quando-basta-una-parte.md#iii-il-circuito-che-sostiene-e-quello-che-esclude).

- **Sostegno a `k = 1`.** Nessuno diretto per *warm*. Solo l'ipotesi
  che le voci di un elenco facciano lo stesso lavoro.
- **Esclusione di `k = 2`.** In quella lettura *warm* è un nome di
  luogo, da solo dopo *in*. La KB non ha una lettura nominale di
  *warm*. È un'assenza. Vale come esclusione solo per chi sa di
  conoscere tutti i nomi, e il nome nudo per esclusione del §I
  dice il contrario.

**Lo [stato fermo](2026-12-14-lo-stato-fermo.md) su questo turno
conserva dunque una doppia lettura.** Quattro proprietà dell'acqua
sono sostenute, per *shallow* da una prova e per le tre che la
seguono dall'ipotesi del suffisso. *Warm* resta fra proprietà e
luogo. Una risposta che dica le cinque parole è corretta in
entrambe le letture alla domanda 20 e solo in una alla 52. Questo
è il mio giudizio. Il [banco](2026-12-14-dove-finisce-il-gruppo.md#due-modi-di-mentire-sul-taglio)
accetta una parola sola in entrambi i casi.

Un LLM non resta in dubbio su *warm*. Ha incontrato *warm water*
molte volte. La differenza con parrot0 su questa frase si riduce
a un sostegno di frequenza per una parola. Il resto della lettura
si ricava dal testo e da un'ipotesi dichiarata.

## V. La stessa forma con due verbi

> … corals secrete hard carbonate exoskeletons that support and protect the coral.

Due voci, *support* e *protect*, e una coda, *the coral*. La
domanda è la stessa. *Support* condivide l'oggetto oppure sta da
solo? Le [domande 18 e 19](../../tests/fixtures/prose/ladder/r300.q#L18)
chiedono che cosa protegge e che cosa sostiene i coralli.

**Qui un lettore esiste già, ed è scritto su questa frase.** Il
[taglio dei predicati coordinati](../../src/brain/99-registry.c#L7103)
è in C. Distribuisce soggetto e oggetto quando una congiunzione sta
fra due forme di verbi di relazione e un oggetto segue la seconda.
Le due classi le dice la KB. La decisione è presa per forma. La
[valenza dichiarata](../../kb/core/english-grammar/verbs.p0#L177)
dei due verbi non viene consultata.

| | Elenco di verbi, oggi | Elenco di proprietà, nel §III |
|---|---|---|
| Che cosa si condivide | L'oggetto a destra | La testa a destra |
| Chi decide | La forma, due verbi attorno a una congiunzione | Un conto sulle sequenze |
| Che cosa potrebbe escludere | Un oggetto proprio dopo il primo verbo | La marca del plurale |
| Dove sbaglierebbe la sola forma | Un primo verbo usato senza oggetto | *Tourism, fisheries, and shoreline protection* |

**La forma sola basta per i verbi di questa frase e non per i
nomi.** Una regola «le voci condividono la coda» darebbe
*tourism protection*. Sui cinque elenchi del §III sbaglierebbe
due volte, proprio dove B esclude. Per i verbi la prova
corrispondente a B sarebbe la valenza. Un verbo intransitivo prima
di *and* non ha un posto da riempire. La KB la dichiara e il
taglio non la legge.

Una [vista per due oggetti coordinati](../../kb/core/input-structure.p0#L610)
esiste nella KB ed è già comparsa nei capitoli 70–74. Per due
verbi la distribuzione avviene fuori dalle viste.

## VI. *Other*

> … including fish, mollusks, worms, crustaceans, echinoderms, sponges, tunicates and other cnidarians.

La prova B chiude ogni voce. Resta *other*. La parola è una
[stopword](../../kb/core/lexicon.p0#L1232) e una parola funzionale
non entra in nessuna entità. La KB ne ha però una lettura
dichiarata. [`noun_feature(other, reference, contrast_set)`](../../kb/core/english-grammar/nominals.p0#L475)
dice che la parola rimanda a un insieme di confronto. Accanto ci
sono *another*, *same* e *such*. **Il posto aperto ha già un nome.
Non ho trovato chi lo consumi nella formazione dell'elenco.**

*Other* chiede un termine di confronto. Ci sono due posti dove
cercarlo.

| Dove guarda *other* | Che cosa ne segue | Che cosa dice il testo |
|---|---|---|
| Alle voci dell'elenco | I sette animali sono cnidari | Niente. Sarebbe una notizia nuova |
| Ai coralli, soggetto del brano | Nei reef vivono altri cnidari oltre ai coralli | La [quarta frase](../../tests/fixtures/prose/ladder/r300.txt) mette il corallo fra i Cnidaria, con anemoni e meduse |

Il testo offre alla seconda lettura un fatto proprio, a patto di
un ponte che assumo io. La quarta frase dice *Cnidaria*, l'elenco
dice *cnidarians*, e nessuna regola di forma che ho letto lega le
due parole. La prima lettura chiede di credere una cosa che il
testo non dice altrove.
Dal testo solo non si può escluderla. Io so da fuori che i pesci
non sono cnidari.

La [domanda 57](../../tests/fixtures/prose/ladder/r300.q#L57)
chiede *what other cnidarians live in coral reefs?* Il banco
accetta *tunicates*, *sponges*, *echinoderms* oppure l'eco *other
cnidarians*. Tre alternative su quattro presuppongono la prima
lettura. Una risposta che seguisse la seconda direbbe che il brano
non li nomina e che fra i cnidari cita anemoni e meduse. Il
[controllo](../../scripts/prose-probe.sh#L263) cerca una
sottostringa. Darebbe il punto solo se la risposta ripetesse le
parole *other cnidarians*, per l'eco e non per il contenuto.

## VII. Che cosa controllare su un turno

Tre previsioni, ciascuna leggibile con [`/debug`](../../CLAUDE.md)
dopo la lettura della frase indicata. Sono previsioni dalle
clausole lette. Un altro esito dice quale via ho trascurato.

1. Dopo la frase sull'acqua, fra le entità ci sono *best*,
   *shallow*, *clear* e *sunny* come nomi isolati? *Warm* resta non
   letta? La proposizione registrata è `grow(reefs, best)`?
2. Dopo la frase su *deep water and cold water coral reefs*, esiste
   un'entità che contiene *exist*? La [domanda 58](../../tests/fixtures/prose/ladder/r300.q#L58)
   la interroga.
3. Alla domanda 57, la risposta nomina animali dell'elenco? Se sì,
   da quale via viene, visto che *other* non entra in nessuna entità?

Due variazioni per il [criterio trasversale](../../TODO_TEORY.md#5-come-valutare-e-conservare-i-progressi).

- **Rende necessario un passo prima superfluo.** Sostituisco *shallow*
  con una parola che il testo non usa altrove. La prova A tace su
  tutte le voci. Nessuna lettura ha più un sostegno e la domanda 52
  non ha una risposta sostenuta oltre *agitated*.
- **Lascia intatta la decisione.** Scambio *clear* e *sunny*. Le
  due prove e l'ipotesi sostengono le stesse due letture. Scambiare
  *warm* e *shallow* invece cambia l'esito. Il sostegno passa alla
  prima voce e la lettura sostenuta è una sola.

L'ultima osservazione è una previsione sgradevole. **L'ordine delle
voci decide se la lettura si chiude.** Nell'inglese l'ordine di
aggettivi coordinati non cambia il senso. Una teoria che ne dipende
ha nell'ipotesi del suffisso il punto da rivedere per primo.

## Dove resta una scelta di chi scrive

- L'ipotesi del suffisso, e con essa il passaggio da `2^(n-1)` a
  `n` letture.
- Le due prove. Le ho cercate io fra le regolarità delle sequenze,
  e la prima riprende un'idea che la serie aveva già. Il conto
  mostra che sono calcolabili sul testo, non che parrot0 le
  formerebbe.
- La marca del plurale come finale in *-s*, diversa dalla vista
  della KB, e l'oggetto contato, più largo della sequenza del motore.
- Il ponte fra *Cnidaria* e *cnidarians*.
- La regola sui contrari del §IV.
- La descrizione di cinque elenchi con la forma `x1 … xn H`, e
  l'esclusione di quello con le parentesi.
- La lettura di *other* riferita ai coralli come lettura sostenuta.

**Prossima domanda.** *Other*, *such*, *the same*, *another* hanno
nella KB una lettura che nomina il loro posto aperto. Nella frase
sui coralli quel posto non raggiunge l'elenco. Un LLM lo usa per
decidere di che cosa parla l'elenco. Chi dovrebbe consumare
`contrast_set`, e come si cercano i candidati fra le voci vicine
e il tema del brano? La domanda 57 e la quarta frase del testo
sui coralli danno il caso da controllare.

## Che cosa è cambiato rispetto alla prima stesura

Una revisione indipendente ha rifatto i conti e riletto le clausole.

- **Corretto.** *Fish* è marcato dalla vista della KB per un fatto
  dichiarato. La prima stesura diceva che solo l'ipotesi del
  suffisso lo fermava. Vale per la mia regola del finale.
- **Corretto.** Per due verbi coordinati un lettore esiste, in C,
  e decide per forma. La prima stesura diceva di non averlo trovato
  e attribuiva la decisione alla valenza. Il §V è riscritto.
- **Corretto.** La prova A sostiene e non esclude. La prima stesura
  la usava per passare da cinque letture a due.
- **Corretto.** *Other* ha una lettura dichiarata, `contrast_set`.
  La prima stesura diceva che non lasciava traccia.
- **Corretto.** Le ultime parole marcate sono 23 e non 22.
  Mancava *species*.
- **Ridimensionato.** Il candidato verbo dopo il taglio vale una
  volta su tre. Il banco darebbe il punto alla domanda 57 per
  l'eco. Il legame fra *Cnidaria* e *cnidarians* è un'assunzione.
- **Aggiunto.** La via degli elenchi di oggetti e la previsione
  `grow(reefs, best)`. Le altre cose che la KB sa delle parole
  dell'elenco. Gli elenchi lasciati fuori. Il rimando al testo
  sulle cornici frequenti.
