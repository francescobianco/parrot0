# 74. Quale legame verificare per primo?

> **Una volta generate più strutture compatibili, quale prova indipendente
> permette di preferirne una o impone di tenerne aperte due?**

Nel [brano sull'erosione](../../tests/fixtures/prose/ladder/r420.txt)
la frase da capire è questa.

> Off-site effects include sedimentation of waterways and eutrophication
> of water bodies, as well as sediment-related damage to roads and houses.

Voglio sapere se l'autore elenca anche il danno fra gli effetti.
**Una strategia ottima comincia dall'eutrofizzazione.**
Serve capire se è già nell'elenco. Il danno potrebbe entrare per
la stessa via. Nella partita qui sotto partire da quella domanda
costa al massimo due verifiche. Partire dal legame diretto del
danno con la prima voce può costarne tre.

Questo risultato riguarda una famiglia di letture e un mezzo preciso
per interrogarle. Ricavo la famiglia, le mosse e il conto. Poi tolgo
una delle fonti di prova. Una mossa che sembrava ottima costa di più
perché la fonte serviva **al passo successivo**.

> **Statuto.** Deduzione su carta e lettura dei sorgenti a `cf85f59d`.
> Ho fornito la divisione iniziale in gruppi, le regole del modello,
> la domanda e le capacità attribuite alla fonte ipotetica. I dati
> del progetto consentono di controllare solo una parte delle premesse.
> Nessuna esecuzione di parrot0.

## I. Dalla coppia a un albero di legami

Tengo insieme le parole di ciascun gruppo. Uso intervalli in byte
della frase originale, zero all'inizio di *Off-site*, estremo destro
escluso. `[0,16)` è il soggetto, `[17,24)` è *include*. Registro
separatamente la virgola a 86 e il punto a 142. Non uso la virgola
per decidere un attacco.

| Gruppo | Testo | Intervallo | Collegamento che lo precede |
|---|---|---|---|
| S | sedimentation | `[25,38)` | *include* |
| W | waterways | `[42,51)` | *of* `[39,41)` |
| E | eutrophication | `[56,70)` | *and* `[52,55)` |
| B | water bodies | `[74,86)` | *of* `[71,73)` |
| D | sediment-related damage | `[99,122)` | *as well as* `[88,98)` |
| R | roads | `[126,131)` | *to* `[123,125)` |
| H | houses | `[136,142)` | *and* `[132,135)` |

Il [72](2026-12-14-il-generatore-delle-mosse.md) apre un uso di
un valore. Il [73](2026-12-14-la-contromossa-dell-ignoto.md)
lo fa con il punto da cui ripartire dopo il connettivo. Qui apro
**da chi si riceve il ruolo**. Nella [coppia della KB](../../kb/core/input-structure.p0#L976)
i due oggetti ricevono la stessa relazione e lo stesso soggetto.
Potrebbe esserci un altro posto da cui ereditarli. *Houses* può
continuare il gruppo di *roads*, a sua volta introdotto da *to*.

Per ogni gruppo `X` dopo il primo lascio libero un posto `p(X)` per
il gruppo a cui si lega. Come si rappresenta quel posto?
Riprendo la disposizione del §III del 73.

```text
input_node_before(T,Y,I)
grammatical_cue(input(T),span(I,J),coordination,conjunction)
input_node_before(T,J,X)
```

Qui `T` è il turno, `I,J` sono i nodi estremi del connettivo.
Sul lato sinistro provo come `Y` ogni gruppo precedente ammesso.
Anche gli estremi dei gruppi vanno controllati per escludere
sovrapposizioni. Nel seguito della prova riprendo proprio `Y`
per cercare il ruolo da copiare. Scrivere `p(X) = Y` abbrevia
questa condivisione nel ramo. Non uso il [padre del token nella IR](../../kb/core/input-structure.p0#L76)
come se avesse già deciso a chi si lega il gruppo. Per una preposizione
posso variare allo stesso modo chi riceve il complemento.

La radice è il gruppo `S`. Dopo aver aggiunto un
gruppo posso attaccare il successivo all'ultimo, a suo padre o a uno
degli antenati fino a `S`. Per ogni possibilità ne faccio una copia.
Nella copia il cammino esposto finisce sul nuovo gruppo. Aggiungendo
`E` a `S` dopo `S,W` rimane esposto `S,E`. Aggiungendolo a `W`
rimane esposto `S,W,E`. In entrambi i casi `W` resta nella lettura.

Questa operazione enumera esattamente gli alberi ordinati in cui ogni
padre precede i figli e ciascun sottoalbero occupa gruppi consecutivi.
Rientrare sotto un gruppo già lasciato violerebbe la continuità.
Viceversa, in un albero ammesso, quando arriva un figlio il padre
è ancora sul cammino dell'ultimo gruppo. La scelta è quindi nella
lista. È una restrizione che ho introdotto io. La costruzione
del 72 può descrivere ogni singola catena finita di questi legami
positivi. Il vincolo di continuità adottato qui richiede una
giustificazione ulteriore per escludere altre letture dell'inglese.

Quanti alberi? Con un gruppo ce n'è uno. Con `n` gruppi separo
l'ultimo figlio della radice con tutto il suo sottoalbero, di
grandezza `j`. Il resto, di grandezza `n−j`, e il pezzo tolto
sono due alberi dello stesso tipo. Ogni coppia si ricompone in un
solo modo. Sommando i prodotti per `j` da 1 a `n−1` ottengo
`1, 1, 2, 5, 14, 42, 132`. Sono **132 disposizioni** di sette
gruppi. Molte suonano implausibili. Contarle serve a controllare
quale prova le esclude.

### Come ogni albero dà una previsione

In questo ramo il primo ruolo è «voce degli effetti». Per una
[preposizione](../../kb/core/grammar.p0#L204) creo il ruolo
«complemento di `p(X)` attraverso questa preposizione». Per una
[coordinazione additiva](../../kb/core/english-grammar/constructions.p0#L116)
copio il ruolo di `p(X)`, compreso l'eventuale proprietario del
complemento. Tengo comunque il legame di origine. Così `H` può
ricevere da `R` il ruolo «complemento di `D` attraverso *to*».
Se ricevesse il ruolo da `D` stesso, potrebbe finire fra gli effetti.

Le due regole di propagazione sono ipotesi. La KB offre anche
[altre letture di *to*](../../kb/core/english-grammar/function-words.p0#L571).
L'accordo sul gruppo di appartenenza lascia ancora da giustificare
il passaggio da *damage to* a «ciò che viene danneggiato». Qui
considero solo gruppi nominali, una lettura distributiva e un
unico legame entrante per gruppo. Una lettura collettiva, una
preposizione condivisa da due teste o un'altra divisione delle
parole riaprirebbero il campo.

## II. Che cosa occorre sapere del danno

Per risalire al ruolo di `D` seguo il legame aperto da *as well as*.
Se arrivo a `S` ho finito. Se arrivo a `W` o `B` trovo una
preposizione e quindi un ruolo diverso. Se arrivo a `E` devo
risalire ancora attraverso il primo *and*. `E` può ricevere il
ruolo da `S` o da `W`. La ricerca si arresta in entrambi i casi.

```text
D è una voce degli effetti  ⇔  p(D) = S
                              oppure (p(D) = E e p(E) = S)
```

Ecco una relazione che il generatore può raccogliere. È stata
ricavata seguendo i possibili fornitori del ruolo, prima di sapere
quale legame ci sia nel testo. Le due vie positive si possono
conservare come due definizioni alternative con le loro prove.
Nessuna menziona `p(B)`, `p(R)` o `p(H)`.

| `p(E)` | `p(D)` | Voci fra `S,E,D` |
|---|---|---|
| S | S | S, E, D |
| S | E | S, E, D |
| S | B | S, E |
| W | S | S, D |
| W | W | S |
| W | E | S |
| W | B | S |

**La tabella copre tutti i 132 alberi.** Se `E` si lega a `S`, il
gruppo `W` è già chiuso quando arriva `D`. È l'unica combinazione
mancante fra due possibili padri di `E` e quattro di `D`. Per provare
che ciascuna delle sette righe è possibile, basta dare a `B` come
padre `E`, a `R` il padre `D` e a `H` il padre `R`. Rimangono
esattamente i due cammini `S,E,B` e `S,W,E,B` a cui attaccare `D`.

Quindi anche se un lettore affidabile assegna già i corsi d'acqua
alla sedimentazione, i corpi idrici all'eutrofizzazione, le strade e
le case al danno, **rimangono tutte e sette le righe**. Si può
verificare il conto anche in avanti. Fissare `D,R,H` come catena
finale consente di contrarla in una foglia e lascia 14 alberi su
cinque gruppi. Fissare anche `p(B) = E` ne lascia 3 + 4.

Le prime due righe differiscono nel legame di `D` e concordano
sul ruolo. Se vale una delle due e serve solo l'elenco, si può
rispondere lasciando quel legame aperto. Per estendere a `D`
un modificatore che valesse solo nel sottoalbero di `E`, bisognerebbe
invece tornare alla differenza tra le due prove. La condizione di
arresto dipende dall'impegno.

## III. La ricerca restituisce una prima mossa

Per ogni legame `p(X) = Y` che compare in qualche albero e manca
in un altro genero la domanda «`X` si lega direttamente a `Y`?».
Suppongo una fonte che possa giudicare un legame alla volta, a costo
uno, fedelmente rispetto a uno stesso albero. La fonte risponde
soltanto a queste domande sui legami diretti.
Se la fonte sapesse giudicare direttamente
l'appartenenza all'elenco basterebbe una sola consultazione.

Alla ricerca consegno le domande ordinate per posizione di `X` e
poi di `Y`. Tratto insieme due domande che dividono le letture
negli stessi due gruppi, anche a risposte invertite, finché hanno
gli stessi costi e le stesse condizioni di accesso. L'ignoto può
restituire ogni esito ancora compatibile. Quando tutte le letture
rimaste concordano sul ruolo richiesto, il costo residuo è zero.
Altrimenti per ogni domanda considero il maggiore fra i due costi
residui e aggiungo uno. Viene scelta una domanda di costo minimo.
Se nessuna strategia garantisce il verdetto, resta il dissenso.
Una ricerca interrotta non dimostra tale impossibilità.

### Due strategie ottime

| Prima verifica | Se sì | Se no |
|---|---|---|
| `p(E) = S` | Chiedi `p(D) = B`. Solo un no dà il danno fra gli effetti. | Chiedi `p(D) = S`. Solo un sì lo dà. |
| `p(D) = E` | Chiedi `p(E) = S`. Solo un sì lo dà. | Chiedi `p(D) = S`. Solo un sì lo dà. |

Il primo piano sfrutta la chiusura di `W`. Se `E` continua l'elenco,
`D` ha tre padri possibili e solo `B` gli dà un altro ruolo. Se
`E` continua il complemento di `S`, il solo modo di entrare
nell'elenco è attaccarsi a `S`. Il secondo piano segue direttamente
la formula del §II.

**Perché due è il minimo anche sui 132 alberi?** L'ignoto può
limitarsi ai sette esempi costruiti al §II. Tutti i legami tranne
quelli di `E` e `D` sono uguali in questi esempi. Conoscere anche
per intero il padre di `E` lascia, per ciascuno dei due padri
possibili, sia un sì sia un no sul danno. Conoscere il padre di `D`
lascia il dubbio quando è `E`. Una verifica singola non basta.
I due piani della tabella, invece, valgono per la famiglia intera.

**Se comincio dal legame diretto `p(D) = S`**, un sì conclude
subito. Dopo un no restano fra gli esempi le tre coppie
`(S,E)`, `(W,E)` e `(S,B)`, scritte come `(p(E),p(D))`.
Solo la prima ammette il danno fra gli effetti. Per distinguerla
dalla seconda devo interrogare `E`, per distinguerla dalla terza
devo interrogare `D`. Servono ancora due verifiche e bastano quelle
sulla seconda via della formula. Il caso peggiore costa tre.

Invertire la lista conserva il minimo di due, ma può cambiare
quale piano a pari merito venga restituito. Anche la potatura
dipende dall'impegno. Dopo aver trovato un piano di costo due
e dimostrato il limite inferiore, si può chiudere se basta un
piano ottimo. Per conoscere anche le altre prime mosse ottime
bisogna continuare sui rami che possono pareggiare.

### Quando il seguito non è permesso

Suppongo che il solo documento capace di rispondere alla verifica
`p(D) = S` sia soggetto a un vincolo di consultazione. Le altre
verifiche hanno fonti distinte autorizzate. La norma riguarda
l'accesso a quel documento. Suppongo permessa la conclusione
ricavata dalle altre fonti. Una norma che ne proibisse anche la
deduzione o la comunicazione richiederebbe un altro esame.

Nessuna delle due strategie della tabella è più eseguibile per
intero. Il vincolo al secondo passo cambia il valore del primo.

- Comincio da `p(D) = E`. Se sì, chiedo `p(E) = S`. Se no,
  verifico prima `B` poi, se occorre, `W` come padre di `D`.
  Esclusi entrambi rimane `S`. Il costo massimo è tre.
- Tre sono necessari. Fra i sette esempi considero `(W,S)` e
  le tre rivali con `W` al primo posto. Solo `(W,S)` dà un sì
  sul danno. Ciascuna domanda rimasta sul padre di `D` può
  escludere al più una di quelle rivali lungo la via di `(W,S)`.
- Cominciando da `p(E) = S`, dopo un no restano proprio quei
  quattro casi. Servono tre verifiche **dopo** la prima. Il costo
  massimo passa a quattro. La prima mossa ha perso il pareggio.

Ritirare il vincolo, a parità di accessi reali, riapre il piano
di costo due. Se un'altra ragione indipendente impedisce ancora
la stessa consultazione, resta il limite di tre. Il ritiro di una
norma modifica il valore delle strategie senza dire nulla su un
singolo attacco della frase.

Se invece nessuna fonte può giudicare il padre di `E`, i due
esempi `(S,E)` e `(W,E)` del §II danno la stessa risposta a
**ogni** consultazione rimasta. Sul danno dissentono. Qualunque
piano riceve la stessa prima risposta nei due esempi, quindi
anche la stessa seconda risposta se prosegue, e così via.
Qui è impossibile garantire una decisione con le prove ammesse.
Un diverso ordine delle mosse non risolve il problema.

Diverso è ritirare un giudizio. Se ho `p(E) = S` e `p(D) ≠ B`,
le prime due righe danno entrambe il danno fra gli effetti. Tolto
il primo giudizio, rientra per esempio `(W,E)` e il verdetto si
riapre. Se ho anche una prova separata di `p(D) = S`, il danno
resta fra gli effetti. È la posizione dell'eutrofizzazione a
rimanere aperta. Conviene conservare ogni ragione già trovata. Se la
ricerca si era fermata prima di scoprire la seconda prova, al ritiro
della prima dovrà tornare a cercare.

## IV. Chi può rispondere nel caso reale?

Distinguo due requisiti per ammettere una prova. Deve reggere anche
lasciando in sospeso il legame che si vuole giudicare. Deve inoltre
escludere almeno una rivale che cambia la risposta. Due letture
possono usare gli stessi byte. Se una seconda via si limita a leggere
il risultato della prima sotto un altro nome, la dipendenza rimane.
Se sopravvive la seconda via, resta da vedere che cosa prova.

### Il banco di domande

Il [criterio di correzione](../../scripts/prose-probe.sh#L258) cerca
una delle espressioni attese, esclusi i messaggi riconosciuti come
mancata risposta. Le righe di correzione sono consultabili da noi.
Non le attribuisco al lettore del brano.

| Domanda | Che cosa basta al controllo lessicale | Legame da giustificare in una lettura dei ruoli |
|---|---|---|
| [9](../../tests/fixtures/prose/ladder/r420.q#L9), esempi di effetti | *sedimentation* o *eutrophication* | `S` basta in tutti gli alberi. Per l'elenco completo occorre esaminare anche `E,D,H` |
| [49](../../tests/fixtures/prose/ladder/r420.q#L49), che cosa riguarda la sedimentazione | *waterways* | `p(W) = S` è obbligato già nel modello |
| [50](../../tests/fixtures/prose/ladder/r420.q#L50), che cosa riguarda l'eutrofizzazione | *water bodies* | Il secondo *of* deve legare `B` a `E` |
| [51](../../tests/fixtures/prose/ladder/r420.q#L51), che cosa danneggiano gli effetti | *roads* o *houses* | Occorre una via dagli effetti a ciò che viene danneggiato |
| [52](../../tests/fixtures/prose/ladder/r420.q#L52), che tipo di danno riguarda strade e case | *sediment-related* | Il modificatore di `D` e i due destinatari bastano anche senza la via dagli effetti |

Prendo due esempi della tavola con `p(E) = S`, uno con `p(D) = E`
e l'altro con `p(D) = B`. Lascio `R,H` nel complemento di `D`.
Una risposta per vicinanza può superare tutte e cinque le correzioni
in entrambi gli esempi. La seconda lettura tratta il danno come
ulteriore termine del secondo *of*. Le manca la via richiesta dalla
51 se si deve passare per una voce diretta dell'elenco.

Se un lettore indipendente conferma che la 51 si giustifica **proprio
perché il danno è elencato fra gli effetti** e che riguarda strade
e case, rimangono le tre righe con `D` fra gli effetti. Se conferma
anche `E` fra gli effetti, ne rimangono due. È più di quanto dica
la forma della domanda. Un effetto potrebbe causare un danno senza
che il danno sia elencato separatamente. Anche la risposta *roads*
vera e ben motivata in quel senso sarebbe insufficiente.

### Quanta strada si fa dalla KB

1. [*Include*](../../kb/core/english-grammar/verbs.p0#L3951)
   è un verbo di relazione. Suppongo riconosciuti il soggetto e
   il primo oggetto. Nella [via per gli elenchi](../../kb/core/input-structure.p0#L996)
   già il primo *of* fra *include* e `E` fa fallire il controllo
   sulle preposizioni. La [via della coppia](../../kb/core/input-structure.p0#L610)
   può proporre un'entità dopo *and*, ma confronta le posizioni
   e non dimostra da chi essa erediti il ruolo. La
   [lettura su intervalli](../../kb/core/english-grammar/reading.p0#L190)
   fornisce un altro ingresso per *as well as*.
2. Il [lettore dei complementi](../../kb/core/input-structure.p0#L1241)
   può essere interrogato localmente senza usare l'albero proposto.
   Occorrono le [entità del turno](../../kb/core/input-structure.p0#L304),
   i loro intervalli e i controlli sulle parole interposte.
   Per `E`, con inizio 56 e lunghezza 14, cerca la preposizione
   a `56 + 14 + 1 = 71`. Trova *of* e, alle condizioni indicate,
   `B` a 74. Analogamente per `S` trova *of* a 39 e `W` a 42.
   Il secondo *and* non obbliga questa clausola a raccogliere anche
   `H` dopo `R`. E la [scrittura](../../kb/core/input-structure.p0#L1235)
   richiede già che l'oggetto faccia parte di una proposizione.
   Leggere il complemento così salvato per provare l'inclusione di
   quell'oggetto rischierebbe di chiudere un circolo.
3. La via per `D` incontra due difficoltà che la divisione del §I
   ha già risolto a mano. [*Damage*](../../kb/core/english-grammar/verbs.p0#L4025)
   è anche [forma verbale](../../kb/core/grammar.p0#L2201), quindi
   fallisce il [criterio ordinario per un nome nudo](../../kb/core/input-structure.p0#L254).
   Una [lezione sulla lettura](../../kb/core/reading-choices.p0#L184)
   offre un'altra via. Nella [correzione senza articolo](../../kb/core/reading-choices.p0#L156)
   la lezione locale può essere registrata senza scrivere una
   revisione dell'intervallo. Se un gruppo di più parole è rappresentato
   dal [primo token](../../kb/core/input-structure.p0#L205), l'estremo
   di quel solo token può fermarsi prima di 122. La formula del
   complemento richiede l'estremo giusto per trovare *to* a 123.
   Conta quale [intervallo effettivo](../../kb/core/input-structure.p0#L78)
   viene restituito. Una lezione sulla parola da sola non garantisce
   quell'intervallo.
4. C'è perfino un sostegno distinto dalla frase. La
   [definizione di *eutrophication*](../../kb/facts/definitions.p0#L23)
   parla dell'acqua. È compatibile con `B`. Per eliminare la riga
   `(S,B)` servirebbe giustificare che **tutti** i termini coordinati
   in quel complemento devono essere di un certo tipo e che quel
   danno ne è escluso. La definizione testuale da sola non fornisce
   i due passaggi. Neppure [un'altra conseguenza nota](../../kb/core/world-facts.p0#L1227)
   decide l'attacco nel testo.

**Il mio giudizio** è che l'autore elenchi tre effetti e includa nel
terzo i danni a strade e case. Dare quel giudizio come premessa
risolverebbe la domanda sul ruolo. Dalle vie esaminate ricavo invece
candidati, alcuni appoggi locali e la differenza di prove ancora da
cercare. In particolare non ho trovato un giudizio indipendente
che risolva i due passi del §III. La mancanza di una prova esaminata
non dimostra che nessuna via del profilo possa fornirla.

## V. Si può generare anche un gruppo che avevo dato per pronto?

Ho fornito `D` al §I. Provo a toglierlo. Restano il testo e gli
indizi letti nelle sei posizioni fra i gruppi, senza alcuna
assegnazione dei nomi ai ruoli. Il [lettore degli intervalli](../../kb/core/english-grammar/reading.p0#L177)
permette di risalire dai token estremi alle posizioni. Conservo le
letture delle due preposizioni *of*, dei due *and*, di *as well as*
e di *to*. Sono una selezione esplicita per questo conto.

Una condizione della KB richiede che la preposizione cominci un
posto dopo la fine del gruppo. Se conosco `123`, posso ricavarne
`122`. Posso anche enumerare gli estremi candidati e controllare
l'uguaglianza nel verso ordinario. La sola fine ammette sia
*damage* `[116,122)` sia *sediment-related damage* `[99,122)`.

Provo ad aprire **anche l'inizio**. Fra le disposizioni del 72
c'è il riuso della stessa distanza, stavolta dopo la fine di un
indizio a sinistra. Prendo tutte le coppie di indizi in ordine.
Per ciascuna propongo il tratto intermedio se c'è uno spazio a
ciascun lato e resta qualcosa fra i due. La proposta ha l'identità
del turno, dei due indizi e del tratto. Resta senza categoria.

| Primo indizio | Secondo | Tratto proposto |
|---|---|---|
| *of* a 39 | *and* a 52 | `[42,51)` waterways |
| *and* a 52 | *of* a 71 | `[56,70)` eutrophication |
| *of* a 71 | *as well as* a 88 | `[74,87)` water bodies, |
| *as well as* a 88 | *to* a 123 | `[99,122)` sediment-related damage |
| *to* a 123 | *and* a 132 | `[126,131)` roads |

Sono le cinque coppie adiacenti sulle quindici possibili. Se
ordino per numero di indizi interni, poi per inizio, `D` compare
quarto. Un indizio dentro il gruppo può essere pertinente, perciò
quest'ordine lascia disponibili anche le altre dieci coppie.
Il terzo risultato include la virgola. Persino con gli indizi giusti
questo solo passo non restituisce tutti i gruppi iniziali.

Adesso si può tentare il controllo del complemento con un nuovo
intervallo, prima di aver deciso se *damage* sia un nome. La copia
ipotetica deve offrire anche un'identità di entità e soddisfare le
altre premesse del lettore. Se si conserva solo l'asserzione
«`D` è un'entità perché la regola del complemento la richiede»,
si torna al circolo del §IV. La distinzione linguistica è ancora da
giudicare. Il [precedente su *pump*](../../tests/p0t/language/l2_reading_choices.p0t#L54)
mostra il tipo di lezione e di ritiro previsto nel progetto.
Non presuppongo una lezione analoga già impartita per *damage*.

### Due trasferimenti con la frase intera

Nella [meridiana](../../tests/fixtures/prose/ladder/r150.txt)
ricomincio da zero per la frase *In the narrowest sense of the word,
it consists of a flat plate and a gnomon, which casts a shadow onto
the dial.* Fra il secondo *of* e *and* lo stesso calcolo propone
`[51,63)`, *a flat plate*. Anche [*plate* è un verbo](../../kb/core/english-grammar/verbs.p0#L1520).
Qui c'è l'articolo. La [lettura del sintagma](../../kb/core/input-structure.p0#L229)
può tenerne la parola finale se è una forma base e non risulta
anche flessa da un'altra radice. Il ragionamento fatto per il
nome nudo *damage* non basta a scartare *plate*.

Se si ammette anche [*which*](../../kb/core/english-grammar/constructions.p0#L6)
come estremo, dopo *and* si ottiene `[68,77)`, *a gnomon,* con
la virgola. È lo stesso errore di *water bodies,*. Una seconda
via del progetto [riconosce la virgola e la relativa](../../src/brain/99-registry.c#L6685).
Se conferma il taglio prima della virgola, resta `[68,76)`.
Così il nuovo gruppo può ricevere il ruolo di parte dalla piastra
senza includere l'ombra, che appartiene al predicato locale
[della relativa](../../kb/core/english-grammar/constructions.p0#L353).
La frase successiva *The gnomon casts a broad shadow* sostiene
una relazione con l'ombra anche se si perde la prima coordinazione.
Non prova il ruolo di parte.

Rimangono due dipendenze del [capitolo 70](2026-12-14-dove-si-perde-lo-gnomone.md).
Se *it* a `[36,38)` è irrisolto, si può avere una coppia senza
poterla attribuire alla meridiana. Se la rilettura ha separato
l'inciso `[0,34)`, occorre conservarne la portata sulla descrizione
prima di generalizzarla. Rileggere la sola frase accorciata non
ricostruisce quel limite.

Negli [orologi](../../tests/fixtures/prose/ladder/r464.txt),
*Water clocks, along with sundials, are possibly the oldest
time-measuring instruments*, `[14,24)` ammette sia la
[coordinazione](../../kb/core/english-grammar/constructions.p0#L118)
sia l'[accompagnamento](../../kb/core/english-grammar/function-words.p0#L664).
Prendendo come altro estremo *are* si ripresenta la virgola dopo
*sundials*. Anche con il gruppo corretto `[25,33)` rimangono
due questioni. Il gruppo eredita il ruolo del soggetto? A quale
affermazione si applica [*possibly*](../../kb/core/english-grammar/function-words.p0#L279)
a `[39,47)`? Le [domande 10](../../tests/fixtures/prose/ladder/r464.q#L10)
[e 24](../../tests/fixtures/prose/ladder/r464.q#L24) ammettono gli
stessi nomi. Nella lettura di possibilità la [politica della KB](../../kb/core/english-grammar/discourse.p0#L412)
trattiene l'affermazione di attualità. Per farne la risposta
categorica alla 10 servirebbe un altro sostegno.

## VI. Che cosa ha scelto la ricerca

Ho dato una famiglia di letture, il significato delle propagazioni
e le verifiche di cui suppongo capace una fonte. **La scelta di
esaminare il primo *and* per giudicare *as well as* discende dai
seguiti.** Il limite inferiore deriva dalle letture che l'ignoto
può tenere in gara. Togliendo l'accesso a una prova successiva
quella scelta perde il vantaggio. Sul testo vero ho potuto proporre
un intervallo mancante. Restano da stabilire le fonti effettive
dei giudizi e il costo di ottenerli.

**Prossima domanda.** Come può la ricerca trasformare una correzione
del confine in una nuova mossa e ricavare da sé dove sia lecito
riusarla? Tre volte il generatore ha inglobato una virgola. Come
può incontrare anche i casi in cui tagliare alla virgola guasterebbe
il gruppo da conservare? Due controlli disponibili al lettore sono
il [testo sui coralli](../../tests/fixtures/prose/ladder/r300.txt)
e quello [sui satelliti](../../tests/fixtures/prose/ladder/r508.txt).
