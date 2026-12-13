# 61. Come si forma il prossimo passo

> **Statuto.** Una costruzione su problemi finiti. Il §II ricava la
> proprietà che deve avere un passo intermedio. I §§III–V mostrano come
> possa emergere una strategia e quando si trasferisca. Il §VI risale
> dalla conoscenza scritta in parrot0 a `d6233757`. Nessun esperimento.

## I. Un'abilità che vorremmo veder emergere

Un soggetto possiede operazioni che sa eseguire separatamente. Davanti a
un obiettivo nuovo ricava **quale proprietà debba avere un'operazione
ancora da scegliere**. Cerca un modo per realizzarla fra le cose che sa
fare. Se cambia una risorsa, riorganizza la sequenza. Se cambia dominio,
sa riconoscere quando la stessa strategia continua a valere.

Il [capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md) dava un criterio
per giudicare un'osservazione disponibile guardando tutti i suoi seguiti.
Proviamo a percorrere la strada inversa. Fissiamo ciò che saremo capaci
di fare **dopo** il primo passo. Che cosa possiamo già dire del primo,
prima di sapere quale strumento lo realizzerà?

## II. Ricavare dallo scopo una richiesta intermedia

Restiamo per ora nel campo delle osservazioni affidabili che non cambiano
il mondo. H è un insieme finito non vuoto di situazioni, A(h) le mosse
finali valide in h. Fissiamo il repertorio e le risorse che resteranno
dopo il primo passo. Un gruppo di situazioni è risolvibile se esiste un
piano comune che, adattandosi agli esiti, garantisce il risultato entro
quelle risorse.

Se un gruppo è risolvibile lo è ogni suo sottoinsieme non vuoto. Basta
eseguire lo stesso piano, ignorando i rami che non potranno presentarsi.
Questo richiede che gli strumenti restino disponibili quando restringiamo
il gruppo.

Chiamiamo **ostacolo** un gruppo non risolvibile con le risorse residue,
minimo per inclusione. A zero osservazioni residue ritroviamo esattamente
gli ostacoli del [capitolo 20](2026-12-13-pertinenza-e-scelta.md).
Con più osservazioni un gruppo può essere un ostacolo pur avendo tutti
i suoi membri distinguibili a coppie.

**Proposizione.** Un primo passo deterministico garantisce di poter
finire se e solo se, su ciascun ostacolo, produce almeno due esiti
distinti.

**Necessità.** Se l'esito è costante su un ostacolo, il ramo corrispondente
lo contiene ancora intero. Se quel ramo fosse risolvibile lo sarebbe
anche l'ostacolo.

**Sufficienza.** Se un ramo possibile fosse irrisolvibile, togliendo
situazioni finché si può senza renderlo risolvibile otterremmo un ostacolo
interamente contenuto nel ramo. Su quell'ostacolo il primo esito sarebbe
costante.

La proprietà richiesta è dunque un insieme di condizioni sulla relazione
fra situazioni ed esiti. Si può formularla prima di assegnare un nome
all'operazione. Per una lettura binaria, occorre dividere le situazioni
in due parti in modo che nessun ostacolo resti tutto dalla stessa parte.
Un ostacolo di un solo membro dimostra che nessuna prima lettura del tipo
considerato può bastare. Se strumenti diversi consumano risorse diverse,
si ricavano condizioni distinte per ciascuna specie di costo.

## III. Un circuito di formazione guidato da ciò che impedisce di finire

1. Il fine determina quali gruppi potrebbero già concludere con la stessa
   mossa. Il repertorio residuo determina quali altri gruppi potrebbero
   concludere con un piano.
2. Una prima mossa candidata produce rami. Se un ramo fallisce, si cerca
   al suo interno un ostacolo. Lo si può ridurre provando a togliere
   una situazione alla volta con il criterio esatto del capitolo 59.
3. Il gruppo trovato diventa un requisito per **tutte** le candidate che
   lasciano le stesse risorse. Ogni mossa che lo lascia intero è esclusa.
   Il requisito può anche diventare una richiesta alla memoria di una
   relazione i cui valori cambino entro quel gruppo.
