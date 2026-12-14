# 70. Dove si perde lo gnomone?

> **Statuto.** Confronto fra il resoconto del 12 settembre 2026,
> il relativo commit `4217a247` e i sorgenti a `13d2d527`. Lettura
> statica, profilo completo `agi`. Nessuna esecuzione. Le sigle R e M
> indicano [il registro](../../src/brain/99-registry.c) e [il lettore
> delle relazioni](../../src/brain/10-memory-knowledge.c). I numeri di
> riga dei collegamenti si riferiscono ai sorgenti più recenti.

## I. Che cosa manca a un quattro su quattro

Nel [testo sulla meridiana](../../tests/fixtures/prose/ladder/r150.txt)
la seconda frase presenta due parti e precisa in che senso lo fa.

> In the narrowest sense of the word, it consists of a flat plate and
> a gnomon, which casts a shadow onto the dial.

Il [resoconto della scala](../plans/lettura-della-prosa.md#L2746)
riporta questi due scambi.

> What does a sundial consist of? → Flat plate.
>
> What does the gnomon cast? → Broad shadow.

La seconda risposta sembra mostrare che lo gnomone sia stato letto.
Più avanti nel testo c'è però una frase indipendente, «The gnomon
casts a broad shadow». Si può rispondere a quella domanda senza aver
mai legato lo gnomone alla meridiana.

Assumo che si vogliano **le parti nominate in quella descrizione**.
Per dire una parte basta la piastra. Per riferire la descrizione occorrono
anche lo gnomone e il limite «nel senso più stretto». Dire che questi
sono tutti i componenti di ogni meridiana richiederebbe un'altra prova.

Il messaggio del commit `4217a247` registra, per la frase senza relativa,
il passaggio da una ricerca di *narrowest* a `made_of(sundial, flat plate)`.
Questo restringe l'indagine. Attesta un fatto recuperato. Mancano
l'elenco completo dei fatti e la traccia di chi rispose nel paragrafo.

## II. Dal paragrafo alla seconda frase

Il [banco](../../scripts/prose-probe.sh#L212) invia l'intero paragrafo
come turno, poi le domande. Seguo la via in cui la KB lo riconosce
come [dichiarativa composta](../../kb/core/turn-frames.p0#L283),
il piano cede e [R 8583](../../src/brain/99-registry.c#L8583) lo
consegna a `compound_turn_lead`. Le condizioni di ingresso contano.
Il [lettore di passi](../../src/brain/30-generation-reading.c#L3443)
e la [lettura di riserva](../../src/brain/50-self-research-loop.c#L581)
hanno un'altra gestione del fuoco. La loro [riscrittura](../../src/brain/30-generation-reading.c#L3251)
cerca il pronome iniziale. Qui la prima parola è *In*.

1. [R 7480–7506](../../src/brain/99-registry.c#L7480) conserva in
   `last_text` gli intervalli e le parole delle frasi originali. Da
   [`text_sentence`](../../kb/core/text-structure.p0#L101) si può
   ritrovare anche l'inciso.
2. [R 6685–6705](../../src/brain/99-registry.c#L6685) riconosce la
   virgola seguita da [*which*](../../kb/core/grammar.p0#L4586).
   Se [il sintagma adiacente](../../src/brain/99-registry.c#L6915)
   fornisce l'antecedente *a gnomon*, [R 7589–7661](../../src/brain/99-registry.c#L7589)
   può leggere separatamente la principale e la relativa. La principale
   termina con *and a gnomon*. Togliere la relativa lascia proprio
   queste parole. Si perde una prova su chi proietta l'ombra, resta
   intatto l'obbligo di spiegare la congiunzione.
3. Nella principale le sette parole prima della virgola rientrano nel
   [limite di otto](../../kb/core/grammar.p0#L1392). Se le altre
   guardie lo consentono, [R 715–797](../../src/brain/99-registry.c#L715)
   riprova le facoltà sul residuo *it consists of a flat plate and a
   gnomon*. Se una risponde, il vincolo sul senso della parola rimane
   nel testo esterno. Il residuo da solo non lo porta più.
4. Per legare *it* a `sundial` occorre una storia del discorso.
   Il [lettore di classe](../../src/brain/10-memory-knowledge.c#L8714)
   può ricordare il soggetto della prima frase. [M 5854–5865](../../src/brain/10-memory-knowledge.c#L5854)
   cerca [un antecedente](../../src/brain/10-memory-knowledge.c#L2873)
   insegnato o scelto secondo [ruolo e recenza](../../kb/core/discourse.p0#L392).
   Per il primo posto resta anche l'ultima entità. Assumo che vinca
   `sundial`. Un pronome irrisolto blocca questa scrittura a M 6365.

## III. Il punto in cui resta fuori un pezzo

Nella versione storica `kb/core/messages.p0` 3250–3255 proponeva di
rileggere *X consists of Y* come *X made of Y*. La
[forma attuale](../../kb/core/messages.p0#L3867) fa lo stesso.
Il [secondo intervallo](../../src/brain/10-memory-knowledge.c#L16077)
arriva fino in fondo. Se la [rilettura](../../src/brain/10-memory-knowledge.c#L17354)
riesce, consegna ancora **entrambi** i nomi alla
[costruzione per `made_of`](../../kb/core/english-grammar/constructions.p0#L595).
Esiste anche la [via diretta](../../kb/core/grammar.p0#L2255)
da *consists of* a `consist`, attraverso la
[particella](../../kb/core/english-grammar/predication.p0#L580).
Sono due predicati distinti.

Seguo l'una o l'altra sul residuo con soggetto risolto, in assenza di
un confine precedente a *and*. Con un oggetto nominale finale,
[M 5588–5613](../../src/brain/10-memory-knowledge.c#L5588) trova
[`np_closer(and)`](../../kb/core/grammar.p0#L1431).
[M 5778–5819](../../src/brain/10-memory-knowledge.c#L5778) toglie
l'articolo e unisce `flat_plate`. Prima della punteggiatura finale
si ottiene questo conto.

```text
it  consists  of  a  flat  plate  |  and  a  gnomon
it  made      of  a  flat  plate  |  and  a  gnomon
              6 parole lette      |  3 residue
```

[M 5895–5896](../../src/brain/10-memory-knowledge.c#L5895) conosce
entrambi i numeri, sei consumate su nove. Il
[consumatore che scrive il fatto](../../src/brain/10-memory-knowledge.c#L6359)
controlla riferimenti, soggetto e ammissibilità. Può
[scrivere e tornare](../../src/brain/10-memory-knowledge.c#L6482)
alla riga 6557 senza esigere l'uguaglianza dei numeri né riaprire
l'oggetto dopo la congiunzione. [La fonte](../../src/brain/10-memory-knowledge.c#L5394)
conserva il testo ricevuto da quel percorso, che può essere già riscritto.
Nel commit storico si ritrovano il confine in `kb/core/grammar.p0` 728
e la stessa possibilità in M di allora, 4814–4821, 5085–5086 e 5399–5505.

**Una cautela sulla versione attuale.** Anche [*plate* è un verbo](../../kb/core/english-grammar/verbs.p0#L1520).
Se fra le parole pubblicate c'è già *consists* riconosciuto come
[forma finita](../../kb/core/grammar.p0#L4915), [il verbo precedente](../../kb/core/grammar.p0#L4877)
impedisce a quella licenza di chiudere il nome. Dopo una riscrittura
con *made* va ricontrollata la premessa. I due conti sono condizionali.

## IV. Perché la coordinazione già scritta può non intervenire

Nella [struttura dell'ingresso](../../kb/core/input-structure.p0#L597)
la coppia coordinata richiede un primo oggetto. Con l'operatore sul
solo *consists*, fra il verbo e *a flat plate* c'è
[una preposizione](../../kb/core/grammar.p0#L204). Basta a bloccare
[il primo oggetto](../../kb/core/input-structure.p0#L338) e anche
[la ricerca dell'elenco](../../kb/core/input-structure.p0#L996).
La [fusione con il verbo](../../kb/core/input-structure.p0#L478)
richiede una particella avverbiale. *Of* qui non lo è.

C'è una riserva importante. [Le righe 1462–1488](../../kb/core/input-structure.p0#L1462)
cercano l'entità **dopo la preposizione**. Se *casts* è un altro
operatore nello stesso ingresso, questa via è esclusa. Separare la
relativa rimuove quel motivo di esclusione. Anche supponendo che
nessun altro operatore interferisca, resta un passaggio preciso.

| Risultato o ingresso | Forma dei ruoli |
|---|---|
| Risultato della riga 1463 | `roles(entity(SId,S), entity(XId,X))` |
| Ingresso della [proiezione della riga 956](../../kb/core/input-structure.p0#L953) | `roles(subject(S), object(X))` |
| Ingresso della [memorizzazione della riga 1165](../../kb/core/input-structure.p0#L1165) | `roles(subject(S), object(X))` |

Le due forme non unificano. La [conversione alle righe 623–627](../../kb/core/input-structure.p0#L623)
chiama `input_binary_assertion`. La regola della riga 1462 ha per
testa `input_semantic_frame`, perciò quella conversione non la richiama.
Anche un [quadro unico registrato](../../kb/core/input-structure.p0#L915)
conserva i ruoli che riceve. Inoltre, se *it* rimane
[un riferimento](../../kb/core/input-structure.p0#L403) nei nodi,
[la riga 1210](../../kb/core/input-structure.p0#L1206) blocca la scrittura
semantica. Risolverlo dentro M non riscrive da sé quei nodi.

**Conseguenza.** Togliere la relativa può aprire una lettura della
piastra. Da quel cambiamento solo non segue neppure la registrazione
semantica della prima parte. Servirebbe ancora una via per la seconda.

## V. Due valori in memoria, quanti nella risposta?

Per isolare l'uscita assumo ora che entrambi i valori siano stati
appresi sotto la stessa relazione, anche in frasi separate. La
[domanda con *consist of*](2026-12-14-quale-fatto-risponde.md) può
raggiungere `made_of` oppure `consist`. Va prima controllato che la
relazione cercata coincida con quella scritta.

- Con due `semantic_binding` per la stessa relazione e lo stesso ruolo,
  la [lettura multipla](../../kb/core/input-structure.p0#L1376)
  può [dire l'elenco](../../kb/core/input-structure.p0#L1340) se
  superati i controlli sulla domanda. Due fatti binari nudi non
  forniscono da soli quei legami.
- Sui fatti diretti il [passaggio per parola](../../src/brain/10-memory-knowledge.c#L10916)
  può trovare `sundial` e [dire tutti i valori rimasti](../../src/brain/10-memory-knowledge.c#L11029).
  Con una sola parola piena nel nome è una riserva importante.
- Se si arriva invece al [passaggio per sintagma](../../src/brain/10-memory-knowledge.c#L10720),
  con ricerca in avanti e senza restrizioni ulteriori, [M 10847–10865](../../src/brain/10-memory-knowledge.c#L10847)
  dice un valore scelto. La chiamata che li direbbe tutti richiede
  il verso inverso. Se la piastra è prima e la scelta resta a zero,
  si può dire solo la piastra pur avendo trovato entrambi.

L'ultimo caso dimostra una possibilità locale. Per attribuirgli il turno
servirebbe spiegare perché la via per parola non abbia già risposto.
L'unico testo finale non consente di scegliere fra queste spiegazioni.

## VI. Chi si accorge della perdita?

Il [criterio della seconda domanda](../../tests/fixtures/prose/ladder/r150.q#L2)
è `plate|gnomon`. Già nello stesso commit di settembre
`scripts/prose-probe.sh` 129–131 accettava una delle due alternative.
Anche [oggi](../../scripts/prose-probe.sh#L261), esclusi i rifiuti,
«Flat plate.», «Gnomon.» e la coppia passano lo stesso confronto.
Se la risposta a freddo passa già, la [contabilità](../../scripts/prose-probe.sh#L272)
la separa da quelle acquisite. Neppure questa distinzione misura la
completezza. Il quattro su quattro resta valido per la domanda posta
dal banco.

Dentro parrot0 la [ricevuta di clausola](../../src/brain/99-registry.c#L7744)
può dire `answered` appena il testo supera il controllo sul rifiuto.
[R 7780–7794](../../src/brain/99-registry.c#L7780) conserva la posizione
della frase. Per cercare l'omissione abbiamo quindi il testo originale
e, durante il legame, la posizione a cui il lettore si è fermato.
La ricevuta non dice quali parti della frase hanno sostenuto il fatto.

Altrove lo stesso [legatore](../../src/brain/10-memory-knowledge.c#L6083)
serve a [leggere ciò che riferisce un documento](../../src/brain/30-generation-reading.c#L2333).
Qui [una regola della KB](../../kb/core/document-claims.p0#L564)
confronta parole consumate e totali. Se la lettura rimane parziale,
[il lettore](../../src/brain/30-generation-reading.c#L2455) registra
`partial_reading` e le dipendenze. Il [banco sui documenti](../../tests/p0t/language/document_claims.p0t#L252)
richiede questa cautela sia per un complemento sia per una coordinazione.
È un precedente concreto per scoprire che resta lavoro. Non decide
quale lavoro serva alla domanda di oggi.

## VII. Il passaggio che parrot0 dovrebbe costruire

Considero due finali della stessa lunghezza dopo *a flat plate*.
Nel secondo suppongo che il luogo serva solo a localizzare l'esemplare.

| Finale | Se chiedo le parti descritte | Se chiedo il luogo |
|---|---|---|
| *and a gnomon* | Riaprire l'oggetto di *consists of* | Nessuna prova del luogo in queste parole |
| *in the museum* | La coda da sola non aggiunge una parte | Riaprire la descrizione del luogo |

Entrambi i confini sono [nella KB](../../kb/core/grammar.p0#L1423).
Nelle condizioni del §III il conto resta sei su nove. **Dal solo
conteggio è impossibile ricavare quale posto riaprire.** Anche il
fatto sulla piastra e l'esito positivo del banco rimangono identici.

La domanda seleziona un ruolo. Il tratto rimasto fuori può contenere
un altro valore di quel ruolo. È questa possibilità che merita una
seconda lettura. Per escluderla occorre interpretare il legame con la
parte già letta. Una parola nuova insegnata [come congiunzione](../../tests/p0t/reasoning/kb_conjunction.p0t#L24)
può abilitare [il riconoscimento del legame](../../kb/core/input-structure.p0#L516).
Ritirare l'unica lezione lo toglie. Nessuno dei due cambiamenti supera
da solo l'impedimento su *of*. Ho indicato io quale ruolo seguire e
come interpretare i due finali. Resta da spiegare come parrot0 formi
la richiesta di rilettura a partire dalla domanda e dalla sua prova.

**Controllo sul turno.** Se la memoria contiene solo la piastra,
cercare dove termina il legame e se una seconda via ha scritto lo
gnomone sotto un altro predicato. Se la ricerca trova due valori e ne
esce uno, seguire la scelta del testo. Se il giudizio rimane identico
togliendo una parte dalla risposta, si è isolato un limite della misura.
Le tre perdite possono coesistere.

**Prossimo turno da studiare.** «A float switch controls the sump
pump.» Il [banco sulla correzione](../../tests/p0t/language/l2_reading_choices.p0t#L12)
si aspetta prima *sump*, poi *sump pump* dopo una lezione. Anche *pump*
è un verbo e *controls* lo precede. Quale lettore perde ancora *pump*
quando la regola del verbo precedente può già trattenerlo? Che cosa
rende la correzione necessaria e chi se ne accorge?
