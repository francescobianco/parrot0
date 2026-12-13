# 60. Quando basta una parte della conoscenza

> **Statuto.** Teoria della selezione e della revisione. Il §II fissa
> il significato della garanzia. I §§III–IV ne danno una costruzione
> per regole positive in un campo finito. Il §VI confronta la costruzione
> con clausole esistenti a `d6233757`. Nessuna esecuzione del motore.

Il [capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md) permetteva di
ignorare un intero gruppo di variabili quando si sapeva che il campo era
un prodotto e nessuna operazione utile collegava le parti. Avevamo reso
la separazione molto esigente. Per pensare a una cosa sola avremmo dovuto
sapere prima come è fatto tutto il resto?

C'è una possibilità più economica. **Si può sapere abbastanza per un
impegno anche ignorando se il resto del mondo sia indipendente.** Se
conosco un limite che basta, come nel caso delle somme, posso ignorare
perfino relazioni fra gli addendi che certamente esistono. La questione
diventa come ricavare ciò che basta e riconoscere il giorno in cui smette
di bastare.

## I. L'abilità manifesta

Un soggetto capace di concentrazione può arrivare a una conclusione
giustificata senza risolvere ogni questione che incontra. Quello stesso
soggetto deve saper tornare su ciò che aveva tralasciato. Distinguiamo
tre pretese sul suo comportamento.

- Riesce a dare **una soluzione valida** mentre molte informazioni mancano.
- Riconosce quando quella soluzione è **l'unica** oppure la meno costosa.
- All'arrivo di una nuova premessa sa dire **quale delle due affermazioni
  precedenti** debba essere riesaminata.

La seconda può cadere lasciando intatta la prima. Una nuova via più breve
per una dimostrazione fa perdere il primato alla vecchia. I passi della
vecchia possono restare tutti validi. Una teoria che registra soltanto
quali premesse sorreggono la vecchia via non spiega il cambiamento.

## II. Che cosa significa avere visto abbastanza

Sia K ciò che il soggetto è autorizzato ad assumere. Sia Ω(K) la famiglia
non vuota dei completamenti ammessi da quelle assunzioni. Un completamento
specifica anche le parti ignote che hanno senso per il compito. Se
possono cambiare le regole, le fonti affidabili o gli strumenti, occorre
includere anche queste variazioni. Per ogni completamento w, A(w) raccoglie
gli esiti che soddisfano l'impegno G.

Consideriamo una parte S di K, compresi i vincoli che danno significato
alle sue affermazioni. Lasciare aperto il resto allarga le possibilità,
quindi Ω(K) è contenuto in Ω(S). Per autorizzare una mossa m basta che

    m appartenga ad A(w) per ogni w in Ω(S).