4. Si ripete finché si ha un piano per ogni ramo della mossa prescelta,
   oppure una ragione per escludere tutte le mosse ammesse, oppure un
   residuo di ricerca.

Con un repertorio finito e un giudizio esatto sui rami, ogni insuccesso
dimostrato elimina almeno la candidata che l'ha prodotto. Il procedimento
termina anche se l'ordine iniziale è arbitrario. Se la ricerca interna
è interrotta, la mancanza di un piano trovato non autorizza il passo 3.
Se il repertorio è aperto, aver escluso ogni candidata incontrata lascia
una **specifica per un'operazione da cercare o da imparare**.

Fin qui il costo può essere grande quanto enumerare i sottoinsiemi di H.
La questione interessante per parrot0 è quando gli ostacoli abbiano una
struttura che si possa derivare una volta per un'intera famiglia.

## IV. Una famiglia in cui emerge la strategia

Ci sono n alternative ordinate, esattamente una corretta. Il compito è
identificarla. Il soggetto dispone di b letture binarie. Ogni lettura
può verificare una singola alternativa. Al massimo t delle b letture
possono invece confrontare l'alternativa corretta con una soglia scelta
nell'ordine. Ogni soglia fra alternative residue è accessibile. Gli esiti
sono esatti. Il limite vale su ciascun percorso effettivamente seguito.

Le operazioni date sono l'uguaglianza e il confronto. Nessuna premessa
indica quale delle due usare per prima o dove porre la soglia.

### Quanto lavoro può restare dopo una lettura

Indichiamo con F(b,t) il massimo numero di alternative che il soggetto può
distinguere con certezza. Con zero letture si può concludere soltanto
quando rimane una possibilità. Con sole verifiche individuali si possono
distinguere b + 1 alternative. Nel caso peggiore ciascun esito negativo
ne elimina una e l'ultima rimane per esclusione.

Con entrambe le operazioni disponibili si ottiene, per b e t positivi,

    F(b,t) = massimo fra 1 + F(b−1,t) e 2 × F(b−1,t−1).

Una verifica individuale lascia un ramo con un solo caso e l'altro con
la capacità residua. Una soglia lascia due rami con la stessa capacità
residua. Questi sono limiti superiori. Sono anche raggiungibili, perché
è possibile scegliere un singolo candidato o collocare la soglia fra
i due gruppi della grandezza richiesta. Lo stesso vale per ogni numero
minore di alternative, riducendo i gruppi.

Ponendo s uguale al minore fra b e t si ottiene

    F(b,t) = 2ˢ × (b − s + 1).

