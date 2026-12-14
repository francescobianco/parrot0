# 68. Due nomi, una risposta

> **Statuto.** Lettura statica di parrot0 a `13d2d527`, con il profilo
> completo `agi` come riferimento. Nessun turno eseguito. Le frasi del §I
> sono mie. Le due definizioni, i lettori e il dialogo del §VI sono nel
> progetto. Indico dove il percorso dipende da condizioni che non ho
> verificato in esecuzione.

## I. Che cosa cambia se scambio i due nomi

> What do a fire blanket and an extinguisher do?

Ho chiesto che cosa fanno due oggetti. Se mi si dice soltanto che cosa
fa la coperta, posso credere che dell'estintore parrot0 non sappia
niente. Invece le due definizioni stanno a due righe di distanza nella
[memoria delle letture](../../kb/wiki/deep-memory.p0#L26), righe 30 e 32.
Ciascuna ha il suo indirizzo, alle righe 26 e 28.

Considero l'uso ordinario in cui *extinguisher* designa qui un estintore
antincendio. Tengo fissa questa interpretazione per separare la domanda
su **quale oggetto** da quella su **quanti compiti**.

| Turno | Di che cosa si chiede la funzione |
|---|---|
| A · What do a fire blanket **and** an extinguisher do? | Di entrambi |
| B · What does a fire blanket **beside** an extinguisher do? | Della coperta |
| C · What does an extinguisher **beside** a fire blanket do? | Dell'estintore |
| D · What do an extinguisher **and** a fire blanket do? | Di entrambi |

In B e C l'altro oggetto serve a individuare quello di cui si parla.
Suppongo che la vicinanza non ne cambi la funzione. In A e D basta anche
una risposta comune se dice qualcosa di pertinente che vale per entrambi.

Due distinzioni del [capitolo 60](2026-12-13-quando-basta-una-parte.md)
qui si vedono quasi senza inferenza. In A una spiegazione sufficiente
per la coperta lascia da giustificare la funzione dell'estintore. In B
la stessa spiegazione può bastare. E se manca il significato della
parola fra i due nomi, la domanda utile può essere «Vuoi sapere che cosa
fanno entrambi o solo il primo?». Le due definizioni si possono tenere
ferme mentre si aspetta la risposta.

## II. Dove esce una parola

Seguo A. Chiamo **R** il [registro del turno](../../src/brain/99-registry.c)
e **F** le [domande sulla funzione](../../kb/core/function-questions.p0).
La famiglia è quella del [banco sulla memoria](../../tests/p0t/crossing/mix_function_from_reading.p0t#L12).
Il banco chiede della sola coperta e poi della fonte.

**Condizioni del percorso.** Turno esterno in inglese. La domanda arriva
al piano universale. Le parole dei nomi sono disponibili negli span,
le ricerche necessarie terminano, nessuna lezione ha alterato i temi o
la loro copertura. Per seguire la risposta dalle definizioni suppongo
inoltre che il piano non ceda e nessun'altra via risponda prima.

1. [R 6397–6451](../../src/brain/99-registry.c#L6397), 8464 e 8546–8568.
   `brain_respond` apre il bilancio del turno. Il dispatch normalizza
   l'ingresso. Alcune lezioni possono già rispondere. Il piano riceve
   il normalizzato e l'originale prima della canonicalizzazione.
2. [R 5851–5867](../../src/brain/99-registry.c#L5851) pubblica la sequenza
   intera, compresi gli indizi che aprono uno span. Il tokenizzatore
   (4363–4396) numera le parole da zero. Le righe 5985–6003 pubblicano
   separatamente i nodi e i token degli span. Qui il secondo flusso può
   perdere un prefisso riconosciuto come indizio (`cue_len`, 4301–4303).
   Perciò la presenza nel primo flusso da sola non prova la seconda.

   ```text
   0 what   1 do   2 a   3 fire   4 blanket   5 and   6 an   7 extinguisher   8 do
   ```

3. [F 16–28](../../kb/core/function-questions.p0#L16) chiede le posizioni
   0 e 1, poi un verbo generico dopo 1 senza parole successive. La
   [vista con indice](../../kb/core/grammar.p0#L4950) usa il flusso intero.
   Restano fissati 0, 1 e 8. La forma della domanda è riconosciuta.
4. [F 32–42](../../kb/core/function-questions.p0#L32) parte da una
   definizione e cerca le parole del suo nome. Per questo passa a
   [`words_in_turn/2`](../../kb/core/causal-questions.p0#L33), righe 34–36.
   Ogni passo cerca una parola, anche per lemma, e passa al successivo
   soltanto il turno e il resto della lista. **Qui cambia la domanda
   fatta alla memoria.** `turn_word/2` lascia cadere indice e posizione
   dello span. Una [clausola](../../kb/core/situation.p0#L464) prende
   l'atomo, [un'altra](../../kb/core/turn-frames.p0#L850) filtra le
   stopword e usa il valore canonico. Entrambe perdono la posizione.

Per la coperta bastano 3 e 4. Per l'estintore bastano 3 e 7. La stessa
occorrenza di *fire* può servire due volte. In D può perfino venire
**dopo** *extinguisher*. In A nessuna delle due prove deve spiegare gli
articoli o **and alla posizione 5**. La guardia di F 40–42 domanda se un altro nome
presente contiene tutte le parole del primo. Nessuno dei due contiene
l'altro. La guardia confronta nomi fra loro. Non confronta ciò che
hanno spiegato con ciò che rimane dell'ingresso.

**La perdita è locale e precisa.** Alla posizione 5 la KB riconosce
anche una [congiunzione](../../kb/core/lexicon.p0#L1009). L'occorrenza
resta nella memoria del turno. In questa via non riceve né il compito di
aprire una seconda richiesta né quello di segnalare che il rapporto fra
i nomi è ancora da capire. Una parola nota può essere il pezzo non letto.

**Conseguenza sotto le condizioni dichiarate.** Per le due definizioni
la relazione `function_topic` dà le stesse due chiavi in A, B, C e D.
In tutti e quattro i casi l'apertura e la coda soddisfano F 26–28.
Dunque nessuna decisione che consulti soltanto quel sì e quell'insieme
di chiavi può rispettare la tabella del §I. B e C richiedono decisioni
diverse già con le stesse parole, compresi gli articoli. È il controllo
di sufficienza del [capitolo 58, §4](2026-12-13-teoria-a-livelli.md).
Il risultato riguarda questa proiezione. Un altro lettore ha ancora
accesso alle posizioni.

## III. Dove si ferma la seconda lettura

[R 6013–6046](../../src/brain/99-registry.c#L6013) chiede una lingua per
la vista delle entità e una soluzione di `input_frame_observe`. Sarebbe
un errore dedurne che ha letto un solo frame. Le
[righe 880–889 e 915–931](../../kb/core/input-structure.p0#L880)
raccolgono prima un insieme, lo sottopongono a condizioni di ammissione
e possono registrare più elementi. La domanda sulla funzione può riuscire
anche senza passare per quei record.

| Passaggio in R | Che cosa basta per fermarsi | Che cosa accade all'altra via |
|---|---|---|
| [6081–6090](../../src/brain/99-registry.c#L6081) | Una riuscita di `turn_bookkeeping` per ciascun contabile enumerato, fino a 64 contabili | Una seconda scrittura alternativa dello stesso contabile può mancare. Il §IV ne segue una |
| 6104–6115 | La KB può far cedere il piano, per esempio per [una dichiarativa composta](../../kb/core/turn-frames.p0#L626) | Il piano cede prima di cercare il testo. Se procede, le premesse assunte qui si ritirano al ritorno |
| [5695–5699](../../src/brain/99-registry.c#L5695) | Una prova di `turn_plan_candidate` | Basta a entrare. La ricerca successiva riparte con il solo turno legato, libera di trovare un altro tema |
| 5713–5747 | Una risposta composta da parti ordinate | Si raccolgono gli ordini e i testi per ordine. Se esce testo si salta il resto |
| **5748–5768** | **Un testo di `turn_priority_response`** | **La ricerca si arresta e la risposta ordinaria non viene chiesta** |
| 5769–5790 | In mancanza del precedente, un testo di `turn_response` | Anche qui il limite è uno |
| 8559–8574, [9444–9517](../../src/brain/99-registry.c#L9444) | Se ha risposto il piano si va a `turn_done`. Se si arriva al registro delle facoltà, la prima risposta accettata ferma il ciclo | Le cessioni vengono dalla KB. Il `break` dopo il controllo della misura è del motore |

Il punto decisivo per A è [F 85–88](../../kb/core/function-questions.p0#L85).
A ciascuna delle due chiavi corrisponde una definizione diversa. F 45–46
vi premette l'indicazione di lettura. Ciascuna da sola soddisfa l'intera
clausola di risposta prioritaria.

Il limite uno arriva dal chiamante al
[risolutore](../../src/kb.c#L6578), righe 6578–6594. Alla prima soluzione
con testo, [3565–3582](../../src/kb.c#L3565), il contatore raggiunge il
limite e il risolutore segnala di fermarsi. Per una domanda booleana
basta invece la riuscita stessa (3566 e 6429–6443). Il segnale risale
lungo le regole (4995–5005). **Una seconda definizione può essere
derivabile senza che si provi a produrne il testo.** Può essere già
stata incontrata nel controllo della copertura. Sono due lavori diversi.

Se si incontrano le definizioni nell'ordine del file, esce quella della
coperta. Invertendo l'ordine si perde la coperta. La perdita di una
risposta in A è indipendente da quale arrivi prima. Persino la guardia
sulle letture sature di R 3927–3959 non può scoprirla da questa chiamata.
[Il motore ignora limiti inferiori a quattro](../../src/kb.c#L658).

Due cautele. [F 57–83](../../kb/core/function-questions.p0#L57) può
rispondere prima dai fatti su un soggetto di una o due parole a ridosso
del verbo. Per A prova *extinguisher* e *an extinguisher*. Se si ripete
*fire* davanti al secondo nome entra anche `fire_extinguisher`, con un
[fatto su ciò di cui è composto](../../kb/facts/practical-cases.p0#L36)
e [un verbo registrato](../../kb/core/english-grammar/verbs.p0#L4093).
Quella via raccoglie più fatti per **un soggetto**. La risposta può così
cambiare senza che nessuno abbia letto *and*.

Inoltre [R 3908–4163](../../src/brain/99-registry.c#L3908) può sostituire
il testo per la misura, qualificarlo, riprendere una domanda o aggiungere
un seguito. Se nessun altro esito è registrato, scrive `answered`
(4008–4010). Nessuno di questi passi esige da F la prova che siano stati
serviti entrambi gli oggetti. Non ho stabilito quale testo finale uscirebbe
nel profilo vivo.

## IV. La seconda perdita precede la risposta

«Where did you read that?» sembra una verifica economica. Ha una
difficoltà propria.

Il contabile [`read_topic_named`](../../kb/core/source-questions.p0#L30),
righe 30–33, cerca un tema con indirizzo nominato dal turno, sempre con
`words_in_turn`. Salva il numero del turno e il tema. È la chiamata
booleana di R 6090. Se entrambe le scritture sono possibili, la prima
riuscita basta. La regola che preferisce il tema più comprensivo
(righe 37–44) può confrontare solo quelli **registrati**. E il contabile
ha lavorato prima ancora che il piano decidesse se cedere.

Alle righe 59–62, salvo una derivazione più recente, la domanda sulla
fonte risale dal tema ricordato all'indirizzo. Fra la registrazione e la
risposta manca un legame con la definizione effettivamente citata.
Nell'esempio i due elenchi hanno lo stesso ordine relativo. Questo può
farli concordare. Più nettamente, se vince il fatto di composizione del
§III, la semplice menzione della coperta non fa della sua voce la fonte
del fatto. Per quella specifica proposizione esiste persino
[`fact_source`](../../kb/machinery/fact-provenance.p0#L479), che la
riconduce alla voce sull'estintore. La regola per l'indirizzo non lo
consulta. Altrove la [lettura guidata](../../src/brain/50-self-research-loop.c#L3364)
scrive nello stesso registro il tema della pagina raggiunta. Il piano
che risponde a R 8568 salta proprio quella strada.

Il controllo di ritorno del [capitolo 67](2026-12-14-lo-stato-fermo.md)
chiede anche che cosa il sistema sa rileggere. La definizione preceduta
da «From what I read» non ha l'apertura e la coda di F 26–28. Per
rileggerla come affermazione attribuita occorre recuperare contenuto e
fonte. Il contabile riconosce una menzione anche in una domanda. Il suo
successo da solo non prova quel ritorno.

## V. Che cosa può già rientrare

Nel capitolo 67, a `13d2d527`, erano rimaste due formulazioni in
conflitto. Il §III diceva che il motore cerca prove di un obiettivo.
La sintesi diceva che bastava lasciarlo finire per ottenere lo stato
fermo. **Sul turno A la seconda formulazione cade.** Anche con tempo
illimitato, la richiesta di un testo è soddisfatta al primo successo.
E raccogliere tutte le definizioni di F 86–88 lascerebbe ancora
indistinguibili B e C.

Ecco fin dove arrivano i cinque circuiti del punto di ripresa.

**1. Dal residuo alla domanda.** In [contact.p0](../../kb/core/contact.p0#L224)
224–239, 300–315 e 324–346 il residuo ha già un punto di vista. Servono
un riferimento ammesso, una parola piena ripetuta, ruoli e un fatto
binario che li leghi. Si cerca dalla relazione nominata o dalle entità
e da una relazione leggibile. Si tolgono, fra l'altro, le parole dei
ruoli, le funzionali e quelle già spiegate. Si raccolgono parole
distinte, perdendo la posizione. Per A l'unica ripetizione letterale
è *do*, una [stopword](../../kb/core/lexicon.p0#L1171) che la
[grammatica](../../kb/core/grammar.p0#L1074) fa contare come funzionale
([classificazione](../../kb/core/input-structure.p0#L269)). Sugli stessi
token il contatto si ferma **prima** di formare il residuo.

Un nome può essere una parola o la fila dopo un possessivo (166–180).
Dopo la risposta, se il turno non è negato e non risulta già una nuova
scrittura di episodio, controesempio o uso, il quasi-contatto conserva
residui da due a quattro parole (727–746). Un'altra via conserva il
riferimento mancato per turni brevi con condizioni proprie, fra cui
l'esclusione delle domande (862–879). Nessuna delle due ha come ingresso
una risposta parziale di F.

Esistono almeno quattro modi di trovare una mancanza.

| Che cosa la rende visibile | A che cosa arriva |
|---|---|
| [Obbligo e copertura](../../kb/core/procedures.p0#L1082), 1082–1108, [sorgenti](../../kb/core/meta.p0#L343), 343–358 | Per un attributo atteso dalla maggioranza dei pari si deriva anche il rimedio `ask_user`. Il nome del rimedio da solo non pone la domanda |
| [Classi che ricorrono insieme](../../kb/core/composition.p0#L535), 535–590 | Pertinenza e sostegno scelgono di che cosa chiedere. L'induzione può formulare una domanda sul verso della relazione |
| [Valore o referente mancante](../../kb/core/turn-frames.p0#L999), 999–1015 e 1061–1078 | Con la strategia adatta, il piano può fare una domanda prioritaria su un'entità o su un ordinale |
| [Clausola rimasta illeggibile](../../kb/core/turn-frames.p0#L206), 206–219, R 7719–7727 e 7784–7790 | Resta il nodo con esito `unread`. Due nomi nella stessa clausola già servita non producono per questo due ricevute |

**2. Il rientro nel turno.** Una regola può usare il risultato di
un'altra. I contabili dopo la risposta, R 4091–4127, possono leggere ciò
che i precedenti hanno scritto. Un caso arriva fino alla voce.
[Due coppie comuni](../../kb/core/bridges.p0#L131) possono far proporre
un ponte fra relazioni. La KB sceglie la prima proposta (142–143),
apre una questione (192–194) e formula la domanda (146–147), che R
4140–4155 accoda. Qui è la **KB** a scegliere una sola domanda.
L'assenso può scrivere il ponte al turno dopo (153–161, 196–211).
Il motore percorre l'elenco una volta. Una scrittura dell'ultimo
contabile non richiama automaticamente il primo. La
[ripresa di un arresto](../../kb/core/discourse.p0#L716) dopo una lezione
è un'altra possibilità, condizionata all'esito precedente. Un semplice
`answered` non figura fra gli [arresti](../../kb/core/meta.p0#L763).

**3. Le prove come fatti.** [`kb_derivation`](../../src/kb.c#L3284)
permette di cercare le prove di un obiettivo. La
[vista per la risposta prioritaria](../../kb/core/derivation.p0#L101)
riceve da R 5758–5765, solo nella traccia profonda, il testo **già
scelto** e restituisce fino a 24 dipendenze in quella chiamata. Una prova
dell'altro testo non soddisfa l'obiettivo. E due prove del medesimo
testo possono avere origini diverse.

**4. Il ritiro per strato.** [Contact 517–552](../../kb/core/contact.p0#L517)
distingue il sostegno diretto da quello tramite ipotesi. Un fatto con
sostegni registrati viene sospeso quando nessuno regge. Un sostegno
diretto lo conserva. Il [motore](../../src/kb.c#L5213) consulta la
sospensione in lettura (5213–5231, 5260). È possibile perdere un uso
senza cancellare l'episodio.

**5. La formazione.** [Contact 762–795](../../kb/core/contact.p0#L762)
confronta due quasi-contatti su relazioni diverse. Se togliendo la parte
comune resta un nome per parte, può formare uno strumento e rileggere i
due episodi. In A manca già l'oggetto da confrontare. Aggiungere altre
definizioni può aumentare i temi trovati senza insegnare quale ruolo
abbia il secondo nome.

## VI. Una prova per «viva»

Il [banco sull'ambiguità](../labs/l3/I2/ambiguita.p0t#L10), righe 10–48,
contiene già un confronto utile. Riporto le battute come condizioni del
banco. L'accostamento improprio è intenzionale.

- «Einstein was born in Ulm, so his Geburtsort is Ulm.»
- «Steel is made of iron, so iron is its Geburtsort.»

Si supponga, come richiede il banco, che restino due episodi per lo stesso
nome, uno per `born_in` e uno per `made_of`. I fatti di ancoraggio sono
in [world-facts.p0](../../kb/core/world-facts.p0#L632), 632–635 e
[1833–1835](../../kb/core/world-facts.p0#L1833). Che il turno arrivi
all'allineamento giusto e alla registrazione della forma nominale è
una premessa. Anche il contabile del contatto (35–42) è chiamato con
una domanda booleana.

| Battuta | Che cosa deve cambiare |
|---|---|
| «What is the Geburtsort of Napoleon?» | [Contact 373–389](../../kb/core/contact.p0#L373). Le due relazioni candidate sospendono entrambi i ponti. Se vince questa risposta, parrot0 chiede «Can you give an example that distinguishes them?» |
| «Glass is made of sand, but sand is not its Geburtsort.» | Contact 126–137. Se si riallineano vetro e sabbia con quel nome, la negazione produce un controesempio per `made_of`. Deve restare vero il fatto sul vetro |
| «What is the Geburtsort of Napoleon?» | Cade la concorrente. Con forma nominale e possessore nella direzione giusta, 415–419 rendono disponibile `relation_noun(born_in, geburtsort)`. Il dato su Napoleone era già lì |

Una via fino al valore è [`holds`](../../kb/core/procedures.p0#L2010),
2010–2012. Per il valore secondo, «X is the Geburtsort of Napoleon»
richiede `born_in(napoleon, X)`. Il
[lettore di domande](../../src/brain/10-memory-knowledge.c#L25125),
25125–25180 e 25190–25206, può usare la mappa direttamente e, in mancanza
di risultati, interrogare anche `holds`. L'attesa del banco è *Ajaccio*.
Il passaggio decisivo è che il nome torni a scegliere una relazione.
La lezione non contiene né Napoleone né la risposta.

**Che cosa separa le spiegazioni.** Un altro esempio positivo di nascita
lascia in piedi l'altra candidata. Un controesempio pertinente la
sospende anche se era comparsa per prima. Il banco cambia parola e
ordine alle righe 50–67. Per trasferimento, sul foglio, la stessa mappa
deve raggiungere anche Pisa per Galileo Galilei se si lega il nome
composto. Togliendo solo il controesempio, a parità di tutto il resto,
si riapre l'ambiguità. Il banco alle righe 42–48 compie un'ablazione
tecnica diversa. Sospende l'ultimo ponte e conserva gli episodi.

**Il limite.** La domanda di chiarimento è generica. Il banco fornisce
un esempio che il contatto sa allineare. La regola di negazione guarda
l'intero turno e non dimostra da sé a che cosa si applichi *not*.
E il turno della lezione non deve riconoscersi come risposta alla
domanda precedente per produrre il controesempio. La stessa correzione
spontanea avrebbe lo stesso effetto. Il confronto isola una revisione
della lettura. Non prova che parrot0 sappia costruire da sé l'esempio
decisivo o risolvere la coordinazione del §I.

## VII. Quanto occorre calcolare

In [turn-frames.p0 973–1000](../../kb/core/turn-frames.p0#L973) c'è già
un'alternativa all'enumerazione completa per un impegno preciso.
La chiave è la terna relazione, entità, valore. Per sapere che c'è
almeno una lettura ne basta una. Per saperne sostenute almeno due ci
si ferma alla prima diversa. Per dirne unica una bisogna escludere
ogni diversa. Una ricerca interrotta non lo permette
([`naf`, 3865–3874](../../src/kb.c#L3865)). Questa terna non è la chiave
di F e due valori distinti non sono necessariamente incompatibili.

**Conto locale.** Supponiamo dati due compiti indipendenti, con m e n
letture ammesse, tutte combinabili. Scrivere ogni coppia richiede mn
coppie. Tenere i due insiemi e il fatto che sono indipendenti richiede
m + n elementi e quel legame. Per dieci compiti con due letture ciascuno
sono 1.024 combinazioni contro venti elementi e la regola di composizione.
Il conto riguarda lo spazio delle alternative, a letture già trovate.
Non stima il tempo di trovarle. Se il secondo nome riprende una scelta
del primo, il prodotto può contenere coppie impossibili. Bisogna
conservare almeno la dipendenza che le esclude.

Anche in un solo ramo c'è un costo evitabile. Per k temi corrispondenti,
con una definizione per tema e nessun contenimento, la prova diretta di
F 40–42 ripetuta per tutti deve scartare k(k − 1) coppie ordinate fra
loro. Per i due di A sono due confronti, oltre alla ricerca degli altri
temi. Ogni parola può avere più prove. Il conto non include le
ripetizioni del risolutore. Il motore ha [limiti di passi e profondità](../../src/kb.c#L41)
e [`findall`](../../src/kb.c#L4600) ha un limite proprio e una lista di
dimensione finita. Alle righe 4652–4659 il segnale
`aggregate_incomplete` dipende da `F.budget_hit` durante la registrazione.
Una lista ottenuta non certifica da sola la copertura.

**Dove resta la scelta di chi scrive.** Ho dato io la divisione in
compiti. Se il primo oggetto ha già una risposta, si può ricavare il
passo successivo confrontando due letture del legame fra i nomi.

| Rapporto ammesso | Che cosa resta da fare |
|---|---|
| Il secondo oggetto è richiesto insieme al primo | Giustificare la funzione del secondo |
| Il secondo serve a individuare il primo, già identificato | Ci si può fermare |
| Restano possibili entrambi i rapporti | Stabilire se la domanda si estenda al secondo |

Perciò, se manca anche la seconda definizione, chiarire il rapporto può
risparmiare una ricerca. Se invece sono disponibili entrambe le
definizioni, la stessa incertezza rimane. Il passo che apre o chiude
il lavoro è una conseguenza del rapporto fra i nomi e lo scopo.
Come quel rapporto si ricavi dalle parole in questi turni resta da
spiegare. Il risparmio del conto dipende da quel passaggio.

## VIII. Che cosa controllare su un turno

Per A si possono distinguere quattro esiti già sulla carta.

| Che cosa si trova | Dove guardare |
|---|---|
| Manca una parola del nome negli span ma c'è nella sequenza intera | Confine di pubblicazione, prima di F |
| Ci sono entrambe le chiavi ma si dice di un solo oggetto | Prima individuare chi ha risposto. Se è F 86–88, il limite di R 5748 basta a spiegarlo |
| Si dicono entrambe le definizioni anche in B e C | Si sono recuperati i temi. Manca ancora la distinzione di ruolo |
| In A e D si risponde per entrambi, in B e C solo per quello chiesto | Cercare quale via ha legato i nomi alla richiesta. Verificare che ogni fonte segua ciò che si è detto |

Una traccia della risposta scelta da sola non separa i primi due casi.
La predizione locale cadrebbe se, a parità delle premesse del §II, la
sola via F 86–88 legasse *and* a un secondo obbligo o producesse con una
sola soluzione entrambe le definizioni distinte. Una risposta completa
da un'altra via cambierebbe la diagnosi sul turno, lasciando intatta
quella sulla clausola.

**Prossima domanda.** «What do a fire blanket and a fire extinguisher
do?» Aggiungere il secondo *fire* rende disponibile un fatto sulla
composizione dell'ultimo oggetto. Dove, fra la lettura del verbo e la
risposta, parrot0 può stabilire se quel fatto risponde a ciò che gli
è stato chiesto? Invertire i due nomi deve conservare i due impegni.