La dimostrazione è l'inclusione appena scritta. È la stessa nozione di
risposta comune del [capitolo 20](2026-12-13-pertinenza-e-scelta.md),
applicata alla porzione di conoscenza usata come ragione. L'idea di
confrontare i completamenti è classica nello studio delle
[risposte certe su dati incompleti](https://ijcai.org/proceedings/2015/609).

Due conseguenze hanno peso per la cognizione.

**Prima.** Se aggiungo un vincolo compatibile che restringe Ω, la garanzia
sopravvive. Se aggiungo una regola che ammette una via prima esclusa, posso
aver cambiato le ipotesi che definivano Ω. Un'aggiunta alla memoria può
essere una revisione del modello. Occorre stabilire quale dei due eventi
sia avvenuto. Se Ω diventa vuoto si apre un conflitto.

**Seconda.** Chi vuole preservare proprio la prima scelta di un decisore
deve includerne le preferenze nell'impegno. Chi vuole preservare solo
la disponibilità di una soluzione può fermarsi prima. La stessa prova può
essere sufficiente per agire e insufficiente per descrivere tutte le
alternative.

Questo è un criterio semantico. Usarlo alla lettera richiederebbe di
conoscere i completamenti. Scendiamo a una famiglia in cui possiamo
costruire le ragioni senza enumerarli.

## III. Il circuito che sostiene e quello che esclude

Prendiamo un obiettivo q. Un'obiezione r, se fondata, impedisce di
impegnarsi su q. Vi possono essere altre risposte rivali. Per ora
supponiamo di sapere quali obiezioni contano per l'impegno.

| Che cosa cerchiamo | Fra più vie che portano alla stessa conclusione | Fra le premesse necessarie di una via |
|---|---|---|
| Un sostegno | Basta una via valida | Occorrono tutte, legate insieme |
| Una ragione per escludere la conclusione | Occorre coprire tutte le vie ammesse | Basta una premessa impossibile per via |

Lo scambio fra *una* e *tutte* genera due direzioni dell'attenzione.
Quando cerco un sostegno, una via finita che riesce può fermare la
ricerca. Quando cerco di escludere una via, il primo impedimento
dimostrato mi permette di lasciarne aperte le altre premesse. Una nuova
via verso la stessa conclusione può cambiare soltanto il secondo lavoro
finché la prima prova rimane in piedi.

La struttura si ripete a ogni profondità. Una premessa che devo escludere
può avere dieci produttori. Una premessa che devo sostenere può avere
una sola prova con dieci condizioni. Anche a parità di numero di legami
cambia quale passo permette di fermarsi.

**Il punto di rientro.** Una richiesta di esclusione senza copertura
apre un altro problema, per esempio trovare una legge di incompatibilità,
una definizione esaustiva o la fonte che delimita gli ingressi. Finire
la scansione delle regole attuali risponde a una domanda sulla KB attuale.
L'incompatibilità fra due proprietà può dare una risposta sul dominio
anche in presenza di membri ancora ignoti.

## IV. Una costruzione esatta in presenza di cicli

Fissiamo un insieme finito di proposizioni con argomenti già legati.
Consideriamo fatti e regole positive. Una conclusione vale nel modello
se ha una derivazione finita a partire dai fatti. Una regola il cui corpo
è vuoto è un fatto. I collegamenti ammessi fra variabili fanno parte
della formazione delle istanze.

Indichiamo con L le clausole garantite e con U un insieme che comprende
tutte le clausole ammesse. Ogni completamento P soddisfa L ⊆ P ⊆ U.
Anche un possibile fatto diretto è una via e va incluso in U. Per ora
supponiamo che L e U siano essi stessi completamenti ammessi. Scriviamo
D(P) per le conclusioni con prova finita in P.

    D(L) ⊆ D(P) ⊆ D(U).

Ogni passo di una prova resta disponibile quando si aggiungono clausole
positive. Ripetendo l'argomento sull'altezza della prova si ottengono
le due inclusioni. Ne seguono tre risultati.

| Dove cade q | Che cosa si sa |
|---|---|
| In D(L) | C'è una prova che resiste a tutti i completamenti |
| Fuori da D(U) | Nessun completamento ammesso ne dà una prova |
| In D(U) e fuori da D(L) | L e U stessi testimoniano due esiti diversi |

Se L o U sono approssimazioni che combinano possibilità incompatibili,
le prime due righe restano valide. La terza diventa un limite del metodo.
Per esempio, due premesse richieste insieme possono essere ammesse una
per volta e incompatibili fra loro. All'altro estremo due prove alternative
possono coprire insieme tutti i casi senza una prova comune a tutti.
Ritroviamo il problema dei legami del capitolo 59, §V.

### Come giustificare la seconda riga localmente

Per escludere q cerchiamo un insieme B di proposizioni che contenga q.
Per ogni regola ammessa in U con testa in B deve esserci **almeno una
premessa che appartiene a B**. Un fatto ammesso con testa in B rende
impossibile questa condizione.

**Proposizione.** Un tale B esiste esattamente quando q è fuori da D(U).

**Dimostrazione.** Se una proposizione di B avesse una prova, scegliamo
fra tutte le prove di membri di B quella di altezza minima. Il suo ultimo
passo richiederebbe una premessa di B con prova più corta. Impossibile.
Nell'altro senso prendiamo tutte le proposizioni fuori da D(U). Una regola
che ne concludesse una usando soltanto premesse in D(U) darebbe una prova
finita della conclusione. Ogni regola deve quindi avere almeno una
premessa nell'insieme scelto.

È il caso positivo degli [insiemi infondati di Van Gelder, Ross e
Schlipf](https://www.cs.columbia.edu/~kar/pubsk/wfjacm.pdf).
Per il nostro problema importa la forma del controllo. Si può partire
da q, prendere per ogni suo produttore una premessa da escludere e ripetere
lo stesso lavoro. Un fatto ammesso obbliga a tornare sulla scelta di quella
premessa. Un ritorno su un membro già incluso chiude un arco. La garanzia
arriva quando si sono coperti **tutti** i produttori dei membri raccolti.
Nel caso finito, esplorando tutte le scelte senza ripetere gli stessi
insiemi si trova un B se esiste. Il numero di insiemi può essere esponenziale.

Per vedere la differenza, supponiamo che l'unica via per a richieda b,
e che b possa provenire da a oppure dalla congiunzione di c e d.
Se per c è escluso ogni ingresso, B formato da a, b e c basta. L'intero
ragionamento su d può restare aperto. Se una nuova fonte ammette c,
l'argomento su B decade e **d diventa interessante**. Anche allora a
potrebbe restare escluso, stavolta grazie a d. La semplice constatazione
del ciclo fra a e b avrebbe dato lo stesso segnale prima e dopo.

### Da dove viene U

La proposizione permette di chiedere copertura soltanto per le teste
raggiunte dall'esclusione. Per ogni testa occorre però una ragione che
autorizzi l'elenco o che copra in blocco gli altri ingressi possibili.

- Per la derivabilità nella KB a un istante fissato può bastare la
  conoscenza completa della semantica dei produttori applicabili e delle
  istanze ammesse. Anche regole indirette, equivalenze e chiamate a
  relazioni determinate durante la ricerca possono produrre un ingresso.
- Per una proprietà del mondo può bastare una definizione necessaria,
  un vincolo di esclusione o una dichiarazione di esaustività valida per
  quel campo, soggetto e tempo. Le regole sufficienti osservate finora
  lasciano aperte altre cause.
- Dove è ammesso un ingresso arbitrario non censito, per prudenza U
  include la possibilità del fatto diretto. Quella testa da sola non può
  entrare in B. Può ancora funzionare un'altra premessa della stessa via.

Un'osservazione finita non implica di per sé esaustività. Se è ammesso
un nuovo produttore che concorda con ogni caso osservato e diverge su
quello aperto, i due modelli sono indistinguibili dai dati disponibili.
Occorre vincolare la famiglia delle leggi o mantenere il giudizio
condizionale. Qui si ferma la pretesa di ricavare la chiusura dal solo
accumulo di casi.

## V. Che cosa deve restare in memoria

La prova positiva può conservare una via. Per l'esclusione occorre
conservare anche la **ragione per cui non ci sono altre vie da controllare**.
Il contenuto richiesto si può leggere direttamente dalla dimostrazione.

| Mutamento | Parte da riesaminare per prima | Che cosa può sopravvivere |
|---|---|---|
| Cade una premessa della prova scelta | I passi che la usavano nella stessa istanza | Un'altra prova e le esclusioni indipendenti |
| Diventa ammesso un fatto o un produttore con testa in B | La copertura di quella testa. La nuova regola ha già una premessa in B? | L'intero B se anche il nuovo ingresso è bloccato |
| Cambia una premessa estranea a B e alla prova | Il motivo per cui l'aggiunta è davvero esterna, comprese le identità | Entrambe le ragioni se teste, legami e campo restano invariati |
| Cambia l'impegno da validità a unicità | La ricerca delle rivali e la copertura del loro repertorio | La prova di validità |
| Si ritira la dichiarazione di esaustività | Tutte le esclusioni che ne dipendevano | I sostegni positivi indipendenti dalla dichiarazione |

Per riconoscere un produttore che ieri mancava serve poter ritrovare
l'obbligo per **testa e legami compatibili**, anche se nessuna derivazione
passata ha mai usato quel produttore. Una modifica dell'identità fra
relazioni può cambiare quali teste siano compatibili. Il ricordo di
quali clausole c'erano non basta per individuare tutti i nuovi ingressi.

Il [capitolo 44, §4](2026-12-13-titolo-e-robustezza.md) lasciava aperte
le assenze e le risposte rivali. Per un impegno della forma «q sostenuta
e nessuna rivale sostenuta» con rivali note, una prova di q in L e
un'esclusione delle rivali in U danno la garanzia. Il significato rimane
quello di derivabilità. Per passare alla falsità nel mondo occorre una
premessa ulteriore che colleghi verità e derivabilità in quel campo.

## VI. Risalire da parrot0

| Conoscenza esistente | A quale parte può contribuire | Limite della deduzione |
|---|---|---|
| [epistemic-status.p0, righe 49–58 e 122–123](../../kb/core/epistemic-status.p0) | `closed_world_answer` può ricevere una dichiarazione di chiusura oppure usare `class_excludes` e l'appartenenza a una classe incompatibile | Il secondo percorso dà una ragione locale. L'estensione intera della classe può restare aperta |
| [epistemic-status.p0, righe 72–94](../../kb/core/epistemic-status.p0) | Un altro ramo cerca una classe definita da regole, senza membri diretti osservati e senza dipendenze da fatti riconosciute da `class_rests_on_facts` | Le due clausole di quest'ultima vista guardano a distanza uno e due. La profondità della dipendenza nel §IV è arbitraria |
| [clause-content.p0, righe 39–69](../../kb/core/clause-content.p0) | `clause_head`, `clause_premise` e `clause_node` espongono la clausola con i legami fra posizioni. Le variabili sono numerate entro la clausola | La struttura di una regola è accessibile. L'istanza della sua applicazione e l'esaustività delle vie richiedono ulteriori ragioni |
| [derivation.p0, righe 24–55](../../kb/core/derivation.p0) | Si distinguono dipendenze da contenuti, assenze, aggregati, alternative e troncamenti | Un riferimento a un obiettivo assente individua ciò che va riesaminato. Da solo non fornisce la copertura richiesta da B |
| [composition.p0, righe 40–73 e 317–325](../../kb/core/composition.p0) | Sono nominabili diverse cause di ricerca incompleta e il rischio di negazione ingiustificata | L'assenza di un segnale di interruzione non dimostra l'esaustività sul mondo |

Un passaggio è collegato fino al consumatore. In
[10-memory-knowledge.c, righe 1169–1174](../../src/brain/10-memory-knowledge.c)
`negation_supported` consulta il negativo esplicito e poi
`closed_world_answer`. È quindi importante distinguere le ragioni che
arrivano alla stessa vista.

**Un limite dimostrabile della singola vista.** Consideriamo una catena
di definizioni con tre archi di dipendenza e con fatti diretti soltanto
alla fine. Le due clausole di `class_rests_on_facts` non raggiungono
quei fatti. Inoltre una sorgente aperta può avere ancora zero fatti.
Anche una visita a profondità arbitraria che cercasse solo fatti già
registrati lascerebbe irrisolta questa seconda difficoltà. È un limite
del criterio preso da solo. Da questa lettura non segue una previsione
di risposta dell'intero profilo.

**Conclusione per la teoria.** Esistono già ragioni locali di esclusione,
accesso alla struttura delle clausole e segnali di incompletezza.
La proprietà da accertare è se si possa risalire da un impegno preciso a
un insieme di ragioni che copre anche gli ingressi alternativi e che si
riapre al cambio del campo. Il teorema riguarda un frammento positivo.
Negazione per fallimento, aggregati, cambi di preferenza e azioni con
effetti richiedono di esplicitare la loro semantica prima di trasferirlo.

Il [capitolo 61](2026-12-13-formare-il-prossimo-passo.md) applica la
distinzione tra sostegno ed esclusione a un compito più ampio. Come
può un soggetto ricavare quale distinzione gli serve ancora per costruire
un piano?