**Dimostrazione.** I casi b = 0 e t = 0 sono quelli appena trattati.
Per 0 < t < b, sostituendo la formula per b−1, il confronto dà
2ᵗ × (b−t+1) e la verifica dà 1 + 2ᵗ × (b−t). Il primo valore supera
il secondo di 2ᵗ − 1. Per t ≥ b il confronto dà 2ᵇ e la verifica
1 + 2 elevato a b−1, che può solo pareggiare o fare peggio. L'induzione
è conclusa. L'estremo in cui si può sempre confrontare è il consueto
[albero di ricerca binaria](https://www.cs.princeton.edu/courses/archive/spr10/cos116/lectures/cos116lec05.pdf).

| Letture disponibili b | Solo verifiche individuali | Al massimo un confronto | Al massimo due confronti | Confronti senza ulteriore limite |
|---:|---:|---:|---:|---:|
| 1 | 2 | 2 | 2 | 2 |
| 2 | 3 | 4 | 4 | 4 |
| 3 | 4 | 6 | 8 | 8 |
| 4 | 5 | 8 | 12 | 16 |

### Come nasce il parametro di una mossa che nessuno ha preparato

Se il primo passo consuma un confronto, ciascun ramo ha capacità
C = F(b−1,t−1). Perciò ogni gruppo di C+1 alternative è un ostacolo
minimo per il seguito, quando esistono gruppi così grandi. Al §II
basta sostituire la grandezza degli ostacoli. Per una soglia che lascia
k alternative da una parte e n−k dall'altra, la condizione è

    n − C ≤ k ≤ C, con 1 ≤ k < n per una separazione effettiva.

Una verifica individuale può bastare per n > 1 esattamente quando
n−1 ≤ F(b−1,t). Con sei alternative, tre letture e un solo confronto,
la verifica iniziale ne può lasciare cinque e se ne potrebbero gestire
soltanto quattro. Il confronto ne può lasciare al massimo tre per parte.
**La prima mossa è obbligata e il taglio cade dopo la terza alternativa.**
Dopo quel passo, consumato il confronto, si procede per esclusione
individuale.

Con cinque alternative, a parità di risorse, anche la verifica individuale
è possibile. Un confronto può tagliare dopo la seconda o la terza.
Imporre sempre il punto medio avrebbe nascosto una libertà reale.
Se il costo per leggere alcune soglie è maggiore, quella libertà acquista
valore.

La derivazione ha prodotto insieme una strategia, il campo in cui è
obbligata e quello in cui è soltanto una possibilità. Non attribuiamo
al soggetto la scoperta spontanea della formula per induzione. Qui
l'abbiamo ricavata noi. Resta da spiegare come un sistema passi dalle
singole derivazioni alla legge che le riassume.

## V. Che cosa si trasferisce e che cosa deve restare accessibile

Per giudicare se si può finire, in questa famiglia bastano tre numeri,
**n, b, t**. Qualunque insieme ordinato di n elementi ammette le stesse
divisioni per rango. Una verifica singola ha le stesse dimensioni dei
rami ovunque. Per induzione su b, due problemi con la stessa terna
ammettono quindi le stesse scelte di tipo di mossa e di rango.

Per eseguire il piano occorre ancora sapere quale oggetto occupa quel
rango, come realizzare materialmente il confronto e come riportarne
l'esito alle alternative. Per pronunciarsi alla fine occorre l'identità
del superstite. La differenza fra **stato sufficiente per scegliere** e
**stato sufficiente per eseguire** permette di astrarre senza perdere il
contatto con il caso.

Un trasferimento possibile riguarda l'apprendimento di una regola.
Se le ipotesi sono tutte soglie su una grandezza ordinata e si può
scegliere a quale valore osservarne l'esito, un'esperienza separa un
prefisso di ipotesi dalle rimanenti. Quando ogni taglio è realizzabile,
la strategia dei confronti si trasferisce dalle alternative del mondo
alle ipotesi sul meccanismo. Per trasferire anche la strategia mista
servono inoltre le verifiche di una singola ipotesi e gli stessi costi.
Un campione passivo di osservazioni può non offrire nessuno dei tagli
richiesti. È una differenza fra poter leggere un'esperienza e poterla
scegliere.

### Come si scopre che l'astrazione era troppo povera

Ritorniamo a sei alternative, tre letture, un confronto. In un campo si
può tagliare dopo il terzo elemento. In un altro si può tagliare solo
dopo il secondo o il quarto nell'ordine originario. Nel secondo campo
nessun confronto iniziale basta e neppure una verifica individuale può
bastare, come mostra il limite superiore del §IV. I tre numeri coincidono
ma il giudizio cambia. La coppia individua l'informazione da recuperare,
**quali partizioni siano effettivamente realizzabili**. Nei passi successivi
va anche saputo come questa disponibilità cambia nei rami.

Per questo specifico limite si può risalire dal fallimento a una richiesta
precisa. Con sei alternative esistono strumenti capaci di separarne tre
da tre? Potrebbe realizzare il taglio anche una relazione diversa dal
confronto, poiché dopo quel passo restano soltanto verifiche individuali.
Qui la proprietà cercata si è liberata perfino del riferimento all'ordine.

Il [capitolo 60](2026-12-13-quando-basta-una-parte.md) distingue ciò che
va garantito nei due sensi. Per autorizzare il piano basta un taglio
realizzabile e una continuazione valida per ogni esito. Per escludere
ogni piano occorre coprire le capacità di tutti gli strumenti ammessi.
Un limite superiore può bastare anche senza conoscerne i nomi. Una nuova
lettura con tre esiti, per esempio, riaprirebbe l'argomento sulle capacità.

### Da dove viene l'idea di contare le alternative

Nella dimostrazione abbiamo scelto noi n. Possiamo recuperare esattamente
la distinzione che n esprime partendo da qualcosa di più povero. Il
soggetto riconosce quando può concludere, quali operazioni sono del tipo
«verificare un candidato» e quali stati derivano dai loro esiti. Non gli
diamo una colonna con il numero delle alternative né un elenco di piani
risolutivi. Gli chiediamo di distinguere i problemi secondo **quali
risorse bastano a risolverli**.

Consideriamo per prime le risorse con zero confronti per gruppi. Formiamo
una successione di classi di problemi, seguendo il principio del
[capitolo 19, §5](2026-12-13-conoscenza-viva-e-stato.md). Qui si deve
scegliere un'operazione e considerare tutti i suoi esiti.

- D₀ contiene gli stati in cui è già autorizzata una conclusione.
- Dᵢ₊₁ contiene Dᵢ e ogni stato in cui esiste una verifica individuale
  tale che tutti i suoi esiti possibili portano in Dᵢ.

Per formare queste classi basta consultare le transizioni e il giudizio
di conclusione. La prima classe a cui uno stato appartiene è una
caratteristica ricavata dal lavoro che il soggetto può ancora fare.

**Proposizione.** Nella famiglia del §IV due stati entrano nella stessa
classe per la prima volta esattamente quando hanno lo stesso numero di
alternative. Inoltre ogni riassunto che decida se bastano le risorse,
per tutte le assegnazioni di b e t, deve distinguere queste classi.

**Dimostrazione.** Uno stato con una sola alternativa entra in D₀.
Con più di una, ogni verifica di un candidato rimasto produce un ramo
conclusivo e uno con un'alternativa in meno. Per induzione uno stato con
n alternative entra per la prima volta in D di indice n−1. Se due stati
con n e m alternative, n < m, avessero lo stesso riassunto, basterebbe
assegnare n−1 verifiche e zero confronti. Il primo è risolvibile, il
secondo no. Viceversa il §IV mostra che conoscere n basta per decidere
la risolvibilità a ogni assegnazione.

Quindi il numero di alternative, a meno di come si nominano le classi,
è il **riassunto minimo per questo giudizio attraverso tutte le risorse**
nel campo dichiarato. Con una sola assegnazione fissa possono bastare
distinzioni molto più grossolane. Il variare dei mezzi a disposizione
può far emergere una grandezza che un compito ripetuto sempre nelle
stesse condizioni non avrebbe mai richiesto.

Qui è il teorico a riconoscere che la classe ottenuta equivale a una
cardinalità. Il soggetto può già usare la classe senza averle dato quel
nome. Per sostituire la costruzione delle classi con un conteggio
economico deve ancora trovare un insieme di oggetti distinguibili che
perda esattamente un membro nel ramo negativo e ne lasci uno nel ramo
positivo. Questa è una condizione sul **cambiamento** di un insieme,
verificabile su una descrizione delle operazioni. Il solo accordo fra
conteggi ed esiti passati lascerebbe aperte altre spiegazioni.

## VI. Che cosa si riconosce nella conoscenza di parrot0

La distinzione fra sapere di un metodo, applicarlo e ricavarlo è
visibile nella KB. Occorre risalire da ogni via separatamente.

| Evidenza statica | Trasformazione espressa | Limite dell'attribuzione |
|---|---|---|
| [troubleshoot.p0, righe 7–12](../../kb/skills/problem_solving/troubleshoot.p0) e [encyclopedia.p0, riga 124](../../kb/facts/encyclopedia.p0) | La conoscenza nomina sia l'isolamento sia la bisezione. La voce sulla ricerca binaria descrive il dimezzamento | Il contenuto descrittivo, preso da solo, non determina il rango da usare nel caso corrente |
| [inquiry.p0, righe 44–55](../../kb/core/inquiry.p0) | `observation_splits` mette un'azione in rapporto con due mondi distinti per visibilità. `discriminating_action` conserva la candidata | Per il §II serve sapere se ogni ostacolo sia diviso. Può bastare una coppia solo quando quella è l'unica o le altre sono coperte da un'altra ragione |
| [isolation.p0, righe 66–89 e 258–275](../../kb/core/isolation.p0) | `effect_law` risale dall'effetto alla relazione nella prima premessa di una clausola. `isolation_opportunity` la collega a una possibile azione. Un altro ramo di `isolation_for_effect` esprime il bisogno di un'azione mancante | È già una risalita dall'effetto verso una proprietà dell'operazione cercata. La prima premessa di una via, da sola, non identifica tutte le condizioni o le cause dell'effetto |
| [isolation.p0, righe 349–391](../../kb/core/isolation.p0) | `remaining_member` separa i membri ancora da considerare. `isolation_next` distingue il superstite dal caso con più candidati e propone un seguito | La forma ricorda l'eliminazione individuale. Trasferire il teorema richiede una causa unica fra candidati esaustivi ed equivalenza fra gli esiti dell'intervento e quelli della lettura. Un'azione che modifica il mondo può violarla |
| [situation.p0, righe 190–231 e 301–331](../../kb/core/situation.p0) | `plan_state` e `plan_ok` interpretano ricorsivamente sequenze. `turn_enabled_step` e `turn_enabled_three` generano catene di due e tre passi. `plan_remember` conserva l'azione finale per proprietà | Controllare una sequenza, generare una catena e costruire un piano ramificato secondo esiti futuri sono tre capacità distinte |

La terza riga precisa il giudizio del capitolo 59. Esiste una via che
può produrre **una richiesta intermedia a partire dalla conoscenza di
un effetto** anche quando l'azione risolutiva manca. La relazione
ricercata è variabile. La forma della strategia di isolamento è già
presente nelle regole. Resta da accertare se il sistema sappia ricavare
la forma della strategia dalle condizioni dell'impegno e dalle risorse,
come nella discesa di questo capitolo.

Il §V dà una seconda lettura di queste regole.
In [procedures.p0, righe 1058–1064 e 1702–1703](../../kb/core/procedures.p0)
si trovano già conteggi di insiemi e la lunghezza ricorsiva di una lista.
In [isolation.p0, righe 349–379](../../kb/core/isolation.p0) si ritrova
una popolazione candidata al conteggio, i membri della situazione
ancora da esaminare. Per usarla come misura del lavoro residuo occorre
dimostrare la corrispondenza fra i membri della lista e le ipotesi
rimaste. Con più cause simultanee, per esempio, le ipotesi possono
essere combinazioni di membri. La lunghezza della lista avrebbe ancora
un valore esatto e misurerebbe la grandezza sbagliata.

## Il passaggio successivo nella teoria della formazione

Ora abbiamo due descrizioni della stessa grandezza, una ricavata dalle
possibilità di continuare e una dagli oggetti della situazione. Il
passaggio aperto è come il sistema possa **cercare una rappresentazione
più economica di una capacità che sa già esercitare**. Se per ogni
nuovo insieme deve prima costruire tutti i suoi seguiti, la classe
ricavata al §V può costare quanto il problema iniziale. Se scopre quale
insieme conta e perché il suo cambiamento riproduce quello delle classi,
può prevedere la difficoltà di un caso nuovo prima di risolverlo.
Qui l'apprendimento di un concetto avrebbe un effetto osservabile anche
a parità di risposte finali.

Il [capitolo 62](2026-12-13-scoprire-che-cosa-contare.md) riprende la
questione a partire dagli effetti delle operazioni e dalle differenze
fra le descrizioni delle alternative.
