# 69. Quale fatto risponde?

> **Statuto.** Lettura statica dei sorgenti a `13d2d527`. Il riferimento
> è il profilo completo `agi`. Non ho eseguito turni. Distinguo i
> resoconti del progetto dalle conseguenze che ricavo dalle clausole.

## I. Due domande sulla stessa frase

> What does a fire extinguisher do?
>
> What does a fire extinguisher consist of?

Nella [memoria delle letture](../../kb/machinery/fact-provenance.p0#L479)
c'è una frase che comincia con *typically* e finisce con *to extinguish
a fire*. Fra queste due espressioni descrive il recipiente. Il
[fatto estratto](../../kb/facts/practical-cases.p0#L36) conserva
solo questa descrizione.

```text
consist(fire_extinguisher, hand-held_cylindrical_pressure_vessel)
```

Per la seconda domanda questo dà già una parte della risposta. Ci si
può chiedere se manchi qualcosa e se il fatto valga sempre. Per la prima
sarebbe utile proprio la coda della frase. La KB conserva sia il fatto
sia la frase. **Che cosa riporterebbe parrot0 a leggerla?**

Assumo che si chiedano la funzione abituale dell'oggetto e, nel secondo
turno, la sua composizione tipica. È una mia lettura di due domande
indipendenti. Per renderla controllabile tengo fermo il recipiente e
immagino che la fonte si interrompa prima di dire a che cosa serve il
contenuto. La prova della composizione sopravvive. Quella particolare
via alla funzione perde la sua premessa decisiva. Viceversa posso
apprendere lo scopo di un oggetto senza saperne descrivere le parti.

Per decidere dove fermarsi occorre quindi tenere insieme tre cose.
Di quale oggetto parlo? Quale proprietà devo spiegare? Quale parte di
ciò che so autorizza ad attribuirgliela? La terza domanda si ripresenta
quando l'interlocutore chiede «Where did you read that?».

## II. Che cosa arriva al fatto

Nella [sessione del 26 settembre](../sessions/live/2026-09-26-fisiologia-2.log#L7)
a «What does the heart do?» segue «Heart pumps blood.». Il
[resoconto della lettura in rete](../plans/mix-of-capabilities.md#L1874)
riferisce invece che, dopo aver letto la voce sull'estintore, parrot0
risponde alla prima domanda del §I dalla lettura. Sono due precedenti.
Per capire quale via sia disponibile oggi seguo le clausole.

Chiamo **F** [function-questions.p0](../../kb/core/function-questions.p0#L16).
I dati entrano da [world-facts](../../kb/core/world-facts.p0#L2380),
righe 2380–2414, i lettori da [procedures](../../kb/core/procedures.p0#L1292).
Suppongo che il turno inglese arrivi al piano con le parole indicizzate,
che le ricerche terminino e che le lezioni della sessione lascino
invariate le premesse citate. Per ricavare un testo da una via assumo
anche che nessuno le abbia preso il turno.

| Domanda dopo *What does* | Parola prima di *do* | Con la precedente | Testimone per F |
|---|---|---|---|
| the heart do? | `heart` | `the_heart` | `pumps(heart, blood)` |
| a salivary gland do? | `gland` | `salivary_gland` | `secretes(salivary_gland, amylase)` |
| a fire extinguisher do? | `extinguisher` | `fire_extinguisher` | `consist` del §I |

1. F 16–28 riconosce le prime due parole e un *do* finale. [F 63–74](../../kb/core/function-questions.p0#L63)
   cerca di nuovo un verbo generico e la parola immediatamente prima,
   dopo la posizione 1. Le due prove condividono il turno. L'indice
   del verbo non passa dall'una all'altra. Qui va bene lo stesso *do*.
   Una seconda clausola antepone la parola adiacente se anch'essa è
   dopo 1. Nessuna delle due deve riconoscere l'articolo.
2. `function_does` richiede un testimone. [F 57–61](../../kb/core/function-questions.p0#L57)
   enumera i verbi di relazione, scarta quelli dichiarati `machinery`
   e chiede un [fatto binario](../../src/kb.c#L3888) con quel primo argomento e una resa in
   parole. I [due fatti di fisiologia](../../kb/facts/physiology.p0#L25)
   e quello del §I passano per le stesse condizioni. Le licenze sono
   [alle righe 3905, 3907 e 4093](../../kb/core/english-grammar/verbs.p0#L3905).
3. [F 76–83](../../kb/core/function-questions.p0#L76) rifà la ricerca
   per il soggetto scelto. A `function_facts_answer` arrivano la lingua
   e il soggetto. [`findall`](../../src/kb.c#L4600) raccoglie i testi
   distinti per quel soggetto. Il
   verbo che ha dato il primo testimone è di nuovo libero. La lingua
   serve a comporre la lista e chiudere la frase.

**Risultato locale.** A soggetto e KB fissati, la raccolta dei fatti
è invariabile rispetto al motivo per cui si è arrivati a quel soggetto.
[F 132](../../kb/core/function-questions.p0#L132) riusa `function_fact`
per «What do you know about X?». In un resoconto generale
la composizione ha pieno titolo a entrare. Nel passaggio alla domanda di
funzione manca la condizione supplementare che ne giustifichi l'uso.

Si può scendere fino alle parole. In assenza di una
[cornice preferita](../../kb/core/grammar.p0#L4364),
[`relation_said`](../../kb/core/composition.p0#L196) accosta soggetto,
relazione e oggetto. [`words_of`](../../kb/core/mixture-safety.p0#L101)
passa per [`atom_words`](../../src/kb.c#L4174), che divide le parole
in corrispondenza di `_` e conserva il trattino. Se il testo è
[solo uno](../../kb/core/discourse.p0#L54), la resa inglese di F è
«Fire extinguisher consist hand-held cylindrical pressure vessel.»
È una deduzione sulla clausola. Anche aggiustando la flessione e
restituendo *of*, si sarebbe ancora descritta la composizione.

## III. Dove torna la proprietà richiesta

Con *consist of* in coda fallisce già F 28. Cadono insieme la via dei
fatti e quella delle definizioni. In altre vie la domanda può invece
imporre la relazione **prima** che si cerchi il valore.

**La domanda letta come una relazione con un posto libero.**
Il [modello inglese](../../kb/core/grammar.p0#L4416) e la
[lettura della domanda](../../kb/core/input-structure.p0#L636)
cercano nell'ordine interrogativo, soggetto e operatore, senza altra
entità dopo l'operatore. Se si riconoscono `fire_extinguisher` e
`consist`, quest'ultimo può valere come [operatore binario](../../kb/core/grammar.p0#L4459).
[Le righe 478–499](../../kb/core/input-structure.p0#L478) incorporano
le particelle avverbiali. *Of* qui resta separato.

Anche ammesso che il quadro venga registrato, [la ricerca](../../kb/core/input-structure.p0#L1266)
chiede `semantic_binding(binary(consist), fire_extinguisher, object(Y))`.
[La memorizzazione di una proposizione](../../kb/core/input-structure.p0#L1180)
può scriverlo. Il fatto nudo del §I da solo non lo fornisce e in
[read-propositions](../../kb/machinery/read-propositions.p0) manca
quella registrazione. Con il legame servirebbero ancora una lettura
unica o più valori dello stesso operatore e ruolo, e il superamento
dei controlli sul resto della domanda
([righe 1308–1384](../../kb/core/input-structure.p0#L1308)).

**La domanda riconosciuta dalle parole del verbo.** Qui esistono due
strade per la stessa sequenza.

- La [costruzione insegnata](../../kb/core/english-grammar/constructions.p0#L605)
  e il suo indizio alla riga 636 portano a `made_of`. La
  [regola che lo espone](../../kb/core/grammar.p0#L2959) lascia intatto
  il predicato del fatto conservato. Non trovo un fatto diretto
  `made_of` per l'estintore.
- [`verb_particle(consist, of)`](../../kb/core/english-grammar/predication.p0#L580),
  la [forma finita](../../kb/core/grammar.p0#L2247) e la
  [composizione delle parole](../../kb/core/grammar.p0#L2582) producono
  anche *consist of* con predicato `consist`. Qui la chiave coincide.
  Il [veto di direzione 0](../../kb/core/grammar.p0#L2411), quando
  riconosce la domanda sull'oggetto, colpisce la forma singola
  *consist*. Quella clausola non vieta l'indizio intero.

La distinzione conta per chi usa l'indizio. Il
[lettore universale](../../kb/core/turn-frames.p0#L805) richiede per
questa via [una direzione dichiarata](../../kb/core/turn-frames.p0#L52)
in `answer_frame_input_arg`. Non ne trovo una per `consist`. La stessa
clausola esclude [`machinery(made_of)`](../../kb/core/grammar.p0#L3530).

Il [riconoscitore storico](../../src/brain/00-lex.c#L691)
prova prima le forme più lunghe. Confronta le parole senza virgolette
e conserva la chiave originale per la ricerca. Sarebbe quindi improprio
identificare le due chiavi solo perché suonano uguali.
Il [lettore storico](../../src/brain/10-memory-knowledge.c#L10447)
prova le relazioni associate, consulta anche `answer_frame_turn_arg`
e in assenza di direzione ammette entrambi i versi. Se raggiunge
[il passaggio sui sintagmi](../../src/brain/10-memory-knowledge.c#L10657),
lega il nome composto come primo argomento di `consist` e supera i
[filtri finali](../../src/brain/10-memory-knowledge.c#L10847), può
dire il valore del fatto. Questa è una via di riserva concreta.
Restano condizionali sia l'ingresso sia la scelta del sintagma.

**La funzione esplicita.** [Altre forme](../../kb/core/messages.p0#L1248)
legano «X is used for Y» e «What is the purpose of X?» a `purpose_of`.
Per la [bussola](../../kb/core/world-facts.p0#L1812) c'è già un valore.
Persino un [piano che cerca come si costruisce qualcosa](../../src/brain/10-memory-knowledge.c#L23719)
distingue elencare la composizione e dire lo scopo. Il suo
[elenco delle relazioni](../../kb/core/lexicon.p0#L3514) comprende
`made_of` e lascia fuori `consist`. Nessuna di queste distinzioni
rientra nella selezione di F 57–59.

## IV. Basta ripetere una parola

Riprendo A e D del [capitolo 68](2026-12-14-due-nomi-una-risposta.md).
Il segno + indica che *fire* è espresso davanti a entrambi i nomi.
Il trattino indica che non ho trovato un fatto diretto ammesso da F
per quelle chiavi nei dati del profilo.

| Tra *What do* e *do?* | Chiavi provate in F 63–66 | Fatto diretto individuato |
|---|---|---|
| A · a fire blanket and an extinguisher | `extinguisher`, `an_extinguisher` | — |
| A+ · a fire blanket and a fire extinguisher | `extinguisher`, `fire_extinguisher` | `consist` |
| D · an extinguisher and a fire blanket | `blanket`, `fire_blanket` | — |
| D+ · a fire extinguisher and a fire blanket | `blanket`, `fire_blanket` | — |

[`safety_device(fire_blanket)`](../../kb/facts/practical-cases.p0#L28)
ha un solo argomento. F 58 ne chiede due. In D+ il fatto sull'estintore
è altrettanto disponibile che in A+, ma nessuna delle due chiavi lo
raggiunge. Ripetere *fire* è decisivo in A e irrilevante in D per la
stessa ragione. Conta la parola accanto alla testa che precede *do*.

**La riserva.** [F 32–46 e 85–88](../../kb/core/function-questions.p0#L32)
può ancora offrire le due definizioni in tutti e quattro i casi, se le
parole arrivano negli span e nessun tema le copre. Qui un solo *fire*
basta per entrambe. La [definizione della coperta](../../kb/wiki/deep-memory.p0#L30)
dice esplicitamente lo scopo con *designed to*. Quella dell'estintore,
due righe sotto, ne indica il tipo e il contenuto. In F il ramo dei fatti
precede quello delle definizioni. Se si segue quest'ordine e si arriva
alla [richiesta di un solo testo prioritario](../../src/brain/99-registry.c#L5748),
in A+ la riuscita di `consist` può togliere la parola proprio alla
definizione che spiega una funzione.

**Il primo passo mancante.** In A+ le parole da 2 a 4 e da 6 a 8
formano due gruppi ai lati di *and* in posizione 5. Per la lettura
distributiva devo legare entrambi come soggetti della stessa domanda.
Solo allora posso sostituire prima un soggetto e poi l'altro e tenere
aperta la richiesta che rimane senza prova. In B, con *beside*, il
secondo gruppo restringe il primo. Non genera una seconda richiesta.

La [coordinazione già leggibile](../../kb/core/input-structure.p0#L610)
e la [coppia di proposizioni](../../kb/core/input-structure.p0#L976)
mantengono un soggetto e variano due **oggetti di un'asserzione**.
In F manca già il legame dei due gruppi alla domanda. Ho dato io la
lettura distributiva. Una domanda su ciò che i due fanno insieme
richiederebbe una prova ulteriore. In A e D serve anche riconoscere
che cosa designa *extinguisher* da solo. Se restano referenti che
cambiano la risposta, è quel nome che occorre chiarire. La presenza
di *fire* nell'altro gruppo, anche successivo, non decide il riferimento.

## V. Che cosa designa *that*

Suppongo che in A+ sia uscita la frase sul recipiente del §II.
Se ora chiediamo «Where did you read that?», ci sono due percorsi
ricostruibili. Partono da estremi diversi dello scambio.

| Punto di partenza | Primo legame | Dove si arriva |
|---|---|---|
| Il fatto usato per la frase | [`fact_source` 479](../../kb/machinery/fact-provenance.p0#L479) | `fire_extinguisher` e la frase completa |
| Le parole della domanda A+ | [`read_topic_named` 30–33](../../kb/core/source-questions.p0#L30) | Il numero del turno e un tema nominato con indirizzo |

Il primo percorso è quello che **io** posso rifare conoscendo la prova
di F. Anche [`reading_fact` 1158](../../kb/machinery/fact-provenance.p0#L1158)
conserva la frase. Per identità della frase si ritrova
[`attenuated_reading` 2102](../../kb/machinery/fact-provenance.p0#L2102)
e quindi *typically*. Nel testo di F non è rimasto neppure questo
limite. La KB sa già fare il confronto fra frasi per i
[legami causali](../../kb/core/causal-questions.p0#L87), sa dire
[«di solito»](../../kb/core/causal-questions.p0#L99) e sa risalire
[alle premesse di una catena](../../kb/core/causal-questions.p0#L149).
Quelle clausole richiedono `causes` o `cause`. Qui abbiamo `consist`.

Il secondo percorso è quello di [source-questions](../../kb/core/source-questions.p0#L13).
Il [contabile](../../src/brain/99-registry.c#L6081) può fermarsi alla
prima riuscita, prima della scelta della risposta. Se incontra per
prima [la coperta](../../kb/wiki/deep-memory.p0#L26) e registra solo
quella, il turno della fonte non scrive un nuovo tema. Alle righe
37–44 e 59–62, in assenza di una derivazione più recente o di altre
scritture, resta la coperta. **Si può così citare la revisione 1374618230
di «Fire blanket» per una frase sull'estintore.** È una conseguenza
delle condizioni indicate. Con il solo estintore i temi possono
coincidere. Per attribuire la frase a una precisa revisione serve
ancora sapere che l'estrazione proviene da quella lettura.

Due possibili riserve hanno vincoli propri. Il lettore storico del §III
[annota una risposta](../../src/brain/10-memory-knowledge.c#L10863)
come [entità, relazione e valore](../../kb/core/discourse.p0#L308).
La regola della fonte non chiede `exchange`. La
[ricerca diretta per concetto](../../src/brain/10-memory-knowledge.c#L19403)
consulta `fact_source`, ma in «Where did you read that?» manca
l'introduzione del concetto che quella ricerca esige.

## VI. Che cosa merita di essere riletto

**Ipotesi sul circuito.** Se la domanda di funzione rimane aperta,
il fatto sul recipiente può servire a trovare un passo da rileggere.
Basta il legame del §V per restringere la ricerca alla frase di origine.
È una ragione per consultare la frase, prima ancora di sapere se potrà
rispondere. Il confronto con la domanda ora cambia il lavoro da fare.

- Per la composizione occorre recuperare la portata di *typically*
  e controllare se la descrizione prosegue con altre parti.
- Per la funzione la coda indica il fine di un'azione possibile sul
  contenuto. Per attribuire quel fine all'oggetto intero serve ancora
  stabilire che è destinato a quell'impiego. Anche un recipiente di
  deposito può contenere la stessa sostanza. La sola relazione di
  contenimento lascerebbe in piedi entrambe le letture.
- Per la fonte di una funzione così ricavata occorre distinguere le
  parole della fonte dal passaggio che attribuisce lo scopo all'intero.
  Se si ritira quel passaggio sopravvivono la descrizione del recipiente
  e la sua provenienza. Si riapre la ricerca di un sostegno indipendente
  alla funzione.

La ricerca può fermarsi a una via sufficiente per ciascun oggetto se
si chiede una funzione usuale. Per dire che un elenco è completo serve
anche giustificarne la copertura. Una frase ritrovata costa una rilettura
locale. Se non basta, restano altre fonti possibili. Il suo esaurimento
non prova che la KB intera taccia. Non ho misurato il costo della ricerca.

**Che cosa può cambiare domani.** La [lezione su `consist`](../../kb/machinery/fact-provenance.p0#L341)
ha la forma del [protocollo](../../LEARN_PROTOCOL.md#L1041).
Il [banco su `cement`](../../tests/p0t/language/question_direction.p0t#L56)
prevede insegnamento, ritiro e reinsegnamento. Sulla carta, se cade
l'ultimo sostegno di `relation_verb(consist)`, F perde il testimone
di A+ e il §III perde la forma finita generata da quella licenza.
Restano la costruzione verso `made_of` e le definizioni. Ripristinando
la licenza tornano entrambe le possibilità perdute. Insegnare invece
il solo `purpose_of`, a licenze invariate, può soddisfare la domanda di
scopo del §III senza aggiungere un solo testo a F 77. Questo separa
l'apprendimento di un fatto dall'apprendimento di quando servirsene.

**Dove resta la scelta di chi scrive.** Ho scelto io di riaprire la
frase quando il fatto non giustifica lo scopo. Il recupero della frase
e dell'attenuazione ha appigli precisi nella KB. Non ho trovato in F
il giudizio che farebbe nascere quella ricerca. Se un'altra via desse
la funzione corretta, resterebbe da vedere se ha riletto la frase,
citato una definizione o usato una lezione indipendente.

## VII. Controllo su un turno

In A+ sono discriminanti tre dati insieme. Quale relazione ha sostenuto
il testo? A quale dei due soggetti è rimasta una richiesta aperta?
A quale frase rimanda *that*? Una citazione della coperta dopo una
risposta sulla coperta non distingue i due percorsi del §V. Dopo una
risposta sul recipiente li distingue. In D+ lo stesso fatto è ancora
in memoria e perde l'accesso da F. Questa è la previsione locale da
ricontrollare per prima.

**Prossima domanda.** Nel [resoconto del 12 settembre](../plans/lettura-della-prosa.md#L2746)
«What does a sundial consist of?» riceve «Flat plate.» e il risultato
è quattro su quattro. Il [testo](../../tests/fixtures/prose/ladder/r150.txt)
dice *a flat plate and a gnomon*. Il [criterio](../../tests/fixtures/prose/ladder/r150.q#L2)
è `plate|gnomon` e il [confronto](../../scripts/prose-probe.sh#L261)
accetta una delle due parole superato il filtro dei rifiuti. Dove si
può perdere lo gnomone fra la lettura di *and* e il testo detto?
Il punteggio da solo non distingue le due risposte.
