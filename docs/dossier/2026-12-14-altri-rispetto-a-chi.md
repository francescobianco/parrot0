# 77. Altri rispetto a chi?

> **Che cosa afferma una frase quando dice *other*? Chi dovrebbe
> leggere il posto aperto che la KB ha già nominato, e come si
> cercano i suoi candidati?**

> … including fish, mollusks, worms, crustaceans, echinoderms, sponges, tunicates and other cnidarians.

> Fungi, earthworms, and other detritivores further break up the organic material.

Le due frasi hanno la stessa coda. Dalla seconda un lettore impara
che i lombrichi sono detritivori. Dalla prima non deve concludere
che i pesci siano cnidari. Che un LLM faccia entrambe le cose è una
mia attesa, non un campione. La parte accertata è un'altra. La
parola che fa la differenza è la stessa, e parrot0 oggi la scarta
alla formazione delle entità in entrambe. Il [capitolo 76, §VI](2026-12-14-di-chi-e-l-ultima-parola.md#vi-other)
ha lasciato qui la domanda.

> **Statuto.** Lettura statica a `54d22ed3`, profilo [agi](../../kb/profiles/agi.p0).
> Non ho eseguito parrot0. I conti sono sui 31 testi della
> [scala di prosa](../../tests/fixtures/prose/ladder/). La
> classificazione delle occorrenze è una lettura mia e lo dico dove
> pesa. Ho cercato i consumatori nella KB e nel C del registro.

## I. Dove sta *other* oggi

| Che cosa ne dice la KB | Dove | Chi lo legge |
|---|---|---|
| È una stopword, quindi una parola funzionale | [lexicon.p0](../../kb/core/lexicon.p0#L1232) | Per la via delle entità, la [prova del nome nudo](../../kb/core/input-structure.p0#L254), che la esclude. Le stopword hanno molti altri lettori |
| *Other* rimanda a un insieme di confronto | [`noun_feature(other, reference, contrast_set)`](../../kb/core/english-grammar/nominals.p0#L475) | La vista [`token_noun_feature`](../../kb/core/english-grammar/reading.p0#L203), che nessuno interroga |
| È una determinazione aggiuntiva | [`expression_reading("other", …)`](../../kb/core/english-grammar/function-words.p0#L76) | [`grammatical_cue`](../../kb/core/english-grammar/reading.p0#L194). Nessuna regola chiede il tipo `determination`. Lo attraversano i lettori generici e l'ispettore |
| *Another* innesca una presupposizione | [`presupposition_trigger_additive`](../../kb/core/english-grammar/discourse.p0#L257) | [`scope_requirement`](../../kb/core/english-grammar/reading.p0#L264), perché quel tipo prende portata |
| *Other than* segna un'esclusione | [grammar.p0](../../kb/core/grammar.p0#L308) | Il lettore delle esclusioni, poche righe sotto |
| *The other one* è un riferimento dimostrativo | [discourse.p0](../../kb/core/discourse.p0#L342) | Il dialogo, fra le cose di cui si sta già parlando |

Per *another* il tratto del nome è `additional` e non `contrast_set`.
La KB divide dunque il significato in due modi, per parola e per
file. *Another* è nella famiglia degli inneschi di presupposizione.
*Other* no. Un consumatore di quella famiglia [esiste](../../kb/core/user-situations.p0#L1349)
per un altro innesco, il cambiamento di stato. *Other than* ha già
una lettura di sottrazione. **A *other* da solo manca la riga che lo
metta fra gli inneschi, e a tutti manca chi porti la presupposizione
a una proposizione.**

**Che cosa scrive oggi la frase sui coralli.** L'[apertura con
*including*](../../src/brain/99-registry.c#L6710) forma una seconda
proposizione con il sintagma prima della virgola come soggetto e
il verbo che la [KB dichiara](../../kb/core/grammar.p0#L4684). La
[via degli elenchi](../../kb/core/input-structure.p0#L996) distribuisce
sugli oggetti. La frase ricomposta contiene ancora *other*, che
cade dopo, alla prova del nome nudo. La previsione è `includes`
fra *marine species* e *fish*, e così fino a *cnidarians*.

**Scartare *other* qui non scrive niente di falso.** Le specie
marine dei reef comprendono dei cnidari in entrambe le letture del
76. Si perde una cosa sola, il rapporto fra l'ultima voce e le altre.
La perdita si vede su una domanda.

La [domanda 57](../../tests/fixtures/prose/ladder/r300.q#L57) chiede
*what other cnidarians live in coral reefs?* Senza *other* diventa
«quali cnidari vivono nei reef». Una risposta sostenuta dal testo
sarebbe allora il corallo stesso. È proprio ciò che *other* toglie.
**Nella domanda la parola è una sottrazione.** Chi la scarta
risponde con il termine di confronto. La [domanda 20 di r340](../../tests/fixtures/prose/ladder/r340.q#L20),
*what other materials can be heated to produce charcoal?*, ha la
stessa forma. Senza *other* la risposta più vicina è il legno.

## II. Che cosa afferma *other N*

Scrivo `C` per l'insieme di confronto e `N` per il nome che segue.

| Parte | Contenuto | Statuto |
|---|---|---|
| Affermata | Qualcosa che è `N` e non sta in `C` fa ciò che dice la frase | Si può credere o no |
| Presupposta | Ogni membro di `C` è un `N` | Data per nota da chi scrive |
| Lasciata aperta | Chi sta in `C` | Da trovare |

La seconda riga genera un sottoproblema per ogni candidato. *È un
`N`?* Tre esiti, nei termini del [pilastro](../../TODO_TEORY.md#0-come-un-problema-dirige-lattenzione).

- **Sostenuto.** La KB o il testo lo dicono già. Il candidato entra
  in `C` senza credere niente di nuovo.
- **Escluso.** La KB sa che è un'altra cosa, incompatibile con `N`.
  Il candidato esce.
- **Aperto.** Nessuna delle due. Accettare il candidato significa
  imparare che è un `N`, sulla parola di chi scrive.

Il terzo esito è il modo in cui un testo insegna una tassonomia
senza enunciarla. *Earthworms* diventa un detritivoro perché sta
davanti a *and other detritivores*.

**Questo non è nuovo nella serie.** Il [capitolo 34](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md)
ha già l'accomodamento come formazione (§3), le forme che rivelano
una relazione senza enunciarla (§9, con Hearst) e l'avvertenza che
un presupposto falso si legge come uno vero (§8). Nella sua tabella
dei segnali manca *other*. Qui aggiungo quella riga e un conto.

## III. Dove si trova il termine di confronto

Ho contato tutte le occorrenze di *other* e *another* nei 31 testi.

| Forma | Occorrenze |
|---|---:|
| Reciproco, *each other* e *one another* | 2 |
| Dopo una congiunzione, `x1 … xn and/or (an)other N` | 12 |
| Altrove | 24 |
| **Totale** | **38** |

In una delle dodici, *iron and carbon and often other elements*,
un avverbio sta fra la congiunzione e *other*.

Un'altra forma attraversa la tabella. In nove occorrenze, una delle
dodici e otto delle altre, *other N* è seguito da *such as*,
*including* o *e.g.* e da esempi. *Other hydraulic cements, such as
calcium aluminate cement*. Lì l'appartenenza degli esempi a `N` è
affermata. È il caso più a portata di mano e ha già un lettore.
L'[apertura](../../kb/core/grammar.p0#L4684) scrive `includes` fra
`N` e l'esempio. Non ho trovato una regola che porti da `includes`
all'appartenenza.

Nelle 24 «altrove» il termine di confronto non è un elenco. Nella
mia lettura è il soggetto della frase, come in *they collide with
other droplets*, un gruppo precedente della stessa frase, come in
*from one location … to another location*, o una frase prima, come
in *The only other domesticated species*. In due casi è la Terra e
la frase non la nomina. Non le conto oltre. Qui interessa la forma
a elenco, dove il candidato è a portata di mano.

### Le dodici occorrenze a elenco

Come nel [76, §II](2026-12-14-di-chi-e-l-ultima-parola.md#ii-quante-letture-ha-un-elenco-che-finisce-con-due-parole)
una lettura è un numero `k`. Le voci da `k` a `n` stanno in `C`.
Con `k = n + 1` nessuna voce ci sta e il termine di confronto è
fuori dall'elenco. Sono `n + 1` letture. L'ipotesi del suffisso è
di nuovo mia.

| Testo | Voci, poi `N` | `n` | `k` nella mia lettura |
|---|---|---:|---:|
| [r100](../../tests/fixtures/prose/ladder/r100.txt) | *metal, glass*, materials | 2 | 1 |
| [r200](../../tests/fixtures/prose/ladder/r200.txt) | *the moon*, celestial object | 1 | 1 |
| [r300](../../tests/fixtures/prose/ladder/r300.txt) | *fish, …, tunicates*, cnidarians | 7 | 8 |
| [r320](../../tests/fixtures/prose/ladder/r320.txt) | *fungi, earthworms*, detritivores | 2 | 1 |
| [r320](../../tests/fixtures/prose/ladder/r320.txt) | *food*, compostable materials | 1 | 1 |
| [r340](../../tests/fixtures/prose/ladder/r340.txt) | *wood*, animal and plant materials | 1 | 1 |
| [r395](../../tests/fixtures/prose/ladder/r395.txt) | *bricks, tiles*, masonry units | 2 | 1 |
| [r440](../../tests/fixtures/prose/ladder/r440.txt) | *Sears, Roebuck and Co.*, mass merchandisers | 1 | 1 |
| [r440](../../tests/fixtures/prose/ladder/r440.txt) | *gut, Perlon*, synthetic | 2 | 2 |
| [r464](../../tests/fixtures/prose/ladder/r464.txt) | *watches*, timepieces | 1 | 1 |
| [r485](../../tests/fixtures/prose/ladder/r485.txt) | *a front, shortwave trough*, system | 2 | 1 |
| [r497](../../tests/fixtures/prose/ladder/r497.txt) | *iron, carbon*, elements | 2 | 1 |

In dieci casi su dodici tutte le voci stanno in `C`. In uno, le
corde del violino, solo l'ultima. Il budello non è sintetico. In
uno, i coralli, nessuna.

Il revisore contesta *fungi*. Nell'uso corrente i funghi sono
decompositori e si distinguono dai detritivori. Con quella lettura
r320 ha `k = 2` e i casi interi sono nove. È la stessa specie dei
coralli. Chi scrive presuppone, e chi legge non può controllare.

*Sears, Roebuck and Co.* è un nome solo con una virgola e una
congiunzione dentro. Chi dividesse le voci alla virgola ne
troverebbe tre. È la specie del [75, §III](2026-12-14-dove-finisce-il-gruppo.md#due-modi-di-mentire-sul-taglio),
il segno che appartiene al gruppo.

### Due modi di imparare dalla presupposizione

Confronto due condotte sulle dodici occorrenze. Conto le
appartenenze «`x` è un `N`» che ciascuna scriverebbe e quante sono
vere nella mia lettura. Tratto *Sears, Roebuck and Co.* come una
voce.

| Condotta | Che cosa scrive | Vere | False |
|---|---|---:|---:|
| Larga, `k = 1` | Ogni voce è un `N` | 16 | 8 |
| Stretta, `k = n` | Solo l'ultima voce è un `N` | 11 | 1 |
| Nessuna, lo stato di oggi per questa forma | Niente | 0 | 0 |

Con *fungi* fuori la condotta larga dà 15 vere e 9 false.

Le otto false della condotta larga sono il budello e i sette
animali dei reef. L'unica falsa della stretta è *tunicates*. La
stretta rinuncia a cinque appartenenze vere. *Metal*, *fungi*,
*bricks*, *a front* e *iron*.

Nel [capitolo 64](2026-12-13-scegliere-come-imparare.md) il
prudente non afferma niente sul mondo, non si può smentire e costa.
Qui il prudente è la terza riga. Le prime due sono due gradi di
ardito. **Nessuna delle due è sicura sui coralli.**

Lo stato di oggi, per le appartenenze presupposte, non sbaglia mai
e non impara niente. Almeno tre domande del banco chiedono proprio
un'appartenenza che viene da lì. La [79 di r440](../../tests/fixtures/prose/ladder/r440.q#L79)
chiede quale grande distributore vendesse i violini e accetta
*sears*. La
[53 di r440](../../tests/fixtures/prose/ladder/r440.q#L53) chiede
che cosa sia il Perlon e accetta *synthetic*. La [74 di r464](../../tests/fixtures/prose/ladder/r464.q#L74)
chiede come si chiamano i segnatempo che si portano addosso e
accetta *watches*. Altre vie possono arrivarci. Per la via che ho
letto il fatto non esiste.

## IV. Che cosa può escludere

Un candidato sostenuto fuori dall'elenco non toglie quelli dentro.
Sugli orologi il [testo](../../tests/fixtures/prose/ladder/r464.txt)
ha già detto che un orologio senza suoneria si chiamava *timepiece*.
C'è un candidato esterno con un sostegno. Eppure *watches* sta in
`C`. L'esempio è imperfetto. Il testo dice subito dopo che quella
distinzione non si fa più, e la frase sugli orologi da polso usa il
senso largo della parola.

**Solo un'esclusione toglie una voce.** Sui coralli serve sapere
che una voce non è un cnidario.

| Che cosa sa la KB | Dove | Che cosa ne segue |
|---|---|---|
| `is_a(fish, vertebrate)` | [world-facts.p0](../../kb/core/world-facts.p0#L1612) | Niente da solo |
| `incompatible(fish, mammal)`, `incompatible(fish, bird)` | [meta.p0](../../kb/core/meta.p0#L154) | Le incompatibilità sono coppie dichiarate. Nessuna nomina i cnidari |
| Le classi incompatibili | [derivation.p0](../../kb/core/derivation.p0#L363) | C'è la coppia dichiarata e un [rilevatore a posteriori](../../kb/core/derivation.p0#L424), dopo che un fatto di classe è stato scritto |
| *Cnidarian* | Non è nella KB | Nessun fatto può escludere o sostenere |

Due lezioni vere servirebbero, «i cnidari sono invertebrati» e
«niente è insieme vertebrato e invertebrato». La [forma parlata](../../kb/core/derivation.p0#L367)
per la seconda esiste, con l'articolo *a* scritto nel testo, quindi
non per *an invertebrate*. La classe `invertebrate` è [già nella KB](../../kb/core/world-facts.p0#L1646).
**Anche con le due lezioni l'esclusione non segue.** Le coppie
incompatibili valgono fra le classi dichiarate, e non ho trovato
il passo che le eredita lungo `is_a` né una prova su un candidato
prima che il fatto sia scritto.

Supponiamo quel passo. *Fish* esce da `C`. Con l'ipotesi del
suffisso cade `k = 1` e restano sette letture. **Per arrivare a
`k = 8` bisogna escludere *tunicates*, la voce più vicina.** È un
fatto raro. Parrot0 dovrebbe riceverlo.

L'ipotesi del suffisso qui è più debole che nel 76. Là aveva un
argomento di sintassi. Per l'appartenenza a una classe non ne ho
uno. Senza l'ipotesi le letture sono `2^7`, ed escludere *fish* le
dimezza soltanto.

Lo [stato fermo](2026-12-14-lo-stato-fermo.md) di parrot0 su questa
frase, anche dopo le due lezioni, resta dunque plurale. Le voci
vicine alla coda sono cnidari **per proposta del testo**, con
origine nella presupposizione. *Fish* è escluso. Il corallo è un
candidato sostenuto, a patto del ponte fra *Cnidaria* e
*cnidarians* che il 76 ha già segnato come assunzione.

La risposta alla domanda 57 che conserva questo stato dice tre
cose. Il brano mette fra i cnidari anemoni e meduse. Elenca altri
animali davanti a *other cnidarians* senza dire quali lo siano.
I pesci non lo sono. Non risponde davvero alla domanda. Il testo
non dice che anemoni e meduse vivano nei reef. Il [controllo del banco](../../scripts/prose-probe.sh#L263)
le darebbe il punto per l'eco delle due parole, purché la frase
non somigli a una resa, che il controllo riconosce prima.

## V. Chi dovrebbe leggere il posto aperto

Ricavo i requisiti dal conto, prima di guardare dove metterli.

1. **La parola deve sopravvivere fino alla proposizione.** Oggi
   esce alla formazione delle entità. Serve che l'entità che la
   segue porti con sé «con un insieme di confronto aperto».
2. **I candidati vengono dalla forma.** Per le dodici occorrenze
   a elenco sono le voci prima della congiunzione, dalla più vicina.
   Per le altre ventiquattro il soggetto, i gruppi precedenti, le
   frasi prima.
3. **Ogni candidato apre la domanda «è un `N`?»** con i tre esiti
   del §II.
4. **Un'appartenenza accettata resta una proposta con la sua
   origine.** Se una lezione successiva esclude la voce, si ritira
   quella sola. Le appartenenze delle altre voci hanno la stessa
   origine e vanno riesaminate. Quelle sostenute da un fatto
   indipendente restano.

I primi tre hanno già un pezzo nella KB. La vista sul token dà il
tratto. La [via degli elenchi](../../kb/core/input-structure.p0#L996)
dà le voci quando sono oggetti di un verbo, due casi su dodici.
Negli altri l'elenco è soggetto o segue una preposizione, e non ho
trovato una vista. Le [classi incompatibili](../../kb/core/derivation.p0#L363)
danno la coppia e non la prova su un candidato. **Manca il
passaggio che li collega.** È lo
stesso difetto del 76, §I. Il sapere c'è e non raggiunge la lettura.

Per il quarto requisito il [capitolo 34, §3](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md)
e il [capitolo 63](2026-12-13-ricordare-per-correggersi.md) hanno
già detto che cosa occorre ricordare. Qui si aggiunge un caso.
Una sola parola funzionale è l'origine di più fatti insieme.

### *Another* in posizione di predicato

> Scoria is another vesicular volcanic rock that differs from pumice …

> Grout is another material associated with concrete and cement.

Qui la frase afferma che il soggetto è un `N` e presuppone che un
`N` sia già in gioco. Il termine di confronto è il tema del brano,
la pomice nel primo e la malta nel secondo. Sono due appartenenze,
una affermata e una presupposta. I requisiti sono gli stessi. Cambia
il punto 2. I candidati vengono dal discorso e non da un elenco.

Nei 31 testi *such* da solo compare tre volte e *the same* una.
Hanno nella KB i tratti [`identity` e `kind_anaphora`](../../kb/core/english-grammar/nominals.p0#L476),
e *such* ha anche una lettura di identità fra le espressioni. *Such
N* presuppone che l'antecedente sia un `N`, come in *such processes*
dopo frane e colate. Condivide quindi i primi tre punti. Non ha la
sottrazione. Su *the same* resta una congettura.

## VI. Che cosa controllare su un turno

1. Dopo *Fungi, earthworms, and other detritivores further break
   up the organic material*, la KB sa che cosa sia un lombrico?
   La previsione è no. La [domanda 46 di r320](../../tests/fixtures/prose/ladder/r320.q#L46)
   non lo chiede. Una domanda «what are earthworms?» lo chiederebbe.
2. Alla [53 di r440](../../tests/fixtures/prose/ladder/r440.q#L53),
   *what is perlon?*, da quale via viene la risposta, se viene?
3. Alla [57 di r300](../../tests/fixtures/prose/ladder/r300.q#L57),
   la risposta è il corallo, cioè il termine che *other* toglie?

Due variazioni per il [criterio trasversale](../../TODO_TEORY.md#5-come-valutare-e-conservare-i-progressi).

- **Rende necessario un passo prima superfluo.** Aggiungo al brano
  sui violini la domanda «is gut synthetic?». Con la condotta larga
  la risposta è sì ed è falsa. L'esame della voce lontana diventa
  necessario.
- **Lascia intatta la decisione.** Tolgo *tunicates* dall'elenco
  dei reef. L'ultima voce diventa *sponges* e ogni conto del §IV
  resta com'è, con una voce in meno.

## Dove resta una scelta di chi scrive

- La lettura di ciascuna delle 38 occorrenze, e il valore di `k`
  nelle dodici a elenco.
- L'ipotesi del suffisso, estesa qui a `k = n + 1` e senza
  l'argomento che aveva nel 76.
- Ciò che attribuisco a un LLM. Non ho un campione.
- Le due condotte del §III. Ce ne sono altre, per esempio fermarsi
  alla prima voce esclusa.
- Le due lezioni del §IV e il passo di eredità che suppongo.
- I quattro requisiti del §V. Dicono che cosa serve e non dove
  scriverlo.

**Prossima domanda.** La frase sui coralli lascia uno stato plurale
che nessuna prova del testo chiude. Chi possiede il fatto raro lo
chiude. Chi non lo possiede può dirlo o chiederlo. Parrot0 ha già
una [condotta per ciò che resta aperto](2026-12-14-lo-stato-fermo.md).
Quale domanda chiude più letture con una sola risposta? Il [28](2026-12-13-quale-esperienza-cercare.md)
e il [74, §III](2026-12-14-quale-legame-verificare.md) hanno già
il criterio. Sui coralli, con l'ipotesi del suffisso, «are tunicates
cnidarians?» con un no chiude sette letture e con un sì nessuna.
Domina ogni domanda su un'altra voce, quindi lì non c'è scelta. La
scelta nasce senza l'ipotesi, o fra una voce dell'elenco e un
candidato esterno. Quello è il caso da controllare.

## Che cosa è cambiato rispetto alla prima stesura

Una revisione indipendente ha rifatto i conti e cercato i
consumatori nella KB e nel C.

- **Corretto.** *Another* è dichiarato innesco di presupposizione e
  quel tipo ha un lettore. La prima stesura conosceva due letture e
  diceva che nessuna arrivava a qualcuno. Il difetto è più stretto.
  *Other* manca da quella famiglia.
- **Corretto.** Lo stato di oggi non impara le appartenenze
  presupposte. Per la forma *other N such as …*, nove occorrenze,
  un lettore scrive già `includes`. La prima stesura la ignorava.
- **Corretto.** Le due lezioni non bastano a escludere *fish*. Manca
  l'eredità dell'incompatibilità lungo `is_a`. La forma per insegnare
  un'incompatibilità invece esiste.
- **Corretto.** Il prudente del capitolo 64 corrisponde alla condotta
  che non scrive niente, non a quella stretta.
- **Riconosciuto.** Accomodamento e forme di Hearst erano nel
  capitolo 34. Il criterio per scegliere una verifica era nel 28 e
  nel 74.
- **Ridimensionato.** *Fungi* fra i detritivori è contestabile.
  L'esempio degli orologi è imperfetto. La via degli elenchi copre
  due casi su dodici. L'ipotesi del suffisso qui non ha un argomento.
  Il comportamento dell'LLM è un'attesa.
- **Aggiunto.** *Other than*, le domande 20 di r340 e 79 di r440,
  i conti su *such* e *the same*.
