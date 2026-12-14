# 75. Dove finisce il gruppo?

> **Come può una correzione diventare una mossa della ricerca? Come si
> scopre dove riusarla?**

Nella [frase sulla meridiana](../../tests/fixtures/prose/ladder/r150.txt)
il gruppo *a gnomon* finisce a 76. Il [calcolo del 74, §V](2026-12-14-quale-legame-verificare.md#v-si-può-generare-anche-un-gruppo-che-avevo-dato-per-pronto)
si ferma a 77. Provo a correggere il numero. Ora il gruppo è giusto
ma la stessa prova che l'aveva trovato fallisce. *Which* comincia a
78 e la regola chiede che cominci **un posto** dopo la fine.

Servono entrambi i numeri. Uno dice fin dove leggere il nome,
l'altro permette di ritrovare l'indizio successivo. Si può scoprire
che occorrono due posti anche senza sapere che cosa sia uno gnomone.
E si può sbagliare di nuovo, in modo meno visibile, conservando
tutte le parole della risposta.

> **Statuto.** Lettura statica a `2272f86e`, con il profilo completo
> [agi](../../kb/profiles/agi.p0) come riferimento. I conti riguardano
> i testi e le regole indicate. Non ho eseguito parrot0. Distinguo
> il resoconto di un turno passato, le previsioni sulle clausole e
> la ricerca che propongo. Le cinque frasi iniziali vengono dal
> [programma di lavoro](../../TODO_TEORY.md). Chi le ha scelte
> conosceva già i casi difficili.

## I. Quali differenze sono visibili prima di scegliere un nome?

Nel lettore di un testo con più frasi, se si entra nella
[pubblicazione di `last_text`](../../src/brain/99-registry.c#L7480),
si incontra due volte lo stesso ingresso. La prima volta una frase
alla volta, la seconda per intero. La [separazione della relativa](../../src/brain/99-registry.c#L7583)
viene dopo. Questo ordine conta. Nella principale riscritta si
potrebbe trovare un punto dove nel testo c'era una virgola.

| Che cosa è consultabile | Dove si forma | Che cosa si vede sulla meridiana |
|---|---|---|
| Frase e sua superficie | [Nodo di clausola](../../src/code.c#L65) e [lettura del testo](../../kb/core/text-structure.p0#L101) | Si può ancora leggere *gnomon, which* |
| Parola separata da spazi, livello `word` | [Separatore](../../kb/core/grammar.p0#L1387) e [pubblicazione](../../src/brain/99-registry.c#L4467) | `[70,77)` contiene *gnomon,* |
| Token, livello `token` | [Scansione](../../src/code.c#L93) e [pubblicazione](../../src/code.c#L220) | `[70,76)` contiene *gnomon* |
| Coppia di token successivi | [Adiacenza](../../src/code.c#L283) | A *gnomon* segue *which* a 78 |

Scrivo intervalli in byte, a partire da zero nella frase, fine
esclusa. Nei fatti si trovano **inizio e lunghezza** nel testo
ricevuto. Si sottrae l'inizio della clausola a entrambi gli estremi.
Un nodo `word` ha padre `root`, un token ha per padre la clausola.
Li confronto per contenimento nello stesso testo e nella stessa
pubblicazione. Unire per padre uguale perderebbe il confronto.
L'[intervallo rivisto](../../kb/core/input-structure.p0#L78) rimane
distinto da quello pubblicato che uso qui.

L'adiacenza lascia aperto che cosa ci sia fra i due token.
[`tokens_contiguous`](../../kb/core/input-structure.p0#L202) controlla
una distanza di un byte. Fallisce fra *gnomon* e *which*. Due spazi
darebbero lo stesso fallimento. Per conoscere il segno si torna alla
superficie. Un solo byte fra i token, a sua volta, potrebbe essere
un apostrofo. Nella frase sui satelliti *Earth's* dà due token
entro la stessa parola.

### Il conto senza gli indizi del 74

Per ogni parola prendo il suo estremo destro `b` e la fine `t`
dell'ultimo token che contiene. Registro il disaccordo se `t < b`.
Per ogni fine provo come inizio quello di **ogni** parola fino a
quella inclusa, nella stessa frase. Così si generano anche gruppi
di più parole. Per ora chiedo soltanto dove esistano due estremi
diversi. La scelta dei due livelli e del verso è mia.

| Frase, indicata dall'inizio | Parole | Token | Fini discordi `t → b` | Intervalli generati | Con due fini |
|---|---:|---:|---|---:|---:|
| [Off-site effects](../../tests/fixtures/prose/ladder/r420.txt) | 20 | 20 | 86→87, 142→143 | 210 | 31 |
| [In the narrowest](../../tests/fixtures/prose/ladder/r150.txt) | 23 | 23 | 34→35, 76→77, 112→113 | 276 | 46 |
| [Water clocks](../../tests/fixtures/prose/ladder/r464.txt) | 11 | 11 | 12→13, 33→34, 85→86 | 66 | 18 |
| [Most reefs](../../tests/fixtures/prose/ladder/r300.txt) | 12 | 12 | 28→29, 37→38, 44→45, 51→52, 71→72 | 78 | 42 |
| [As of June](../../tests/fixtures/prose/ladder/r508.txt) | 28 | 29 | 13→14, 19→20, 69→70, 113→114, 130→131, 148→149 | 406 | 95 |
| **Totale** | **94** | **95** | **19** | **1.036** | **232** |

La parola in posizione `j`, contando da uno, dà `j` inizi. Con
`n` parole sono `n(n+1)/2` intervalli. Per l'ultima colonna si
sommano solo le posizioni discordi. Nella meridiana sono 7, 16 e
23. Se basta sapere dove tornare, si possono conservare 19 coppie
con la regola sugli inizi. Le 16 proposte che terminano alla
seconda virgola della meridiana condividono **una sola osservazione**.

Ritrovo così `[74,86)` *water bodies*, `[68,76)` *a gnomon* e
`[25,33)` *sundials*. Ritrovo anche *bodies* da solo e l'intero
inizio della frase fino a *bodies*. Il conto ha individuato i tre
punti senza ricevere la divisione in gruppi. Per scegliere gli
inizi nel 74 erano stati dati *of*, *and* e *along with*.
La [lettura di espressioni](../../kb/core/english-grammar/reading.p0#L181)
può offrire più indizi sullo stesso tratto.

**Condizioni del conto.** Le cinque frasi arrivano intere, con le
superfici citate, le [giunzioni fra lettere](../../kb/core/input.p0#L481)
e il separatore indicato, senza perdita di nodi. Tutte sono sotto
il [limite di 64 token per chiamata](../../src/code.c#L75).
La superficie ha un [limite proprio](../../src/code.c#L26) e le
virgolette doppie vengono convertite. Un testo troncato, un altro
scope o una fonte già riscritta richiedono di controllare di nuovo
la corrispondenza. Il conto è riproducibile dalle cinque frasi
isolate. La presenza dei nodi nel turno vivo resta condizionale.

## II. Come si forma una mossa da una correzione

Sulla meridiana c'è un terzo produttore. L'[articolo](../../kb/core/grammar.p0#L1087)
può aprire il sintagma a 68. Se *gnomon* non lo interrompe e
[*which*](../../kb/core/grammar.p0#L1436) lo chiude, il
[produttore](../../src/code.c#L161) calcola la fine dall'ultimo
token incluso. La [ricevuta](../../src/code.c#L259) ha
`range(68,8)`. Il frammento che ci interessa è già nel progetto
anche nella [proposta di chiusura](../../kb/core/reading-choices.p0#L95).
Da un token si risale al precedente e se ne sommano inizio e lunghezza.
La proposta intera esige un bersaglio interno a un sintagma. Qui
*which* potrebbe esserne già fuori.

La ricevuta permette di giudicare una pretesa circoscritta,
«riproduci il tratto del candidato nominale di questa lettura».
Può essere ottenuta senza il calcolo fra indizi del 74. Condivide
però con il nostro conto la tokenizzazione. In caso di errore di
quella tokenizzazione le due vie potrebbero sbagliare insieme.
E la ricevuta tace sull'appartenenza dello gnomone alla meridiana.

### Dal dissenso alle alternative

Nella costruzione del 74 lo stesso estremo `e` compare in due posti.
Uno restituisce il tratto `[a,e)`, l'altro controlla `e + 1 = r`,
dove `r` è l'inizio dell'indizio destro. Registro i valori che
ciascuna richiesta accetta tenendo ferme le altre premesse.

| Richiesta sulla stessa occorrenza | Estremi accettati fra 76 e 77 |
|---|---|
| Riprodurre la ricevuta che comincia a 68 | 76 |
| Ritrovare *which* a 78 con la distanza del 74 | 77 |
| Ottenere gli stessi token tramite [`token_in_span`](../../kb/core/input-structure.p0#L226) | 76 e 77 |

**Il dissenso decisivo è fra le prime due righe.** Se il solo
destinatario fosse la terza, cambiare l'estremo sarebbe superfluo.
Persino una risposta con il nome giusto può lasciarci all'oscuro
di quale intervallo sia stato usato.

Applico l'[apertura di un uso](2026-12-14-il-generatore-delle-mosse.md#ii-come-si-forma-una-lista-senza-conoscere-la-mossa-risolutiva)
alle prime due righe. Faccio variare i due posti separatamente.
Chiamo `B` la fine larga e `T` la fine del token. Le lettere nella
prima colonna indicano, in ordine, chi fornisce il risultato e chi
fornisce il punto da cui ripartire.

| Disposizione | Tratto restituito | Inizio previsto per *which* | Richieste soddisfatte fra le prime due |
|---|---|---:|---:|
| BB | `[68,77)` | 78 | 1 |
| TT | `[68,76)` | 77 | 1 |
| BT | `[68,77)` | 77 | 0 |
| TB | `[68,76)` | 78 | 2 |

La quarta riga è l'unica che conserva entrambe le prove. Se tolgo
la richiesta di riprodurre la ricevuta, BB e TB tornano a pari
titolo per la seconda e la terza riga della tabella precedente.
Se al posto della distanza uso solo `input_node_next`, il confronto
numerico perde la sua ragione. Posso seguire *which* direttamente
dal nodo di *gnomon*. Anche l'unicità della soluzione è rivedibile.

### Che cosa rientra nel generatore

Raccolgo il frammento che ha prodotto il secondo estremo. In
notazione matematica, con `S` identità della fonte e della lettura,
`W` ultima parola e `J` primo token dell'indizio successivo,

```text
fine(S,W,J,b,t)  ⇔  esiste un token I di quella clausola tale che
                    W termina a b e contiene I
                    I precede immediatamente J nella sequenza dei token
                    I comincia a x, ha lunghezza l e t = x + l
                    t < b < inizio(J)
```

Il frammento è positivo. L'adiacenza pubblicata fornisce il vicino
senza dover provare l'assenza di altri token. Le cinque coordinate
sono i posti usati dal seguito per ritrovare la fonte, la parola,
l'indizio e i due estremi. Il nodo `I` resta nella prova e va
esposto se un seguito lo interroga. La fine della frase senza `J`
richiede un'altra via, per esempio il confronto col termine della
clausola. **Delle 19 differenze, questa forma ne incontra 14.**
Gli altri cinque punti restano nel conto del §I.

La mossa generata propone di separare i due usi e di offrire
`fine` per fornirli. In un altro ramo si può provare una relazione
diversa che fornisca gli stessi posti. Nel [meccanismo di revisione](../../kb/core/reading-choices.p0#L132)
si scrive un intervallo per un nodo. Cambiare lì il numero per
tutti i lettori perderebbe la distinzione appena ottenuta.
Nelle vie esaminate manca già il passo che confronta le richieste
sullo stesso estremo e forma da quel conflitto una variante locale.

## III. Quali obiezioni può trovare la ricerca?

La correzione ha lasciato una differenza di superficie, la virgola,
una differenza di posizione, la fine di un token, e l'indirizzo di
un caso. Provo a conservare, una alla volta, queste condizioni.
Per il confronto fisso l'inizio e chiedo **il tratto più corto
che conservi interi tutti i token della finestra**. Questo è il
criterio di una proiezione sui token. L'ho scelto io. Estenderlo
a ogni lettura della frase sarebbe già un errore.

| Regola per l'estremo restituito | Da dove viene |
|---|---|
| I | Ripeti la correzione solo all'indirizzo della meridiana |
| P | Cerca nella finestra il primo segno uguale a quello rimasto fuori e fermati prima |
| E | Togli quel segno se è l'ultimo byte della finestra |
| T | Termina alla fine dell'ultimo token incluso |

Se la condizione manca si tiene la fine iniziale. Per T considero
finestre non vuote di parole con token interi, ordinate come nel §I.
Tutte e quattro recuperano *a gnomon*. Per trovare un dissenso
libero l'indirizzo, poi la posizione del segno, poi il segno stesso.
Confronto le previsioni **anche sulle finestre in cui i due livelli
concordano**. Se mi limitassi alle 19 differenze non incontrerei mai
il caso di un segno interno a un numero di una sola parola.

| Finestra | I | P | E | T |
|---|---:|---:|---:|---:|
| *a gnomon,* `[68,77)` | 76 | 76 | 76 | 76 |
| *water bodies,* `[74,87)` | 87 | 86 | 86 | 86 |
| *sundials,* `[25,34)` | 34 | 33 | 33 | 33 |
| *warm, shallow,* `[24,38)` | 38 | 28 | 37 | 37 |
| *12,952* `[31,37)` | 37 | 33 | 37 | 37 |
| *houses.* `[136,143)` | 143 | 143 | 143 | 142 |

Il disaccordo su *warm, shallow,* separa già I, P e la coppia E,T.
Quello su *houses.* separa l'ultima coppia. Per riconoscere una
delle quattro funzioni da risposte esatte su queste righe bastano
due consultazioni nel caso peggiore e una sola non basta. Nessuna
riga ha quattro risultati distinti. Se si sa già quale criterio
applicare, si può fare meglio di una serie di consultazioni.

**Garanzia locale.** Sia `t` la fine dell'ultimo token. Una fine
minore perde almeno un byte di quel token. La fine `t` li conserva
tutti perché gli intervalli sono ordinati e disgiunti. Ogni fine
maggiore è più lunga. Dunque T è l'unica soluzione minima per
qualunque finestra del campo. Se basta conservare i token, ogni
fine fra `t` e `b` va bene. Il criterio di minimo ha fatto lavoro.
E una regola che ricorda tutte le risposte di questa tabella può
ancora sbagliare domani.

### Due modi di mentire sul taglio

**Perdere parte di un token lasciandone il nome.** Nel
[testo sui satelliti](../../tests/fixtures/prose/ladder/r508.txt)
le virgole a 33, 81 e 116 stanno fra due cifre in *12,952*,
*8,530* e *1,559*. La [scansione dei token](../../src/code.c#L137)
le tiene dentro. Per esempio il token che inizia a 31 finisce
a 37. In `[31,33)` il suo **inizio** è ancora incluso.
[`token_in_span`](../../kb/core/input-structure.p0#L226) controlla
proprio l'inizio. Se la parola è disponibile, può restituirla
intera anche per quel tratto mutilato. La prova contraria è
`31 + 6 > 33`. Non occorre sapere se il numero sia corretto nel
mondo, né come convertirlo. Le [due domande](../../tests/fixtures/prose/ladder/r508.q)
del brano non chiedono il numero.

**Conservare ogni token isolatamente e perdere la relazione.**
Nel [brano sui coralli](../../tests/fixtures/prose/ladder/r300.txt)
la frase è questa.

> Most reefs grow best in warm, shallow, clear, sunny, and agitated water.

Fra *in* e *and* il 74 proporrebbe `[24,52)`. T porta a 51 e
conserva quattro aggettivi. **Mancano ancora *agitated* e *water*.**
La finestra fino alla fine della frase dà invece `[24,71)`.
Dentro questa seconda finestra le quattro virgole restano tutte,
compresa quella a 51 che il primo calcolo aveva lasciato fuori.
È lo stesso segno nello stesso testo. Solo il secondo estremo della
richiesta è cambiato.

La [domanda 52](../../tests/fixtures/prose/ladder/r300.q#L52)
chiede in che acqua crescano meglio le barriere. Per riferire la
descrizione intera occorre legare alla stessa acqua *warm*, *shallow*,
*clear*, *sunny* e *agitated*, mantenendo [*most* e *best*](../../kb/core/grammar.p0#L1140).
Si possono anche conservare cinque legami con una testa comune.
La richiesta di completezza è la mia lettura del compito. Il
[controllo del banco](../../scripts/prose-probe.sh#L258) accetta
anche una sola delle cinque parole.

Un [referto di settembre](../labs/apprendimento-assistito/2026-09-13-direzione-della-domanda/bench-49-cancello.txt#L50)
riporta «Warm.» per *where do most reefs grow best?*, la
[domanda 20](../../tests/fixtures/prose/ladder/r300.q#L20).
In [un altro reperto](../labs/apprendimento-assistito/2026-09-13-e1-domande-dal-testo/r300-head.json#L275)
si trovano insieme il fatto `growed_in(reefs, warm)` e una fonte
riscritta con l'intera lista. Questi dati non identificano la causa
della risposta alla 20 né l'esito attuale della 52.

Una difficoltà verificabile nelle clausole di oggi è che
[`bare_run`](../../kb/core/input-structure.p0#L191) richiede la
distanza di un byte a ogni passo. Da 28 a 30 ce ne sono due.
Anche superando la [lettura verbale di *warm*](../../kb/core/english-grammar/verbs.p0#L1444),
questa via non prosegue fino a *shallow*. La [guardia per gli
elenchi](../../kb/core/grammar.p0#L1393) può impedire di staccare
un inciso. Non attribuisce i cinque modificatori a una testa.
Chi scegliesse `[24,71)` solo perché contiene la risposta avrebbe
risolto a mano proprio la questione della portata.

## IV. Come cercare un uso in cui la correzione fa danno

Per trovare una controprova posso partire da chi **legge la fine**.
Nella [regola del complemento](../../kb/core/input-structure.p0#L1241)
la posizione della preposizione è l'inizio dell'oggetto più la sua
lunghezza più uno. Apro la premessa che dà l'oggetto e tengo le due
successive, la somma e la ricerca del token. Per ogni coppia del
§I chiedo se il token che si trova a `b + 1` e si perderebbe a
`t + 1` abbia una [lettura preposizionale](../../kb/core/grammar.p0#L204).

Fra le 14 coppie seguite da un token, incontro *clocks, along* e
*orbit, of*. [*Along*](../../kb/core/english-grammar/function-words.p0#L913)
comincia a 14 e *of* a 71. Da 12 e 69, aggiungendo uno, si cade
sullo spazio. Il prossimo lettore potrebbe chiedere proprio quel
calcolo. **Ho trovato un cambiamento di esito di due premesse.**
Per concluderne che è andato perso un complemento servirebbero anche
l'oggetto, l'altra entità e il superamento dei controlli intermedi.
In *of which* c'è perfino la possibilità di una relativa.
In *along with* restano [due letture della stessa espressione](2026-12-14-quale-legame-verificare.md#v-si-può-generare-anche-un-gruppo-che-avevo-dato-per-pronto).

C'è un modo di cercare una perdita dimostrabile anche senza
giudicare quegli attacchi. Fisso la preposizione *of* appena
incontrata. Nel brano sui coralli, già scelto per l'elenco, cerco
**tutte** le parole con un resto esterno al token cui segua *of*
a distanza uno dalla fine della parola. Conservo l'occorrenza,
anche se il token ha già una lettura. Il risultato si può controllare
cercando gli *of* nel [testo](../../tests/fixtures/prose/ladder/r300.txt).

| Tratto | Token | Parola | Inizio di *of* |
|---|---|---|---:|
| *They occupy less than 0.1% of …* | `[22,25)` | `[22,26)` | 27 |
| *Yet, they provide a home for at least 25% of …* | `[38,40)` | `[38,41)` | 42 |

*50% since* resta fuori per la preposizione. La scelta di tornare
ai coralli e di tenere *of* è mia. Le due superfici percentuali
escono dalla richiesta senza averle cercate per simbolo.

Provo ora il resto trovato come valore di una relazione che lo
conosce. [`notation_of`](../../kb/core/literals.p0#L38) restituisce
`percent` per `"%"`. [`notation_for`](../../kb/core/literals.p0#L63)
porta allo stesso segno. Fra i suoi usi c'è
[`percent_parts`](../../kb/core/literals.p0#L235). Sul testo
quotato *25%* questa regola separa la lista dei caratteri in un
prefisso di cifre e nel suffisso riconosciuto. Si può quindi
chiedere alla clausola, indipendentemente da T, quali superfici
ammetta per quella lettura.

| Fine provata a partire da 38 | Tutto il tratto è una sequenza di cifre? | È una percentuale per quella regola? | Fine più uno |
|---|---|---|---:|
| 40 | sì | no | 41 |
| 41 | no | sì, con valore 25 | 42 |

Se si chiede la sequenza di cifre, tagliare è indispensabile.
Se si chiede di giustificare la percentuale, lo stesso taglio
distrugge l'unica prova di questa clausola con le notazioni date.
Il [controllo della domanda 56](../../tests/fixtures/prose/ladder/r300.q#L56)
accetterebbe il solo 25. La frase dice anche *at least*, una
[condizione sul valore](../../kb/core/grammar.p0#L4789) che nessuna
delle due superfici porta da sola.

**Il primo caso della tabella si comporta diversamente.**
[`digits`](../../kb/core/literals.p0#L79) non accetta il punto.
La clausola per la percentuale fallisce anche sulla parola intera
*0.1%*. Invece [`numeral`](../../kb/core/literals.p0#L85) ammette
`0.1`. Aprendo la premessa sul prefisso, come nel 72, si può
proporre di provare `numeral` nello stesso posto di `digits`.
La nuova ipotesi accetta anche forme con segno. È più larga di
quanto esiga questo esempio. La [domanda 27](../../tests/fixtures/prose/ladder/r300.q#L27)
richiede inoltre di conservare *less than* per riportare il limite.

Il [lettore dei letterali isolati](../../src/brain/99-registry.c#L142)
prova una superficie di turno breve, con un controllo sulla sua
origine. Sono io a interrogare sulla carta quelle relazioni anche
su una parola del brano. Non ho trovato in quella chiamata la
ricerca delle due finestre. Un'altra via potrebbe già interpretare
la percentuale decimale.

## V. Che cosa si impara per la prossima occasione?

Il §III giustifica una regola generale per una richiesta che ho
dato io. Provo ora a ricavare una condizione di riuso dalle
**premesse del seguito**, prima di decidere quale lettura vinca.

Per ogni uso di un estremo enumero i valori che gli altri passi
della sua prova accettano. Due usi possono continuare a condividere
il posto se hanno un valore in comune. Se gli insiemi sono non
vuoti e disgiunti, ogni soluzione che soddisfi entrambi deve
separarli. Se uno è vuoto, la sola separazione non basta.
Lo si vede su *0.1%*. Prima di cambiare il controllo sulle cifre
nessuna delle due fini soddisfa la richiesta di percentuale.

**Condizione per fare questo conto.** Occorre fissare le altre
variabili comuni oppure portarle insieme all'estremo nel confronto.
Se la prima prova richiede una lingua e la seconda un'altra,
la coincidenza dei numeri da sola non le rende compatibili nello
stesso ramo. Per più usi occorre l'intersezione di tutti gli insiemi.
E un insieme è vuoto soltanto dopo aver coperto le alternative
ammesse. La [distinzione fra sostegno ed esclusione](2026-12-13-quando-basta-una-parte.md#iii-il-circuito-che-sostiene-e-quello-che-esclude)
si applica anche alla ricerca di una mossa.

Con due estremi e due usi indipendenti una volta fissato il contesto,
il conto dà anche una potatura esatta. Se il primo uso accetta
`m` valori e il secondo `n`, sopravvivono `m × n` disposizioni
fra le quattro. Per mantenere un solo posto ne sopravvivono tante
quanti sono i valori comuni. Sulla meridiana, fra riproduzione
della ricevuta e ripartenza, i due numeri sono **uno e zero**.
Fra elenco dei token e ripartenza sono **due e uno**.
Una prova che leggesse la coppia insieme potrebbe restringere
ancora il prodotto.

### Una lista prima e dopo

La potatura ha già richiesto di trovare e giudicare le premesse.
Che cosa si può anticipare **prima** di pagare tutte le verifiche?
Propongo questa politica per le quattro mosse di pari costo del §II.

1. Conservo l'indirizzo di ogni episodio in cui due usi erano
   necessari insieme e una sola disposizione li soddisfaceva.
   Registro quale uso restituiva una parte e quale usava il tratto
   esterno. Posso ricavare il primo dal risultato richiesto e il
   secondo dalla premessa che collega la fine al seguito.
2. Generalizzo prima l'indirizzo della frase, poi la superficie e
   infine le relazioni che fornivano le due fini. A ogni apertura
   rimane una proposta più larga. Nell'ultima restano un prefisso
   proprio, la sua estensione e i due usi ordinati. Se manca la
   corrispondenza fra gli usi, provo anche la permutazione.
3. A pari costo anticipo la disposizione con più episodi pertinenti
   distinti a favore. Sciolgo le parità nell'ordine della tabella
   del §II. Un episodio privo della verifica decisiva non vota.
   Due derivazioni della stessa correzione valgono una volta.

Per controllare la politica immagino di incontrare per prima la
meridiana. La ricevuta del §II c'è. La seconda occasione è
*along with sundials, are*. Tengo fermo il primo indizio e il
[secondo](../../kb/core/grammar.p0#L4315). Le due fini sono 33 e
34. Il punto di ripartenza richiesto è 35.

| Stato del confronto | Lista da esaminare sulla seconda occasione |
|---|---|
| Senza episodi, o ricordando soltanto l'indirizzo della meridiana | BB, TT, BT, TB |
| Dopo la meridiana, conservando la corrispondenza dei due usi | TB, BB, TT, BT |
| Verificata soltanto la distanza da *are* | TB, BB |
| Si richiede anche il tratto minimo dei token | TB |
| Si ritira solo il minimo e resta la distanza | TB, BB |
| Si ritira anche l'unico episodio che dava la precedenza | BB, TB |

Le ultime quattro righe mantengono i controlli indicati fino al
loro ritiro. Congelo la memoria durante questo confronto. Con
l'impegno di trovare una disposizione valida per entrambe le
richieste e provando una riga intera alla volta, si passa da quattro
visite a una. Se si controlla prima la distanza per interi gruppi
di righe, la scelta finale è fra due. Se si chiede solo la distanza,
BB andava già bene alla prima visita. Per dimostrare l'unicità
occorre comunque escludere tutte le rivali.

Il risparmio è condizionale al compito e al modo di contare le
visite. La politica, la corrispondenza fra usi e il costo unitario
sono miei. I dati determinano quale disposizione avanza e quali
possono essere escluse. Una scorciatoia «prima TB» perde già
su *25%* se il primo uso richiede la percentuale intera e il
secondo la ripartenza da *of*. In quel caso vince BB. Un simile
episodio renderebbe inaffidabile una preferenza che confonde i
due compiti. Nessun ordine risolve la portata di *possibly*.

## VI. Una prova senza punteggiatura

> the notation of percent is perc
>
> 50perc
>
> 7perc

È una [lezione del banco](../../tests/p0t/knowledge/literal_forms.p0t#L118).
La [forma dell'insegnamento](../../kb/core/grammar.p0#L3273)
era disponibile prima di questo studio. Il banco richiede di
riconoscere anche il secondo valore e di continuare a riconoscere
*50%*. Qui interessa una differenza fra due modi di aver imparato
dalla meridiana.

- Chi ha conservato il confronto fra parola e token su *50perc*
  trova due fini uguali a 6. Non genera nessuna correzione.
- Chi ha conservato il conflitto fra due usi può incontrarlo anche
  qui. La [resa](../../src/brain/99-registry.c#L166) richiede sia la
  superficie sia il valore da mostrare. Il [template](../../kb/core/literals.p0#L241)
  usa entrambi. Se si consegna la stessa stringa ai due posti,
  *50perc* non è la sequenza di cifre e *50* non è la superficie.

Da dove esce il nuovo estremo se i token tacciono? Riprendo la
prova del valore. La [scomposizione](../../kb/core/literals.p0#L235)
usa [`append_list`](../../kb/core/procedures.p0#L199) per legare
un prefisso e il suffisso fornito dalla lezione. Rendo accessibile
il prefisso della prova prima di convertirlo in valore. La sua
lunghezza dà il posto cercato. Qui ogni carattere occupa un byte.
Chiamo ora `T` la fine breve prodotta da questa prova, `B` la
fine dell'intera espressione.

| Ingresso | Fine del token | Fine del prefisso di cifre | Fine richiesta per citare la superficie |
|---|---:|---:|---:|
| *50%* | 2 | 2 | 3 |
| *50perc* | 6 | 2 | 6 |
| *7perc* | 5 | 1 | 5 |

Per i posti «cifre, superficie» vince TB in tutte e tre le righe.
Invertire i posti dà BT. Memorizzare il numero 2 fallisce sulla
terza. Vincolare la fine breve al token fallisce sulle ultime
due. Chi conservasse soltanto l'uscita *50* potrebbe aver perso
gli zeri iniziali di un'altra grafia. Per giustificare una citazione
serve la prova sul testo.

**Che cosa si è trasferito?** La ricerca può riusare la separazione
e la disposizione degli estremi. Deve cambiare chi fornisce il
prefisso e come si riconosce il secondo uso. Nella meridiana si
prosegue dopo il tratto, qui lo si cita. La generalizzazione che
esige ancora una ricerca del token successivo perde questo caso.
La KB possiede già la scomposizione specifica e il registro porta
già due valori alla risposta. Ho scelto io il banco per distinguere
le ipotesi. La riuscita del letterale da solo non proverebbe che
parrot0 abbia trasferito qualcosa dalla lettura di un nome.

### Che cosa si ritira insieme e che cosa resta

| Variazione sulla carta | Che cosa si riapre | Che cosa conserva un'altra prova |
|---|---|---|
| Ritiro l'unica lezione che associa *perc* alla percentuale | La prova di `percent_parts` per *50perc* e *7perc*. Una divisione dopo le cifre da sola non dà più l'unità | La superficie, i token, la [notazione di base](../../kb/core/literals.p0#L41) e la lettura di *50%* |
| Ritiro la ricevuta della meridiana come giudizio sull'esempio | Il credito a TB derivato da quella coppia di richieste | Le posizioni pubblicate e il minimo geometrico, se richiesto. Anche la prova di *7perc* se la lezione è ancora attiva |
| Ritiro la prova che *it* designi la meridiana | L'attribuzione delle parti a quell'oggetto per questa via | La posizione di *a gnomon* e la frase successiva sullo gnomone che proietta un'ombra |

Per rifare il conto servono fonte e versione, intervalli originali,
posti che li usavano, prove dei valori ammessi, limiti delle
esclusioni e origini del credito. Se un'altra lezione giustifica
ancora *perc*, il primo ritiro non basta. Se il solo cambiamento
è l'ordine di visita, una ricerca completa ritrova le stesse
soluzioni. A bilancio ridotto può non ritrovarle in tempo.

## VII. Che cosa controllare su un turno

Torno alla [domanda sull'acqua](../../tests/fixtures/prose/ladder/r300.q#L52).
Fra i 78 intervalli del §I, quanti possono offrire **la stessa
parola *water*** come testa finale? Nella frase c'è un'unica
occorrenza, l'ultima. Restano dodici inizi. Se chiedo anche che
il gruppo cominci subito dopo un *in* della frase, resta quello
a 24. Con il minimo dei token la fine è 71. Questi due vincoli
sono ipotesi suggerite dalle parole della domanda. La finestra
più breve che termina a *sunny* fallisce già il primo controllo.

Ora tolgo *sunny* dalla descrizione conservando *water* e gli altri
quattro aggettivi. Le due condizioni sugli estremi possono ancora
riuscire. Anche il banco può continuare a dare il punto. Se invece
chiedo **quali delle condizioni nominate riguardino la luce**, la
parola tolta diventa decisiva nella mia lettura. La richiesta è
una variante mia. Per risponderle servono il legame di *sunny*
con *water* e quello con la luce.

Sul turno originale si possono quindi controllare tre perdite
distinte. È disponibile la finestra intera? La lettura associa
ciascuna proprietà alla stessa acqua? Se sì, la risposta le
conserva insieme alla portata di *most* e *best*? Il solo testo
«Warm.» non separa nessuna delle tre cause.

**Prossima domanda.** In *Most reefs grow best in warm, shallow,
clear, sunny, and agitated water*, come si può risalire dalla
domanda alla testa comune senza fornire la lista degli aggettivi?
Nello stesso testo *fish, mollusks, worms, …* dà un elenco di
animali. Che cosa impedisce di leggere *fish* come una proprietà
di *mollusks* o di fare di *warm* un secondo ambiente distinto
dall'acqua? La [via che si interrompe a 28](../../kb/core/input-structure.p0#L191)
e il turno documentato permettono di controllare la differenza.
