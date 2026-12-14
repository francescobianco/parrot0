# 78. Quando la ricerca impara a cercare

> **Come possono uscire dalla stessa ricerca comprensione, ragionamento,
> iniziativa, trasferimento e capacità di cambiare il modo di imparare?**

Supponiamo che io abbia imparato a scegliere una prova sulla quale
le mie spiegazioni danno esiti diversi. La eseguo, ottengo un esito
e scopro che due spiegazioni ancora in piedi mi obbligano a dare
risposte diverse. **Ho imparato qualcosa e ho scelto male la prova.**
Se avevo una sola occasione, l'ho persa.

Posso trattare anche questa sconfitta come un caso da capire. Quali
erano le due spiegazioni? Che cosa avrei visto seguendo ciascuna?
Che cosa avrei dovuto fare dopo? Su un altro caso, prima di spendere
l'occasione, posso provare a ricostruire quella sconfitta.

**L'ipotesi è che la ricerca possa riaprire un legame anche nella
prova con cui ha scelto una mossa.** La nuova relazione che ne esce
può servire a leggere una fonte, a produrre una conclusione o a
generare le esperienze da cui imparare. A decidere quale delle tre
cose accade è il punto in cui rientra il risultato. La posta resta
ciò che bisogna saper fare, con le risorse che ci saranno allora.

Una previsione precisa. Su tre spiegazioni ancora possibili, due
prove ne isolano una ciascuna. Una sola delle prove garantisce la
risposta. Nel [§IV](#iv-la-prima-mossa-cambia-davvero) due metodi
che concordavano su tutti i casi passati scelgono prove diverse.
Il [§VIII](#viii-una-previsione-che-si-può-perdere) dice come
distinguerli anche quando arrivano alla stessa risposta.

> **Statuto.** Riparto dal [monito di F.](../../TODO_TEORY.md#monito-14-dicembre-2026-sera)
> e dalla scelta di studiare insieme le cinque abilità. Modello
> proposto, deduzioni finite e lettura statica a `56848290` sul
> profilo completo [agi](../../kb/profiles/agi.p0). Ho rifatto i
> [conti sui testi e sugli alberi](2026-12-14-conti-del-78.md).
> Nessun turno eseguito. Le posizioni ipotetiche sono mie. I numeri
> misurano il modello. Resta da dimostrare che parrot0 sappia
> costruire da sé una sola delle relazioni che qui si ricavano.

## I. Una partita che può durare più di un turno

Un esempio di posta è «quando me lo chiederai, dovrò saperti dire
che cosa la fonte autorizzava a concludere, anche se nel frattempo
avrai corretto una premessa». Se oggi posso consultare la fonte e
domani no, la domanda di oggi può nascere da una difficoltà di
domani. Se invece mi basta dare adesso un esempio già giustificato,
può convenire fermarmi subito. **Una teoria che obbligasse a
imparare a ogni turno avrebbe già sbagliato la prima mossa.**

Una posizione nella [IR borderless](2026-12-14-il-confine-mobile.md)
deve permettere di ritrovare cinque cose.

1. **L'impegno** e chi lo ha posto. Quali risposte o azioni sono
   ammesse, quali giustificazioni sono dovute, quali richieste,
   correzioni e ritiri successivi si sono promessi. Due letture
   della domanda possono comportare due impegni ancora in gara.
2. **Ciò che si è incontrato.** Occorrenze, fonti, contesti, versioni
   e prove, compresi i posti a cui si può ancora tornare. La memoria
   di un indirizzo serve solo finché la fonte è recuperabile.
3. **Ciò che si sta costruendo.** Legami provvisori fra usi dei dati,
   premesse aperte, alternative, condizioni che hanno fermato un ramo.
   Anche un tentativo fallito ha indirizzi. Anche la regola che lo ha
   prodotto può averne.
4. **Che cosa può replicare l'ignoto.** Una situazione compatibile
   che smentisca una conclusione, un esito possibile di una verifica,
   un seguito ammesso che renda decisiva una distinzione perduta.
   Occorre conservare le ragioni per cui si ritengono coperti i casi
   e i limiti di quella copertura.
5. **Che cosa si può ancora fare.** Operazioni e fonti accessibili,
   permessi, scadenze, costo di cercare, costo di eseguire il piano
   e di mantenere quanto si è formato.

**Una sola lista di mosse a ogni posizione.** Per ciascuna occorrenza
esposta si può lasciare il legame, aprirne un uso, collegarlo con
un'applicazione di una relazione disponibile, richiudere sui valori
esposti. Si può raccogliere un frammento in una relazione i cui
argomenti sono i posti che il seguito usa ancora. È il
[generatore del 72](2026-12-14-il-generatore-delle-mosse.md).
Fra i seguiti ci sono anche consultare una fonte e impegnarsi su un
risultato. Si possono costruire gli argomenti della consultazione
prima di sapere che cosa risponderà la fonte.

La lista attraversa i punti della IR. Una mossa che rilegge una
parola può competere con una che riapre una clausola. Comincio
dai passi meno costosi, a parità da quelli che hanno evitato più
lavoro in problemi con lo stesso impegno, poi dall'ordine delle
occorrenze. È una preferenza proposta qui, rivedibile. Approfondisco
per costi crescenti, lasciando cedere il passo alle verifiche sospese.
**La scelta è l'uscita della ricerca.** Posso esplorare per primo
un passo che finirò per scartare.

### Che cosa significa vincere

Chiamo `H` l'insieme non vuoto delle situazioni in gara. Per ciascuna
`h`, `A(h)` contiene gli esiti finali ammessi dall'impegno in quella
situazione. Un piano deve dare la stessa prossima mossa a storie
che fino a quel momento gli appaiono uguali. Per finire ora deve
poter sostenere un esito comune a tutti gli `A(h)`. Per continuare
deve poter finire dopo **ogni** replica ammessa. Ogni replica deve
rispettare anche quelle precedenti. Nell'esecuzione risponde la fonte.
L'esito peggiore che ho immaginato rimane un'ipotesi.

Per una garanzia di costo, nel gioco finito della
[ricerca profonda](2026-12-14-ricerca-profonda.md) si risale così.

    V(posizione chiusa) = 0
    V(posizione aperta) = minimo sulle mosse m ammesse di
                          [costo(m) + massimo sulle repliche o di V(seguito(m,o))]

Le risorse residue e le condizioni d'accesso fanno parte del seguito.
Un passo interno determinato ha un solo esito. Le premesse di una
prova vanno soddisfatte insieme, con gli stessi legami, pagando il
lavoro necessario. Il massimo sugli esiti di una consultazione
non calcola il costo di provare due premesse. Si distinguono
l'impossibilità dimostrata, il conflitto che svuota `H`, l'assenza
di una fonte e la ricerca interrotta. Nel caso aperto la risposta
può comprendere proprio ciò che resta [doppio](2026-12-14-lo-stato-fermo.md),
se l'impegno lo permette.

Il generatore può proporre una lettura diversa dell'impegno. Per
adottarla serve un sostegno che non dipenda dal vantaggio di rendere
più facile la partita. Lo stesso vale per cancellare una situazione,
un costo o un divieto. Altrimenti la prima regola che conviene
imparare è quella che si dà ragione da sola.

## II. Quando una mossa deve cambiare il circuito

Scrivo `x(h)` per ciò che arriva a un punto di una prova. Un circuito
che decide lì con il solo `x` può cambiare quanto vuole il calcolo
successivo. Dovrà sempre trattare insieme le situazioni che vi
arrivano con lo stesso valore.

**Un criterio costruttivo.** Per un momento fisso un campo finito,
letture deterministiche che non cambiano il mondo, gli stessi mezzi
residui e una richiesta di garanzia. Prendo gli
[ostacoli del 61](2026-12-13-formare-il-prossimo-passo.md), i gruppi
minimi di situazioni che con quei mezzi non ammettono più un piano
comune. A zero mosse residue basta che sia vuota l'intersezione
degli esiti ammessi. Cerco un nuovo ingresso `q` al circuito.

    Per ogni ostacolo rimasto intero a parità di x,
    occorrono due membri sui quali q dia valori diversi.

La condizione è necessaria e sufficiente per poter proseguire con
`(x,q)`, se ogni piano residuo può dipendere da quei valori. Infatti
un ostacolo lasciato intero rende impossibile il suo ramo. Viceversa,
da un ramo impossibile posso togliere casi finché resta un ostacolo.
Sarebbe rimasto intero. Se la consultazione cambia gli strumenti
disponibili, il conto va rifatto nel suo seguito.

Il passo dal criterio alla **costruzione** è lasciare libero il posto
di `q`. Su un primo ostacolo si collegano due applicazioni della
stessa operazione, con gli stessi parametri, a due membri del gruppo
e si richiedono risultati diversi. Per l'ostacolo successivo si
riusa **lo stesso** `q`, potendo cambiare i due membri. Una soluzione
del legame è già una proposta di mossa. Se l'operazione non ha ancora
un nome si espande il suo corpo con il 72. Trovare una coppia per
ciascun gruppo con una diversa operazione ogni volta potrebbe
costare più letture di quante ne abbiamo.

Da qui escono tre esiti diversi della stessa ricerca.

- Un'altra assegnazione alle variabili esistenti basta. È cambiata
  la soluzione del caso.
- Un ostacolo è intero per **ogni** assegnazione che conserva una
  certa condivisione. Se una differenza è già recuperabile, bisogna
  permetterle di arrivare fin lì. Si apre un uso, si costruisce il
  legame, si riprovano anche gli impegni che prima reggevano. È
  cambiato il circuito che produrrà soluzioni.
- Anche tutte le prove accessibili insieme lasciano intero un
  ostacolo. Per induzione il circuito riceverà gli stessi dati a
  ogni profondità. Manca una fonte, oppure va dichiarato il limite.

Se il conflitto dipende da più assunzioni congiunte, occorre
riaprirne almeno una. È la parte che prendo dalla
[diagnosi di Reiter](https://www.cs.ru.nl/~peterl/teaching/KeR/reiter.pdf).
Toccare ogni conflitto conosciuto lascia ancora da provare che la
modifica basti. Il ciclo proposta, controllo, controesempio è quello
della [sintesi guidata da controesempi](https://people.csail.mit.edu/asolar/SynthesisCourse2020/Lecture10.htm).
Per una lettura naturale spesso manca proprio la specifica completa
che renderebbe decisivo il controllo.

### Come una posta diventa la posta di un'altra ricerca

Fisso un punto in cui il circuito deve fornire un valore. Per ogni
occasione `e` in cui ci arriva, lascio aperto il valore e provo
le continuazioni. Chiamo `R(e)` l'insieme dei valori dai quali è
ancora possibile mantenere l'impegno entro il limite. Per ammettere
un valore mi serve un piano che regga a tutte le repliche ancora
possibili **in quella occasione**. L'occasione comprende ciò che
si sa fino a quel punto. Non posso scegliere il valore guardando
di nascosto come andrà a finire.

Ora voglio far servire uno stesso frammento in più occasioni.
È esattamente il problema del §I con le occasioni al posto delle
situazioni e `R(e)` al posto di `A(h)`. Per tenerle insieme occorre
un valore comune. Se manca, torno al posto aperto del §II.

**Perché la sostituzione è lecita.** In un albero finito, se lascio
accessibile al seguito l'intera storia visibile, posso innestare
dopo il valore scelto il piano che lo giustifica per ciascuna
occasione distinguibile. In senso inverso, un piano che già
funziona fornisce quei seguiti. Se comprimo *anche* la memoria del
seguito, devo esigere un piano comune per le occasioni che da lì
in poi non saranno più distinguibili. Se la nuova operazione costa
tempo, va sottratto prima di calcolare `R`.

Questo passaggio spiega da dove può venire un compito di formazione.
Il valore può essere l'argomento di una premessa. Può anche essere
la prima azione di un piano, o il giudizio se una prova lascerà
abbastanza informazione per finire. Il destinatario del valore
fornisce il criterio per giudicarlo. Una ricerca interrotta può
lasciare indeterminata l'appartenenza a `R`.

### Perché le abilità possono venire insieme

Seguo un solo dato. È il posto `q` appena costruito.

| Che cosa gli accade | Che cosa si vede dall'esterno | Che cosa andrebbe perduto |
|---|---|---|
| Una differenza raggiunge il seguito della lettura con la sua fonte. Le letture ancora possibili restano distinte. | **Comprensione** relativa a ciò che si potrà chiedere | Se si conserva solo la risposta di oggi, una domanda diversa può separare due letture ormai fuse. |
| Per fornire `q` si lega l'uscita di una prova al posto aperto in un'altra. | **Ragionamento** che costruisce un intermedio | Se ogni via deve essere già nominata, il nuovo legame resta fuori dalla lista. |
| Il valore manca. Dai piani che altrimenti fallirebbero si ricavano la prova da fare e l'occasione per farla. | **Iniziativa** | Se si aspetta la domanda finale, la fonte può non esserci più. |
| Si espongono i posti usati fuori dal frammento. Altre occorrenze possono occuparli, sotto gli stessi controlli. | **Trasferimento** | Se vi resta fissato l'indirizzo del primo caso, si ripete solo quello. |
| La prova riaperta era quella che stabiliva **quale esperienza cercare**. La nuova relazione rientra fra le premesse di quella scelta. | **Cambia il modo di imparare** | Se si ricorda soltanto l'esito della consultazione, la prossima verrà scelta come prima. |

La quinta riga è quella che rischia di restare una definizione.
Perderemmo la scommessa se dovessimo scrivere noi, per ogni specie
di problema, la condizione che dovrà rientrare. Provo a ricavarne
una tenendola fuori dalle operazioni iniziali.

## III. La ricerca incontra due modi di imparare

**La posta del conto.** Ho più regole possibili. Conosco le loro
previsioni e un primo riscontro. Posso chiedere alla fonte un altro
valore adesso. Poi dovrò dare il risultato su un caso che la fonte
non mi lascerà consultare. Quale riscontro mi permette di farlo?
Se il caso futuro non è ancora stabilito, devo saperlo fare su
tutti. Se lo conosco, può bastare molto meno.

Per avere un giudice controllabile uso le due viste della stessa
fonte del [75](2026-12-14-dove-finisce-il-gruppo.md). Registro **tutti**
i passaggi da un token al successivo. Di ognuno prendo inizio e fine
sia del token sia della parola che lo contiene.

| | Primo token | Sua parola | Token successivo | Sua parola |
|---|---|---|---|---|
| Estremi in byte, fine esclusa | `a,b` | `u,v` | `c,d` | `w,z` |
| Primo passaggio in [r420](../../tests/fixtures/prose/ladder/r420.txt) | 0, 8 | 0, 8 | 9, 16 | 9, 16 |
| Undicesimo | 80, 86 | 80, 87 | 88, 90 | 88, 90 |

Comincio con una famiglia povera. Un valore può fornire un altro
valore sommandogli una costante. Apro tutti gli accoppiamenti.
La prima riga fissa ogni costante per differenza. Per ogni altra
riga, una previsione sbagliata impedisce di tenere quei due usi
legati così. Il [conto A](2026-12-14-conti-del-78.md#a-quali-usi-si-possono-tenere-insieme)
ricava quali posti si possono tenere insieme senza perdere niente.
Su quattro frasi si ricostruiscono otto coordinate da cinque.
Nella quinta ne servono otto. Nessuno ha indicato alla procedura
un segno, una parola o la coppia di estremi da separare.

Seguo una delle uscite che superano le prime quattro frasi, `c`.
L'appendice controlla le altre, anche in verso inverso. Dopo il
primo riscontro, tre regole distinte sull'insieme dei 19 ingressi
di r420 prevedono `c`. Chiamo le regole come le loro previsioni.

    A = a + 9       B = b + 1       V = v + 1

La quarta, `u + 9`, coincide qui con A. Conservo la sua provenienza.
La fonte del gioco dice quale valore produce una delle colonne.
Assumo per ora che ne segua una dall'inizio alla fine. **Le colonne
sono programmi rivali.** Alcuni loro valori sarebbero già assurdi
come posizioni di un token. La partita serve a riconoscere un
programma dalle sue uscite. Nella IR si può leggere direttamente
`c`, anche come inizio del token nella riga dopo. Sarebbe un errore
far passare il conto per il costo di leggere la frase.

### Prima scelta, senza un criterio speciale per le osservazioni

Per ogni consultazione provo tutti i seguiti. Per ciascun esito
possibile provo a restituire, una alla volta, le colonne intere.
Una restituzione va bene se riproduce quanto richiesto per ogni
regola che avrebbe dato quell'esito. Basta una restituzione buona
per esito. Non ho dato alla procedura una regola per preferire una
certa forma di dissenso.

| Riga consultabile | A | B | V | Che cosa può ancora opporre l'ignoto |
|---|---:|---:|---:|---|
| 2 | 18 | 17 | 17 | Con 17 può ancora esigere due risultati diversi alla riga 11 |
| 11 | 89 | 87 | 88 | Ogni esito lascia una colonna sola |

La prima riga è già nota. **Fra le altre diciotto solo la 11
garantisce il seguito.** Qui si trova *bodies* davanti ad *as*.
Il riscontro sul testo è 88. Fra le tre colonne resta V. Sulla
[meridiana](../../tests/fixtures/prose/ladder/r150.txt) il medesimo
legame usa 77 per ritrovare 78 e lascia 76 alla fine del token.
Si recupera così la distinzione del 75 con un'altra via. Che il
gruppo cominci a 68 e che lo gnomone sia una parte della meridiana
sono due conclusioni che richiedono altre prove.

### Riaprire la prova che ha scelto la riga 11

Conservo ciò che ho appena fatto, comprese le prove perse. Libero
il posto della riga da consultare `i` e quello della riga di cui
sarà richiesto il valore `t`. Possono essere due qualunque delle
diciotto, purché diverse. Libero anche le due regole di un confronto.
Ogni volta torno a provare i seguiti. Chiedo se **quelle due**
regole bastino già a far perdere la consultazione.

Perché conservare anche le mosse che oggi non sceglierei? Domani
potrebbe essere accessibile soltanto una di esse. Se devo saper
dire quando è possibile finire, qualunque sia la parte di prove
rimasta accessibile, il caso di una prova sola mi obbliga a saper
giudicare ciascuna. Viceversa, con una sola consultazione concessa,
basta trovare fra le accessibili una prova giudicata sufficiente.
Questa posta produce il compito di formazione del §II.

**Da dove vengono quei posti?** Rigioco la sconfitta alla riga 2.
Tolgo un'uscita richiesta per volta e la lascio fuori se il ramo
rimane perso. A 17 le due colonne rimaste concordano su tutte le
uscite tranne la 11. Resta solo quella richiesta. Provo a togliere
le regole. Se ne tolgo una delle due posso rispondere, dunque
servono entrambe. Il primo esempio di formazione viene dalla prova
persa, con `i = 2`, `t = 11` e la coppia B,V. Ho ricavato così
anche quante regole confrontare. Che bastino due su altri casi
resta per ora un'ipotesi.

Registro i dati disponibili prima della consultazione, comprese le
due previsioni per `i`, che chiamo `p,q`, e le due per `t`, che chiamo
`r,s`. La lettera `q` indica qui un valore. La risposta della fonte
non figura nella riga. L'esito del tentativo di costruire un seguito
è il giudizio da riprodurre.

**Stessa costruzione su questa prova.** Apro i posti dei confronti,
provo l'uguaglianza e la diversità fra due qualunque dei 17 valori
disponibili, lego fino a due confronti nella stessa ipotesi. Sono
37.129 proposte comprese quella senza condizioni e quelle
contraddittorie. La procedura può ora scegliere **quale tentativo
giudicare** per distinguere le proposte. Il
[conto B](2026-12-14-conti-del-78.md#b-come-si-forma-il-criterio)
riporta le scelte. Dopo il primo giudizio e altri otto restano
due formulazioni. Concordano su tutte le 1.836 righe di questo
primo campo.

| Quando le due regole impediscono di finire dopo la consultazione | Condizione ricavata |
|---|---|
| S. Vedrei lo stesso valore e nel caso richiesto i due estremi destri differiscono | `p = q` e `b(t) ≠ v(t)` |
| T. Vedrei lo stesso valore e mi verrebbero richiesti due valori diversi | `p = q` e `r ≠ s` |

S può sembrare un'ottima scoperta del 75. In questa frase i due
estremi divergono alla riga 11. È anche l'unica su cui B e V
danno valori diversi. L'accordo fra le due spiegazioni di ciò che
fa perdere è perfetto.

### La contromossa viene da una mossa già fatta

Ora ho **due** riscontri da cui partire. Posso rigiocare la
formazione con la 11 come unico esempio iniziale. È un'ipotesi
sulla storia di apprendimento. La fonte e la prima prova restano
intatte. Cambiano le costanti, che diventano 8, 2, 1. Cerco fra i
nuovi tentativi uno su cui S e T dissentano. Il primo nell'ordine
dichiarato in appendice viene così.

| Regole | Che cosa vedrei consultando la 2 | Che cosa dovrei dire sulla 1 |
|---|---:|---:|
| A | 17 | 8 |
| V | 17 | 9 |

S lascia passare la consultazione. Sulla 1 i due estremi coincidono.
T la ferma. **Giudico la lite provando a rispondere.** A 17 posso
far seguire 8, che perde contro V, o 9, che perde contro A. Ogni
altro valore perde contro entrambe. È il decimo giudizio. Resta T.
Lo stesso procedimento che ha trovato il dato capace di giudicare
le colonne ha trovato un giudizio capace di cambiare **come
scegliere un dato**.

## IV. La prima mossa cambia davvero?

Riparto dall'elenco dell'acqua in [r300](../../tests/fixtures/prose/ladder/r300.txt).
Nessun confronto su questa tabella è servito a scegliere fra S e T.
Prendo come primo riscontro la riga 6, `a,b,u,v = 24,28,24,29`,
`c = 30`. La richiesta riguarda la 1. Per entrambi i metodi scorro
in ordine le righe disponibili. Salto anche quelle che non informano
affatto. Mi fermo alla prima che il metodo giudica sufficiente.

| | A | B | V |
|---|---:|---:|---:|
| Valore richiesto sulla 1, *Most* | 6 | 6 | 5 |
| Consultare la 2, *reefs* | 11 | 12 | 11 |
| Consultare la 3, *grow* | 17 | 17 | 16 |

**S propone la 2.** I due estremi destri di *Most* valgono entrambi
4. Se la fonte dice 11, e sul testo dice proprio 11, rimangono A e V.
Una vuole 6, l'altra 5. **T scarta la 2 e propone la 3.** A 16
risponderò 5. A 17 risponderò 6. Posso ignorare per sempre la
differenza fra A e B. Tutti e due i controlli dividono tre ipotesi
in due più una. È cambiato **chi può rimanere insieme**.

Tenendo ogni volta una riga come primo riscontro e una diversa come
richiesta, nelle altre tre frasi del primo gruppo ci sono 662
problemi. In 56 si può già rispondere, in 10 nessuna delle altre
righe basta. Nei 596 rimanenti T propone una verifica sufficiente
596 volte, S 587. In 244 casi le due liste differiscono, ma la
prima scelta di S va bene. Sarebbero controlli deboli se guardassimo
soltanto la risposta. Il [conto C](2026-12-14-conti-del-78.md#c-che-cosa-si-trasferisce)
include anche la richiesta di tutte le uscite.

### Che cosa ha attraversato il confine

Per applicare T posso dimenticare *bodies*, l'ordine del testo, la
somma, perfino il fatto che le previsioni siano numeri. Restano
due legami. Nell'ipotesi che la fonte dia lo stesso esito a due
storie, provo a legare a quell'esito una sola risposta. Se i due
valori richiesti differiscono ho costruito una sconfitta. In una
prova più grande restano esposti l'identità delle storie, la prova
proposta e l'impegno che ha prodotto i due valori. Sono questi i
posti per riusare la relazione.

**Dimostrazione indipendente dal conto.** Con una risposta obbligata
per situazione e un'osservazione determinata, se T trova una coppia,
nessun seguito che veda solo l'esito può riuscire. Se non ne trova
su una copertura completa, per ciascun esito prendo la risposta di
una qualunque situazione che lo dà. Tutte le altre che lo danno
richiedono la stessa risposta. Ho costruito il seguito. Posso
anche verificarlo raggruppando le situazioni per esito e tenendo
la prima risposta con la sua prova in ciascun gruppo. Una seconda
risposta diversa fornisce già i due testimoni. Si evita di formare
tutte le coppie. Resta il costo di generare le situazioni.

È la [dipendenza funzionale](https://www.cs.helsinki.fi/u/htoivone/pubs/tane_99.pdf)
fra esito osservato e risposta dovuta. Il criterio era deducibile
anche dal §II. Qui ho voluto vedere se si poteva **ricostruire
come relazione fra posti di prove**, dando al giudice la facoltà
di provare le risposte e al generatore quella di fare confronti.
Se si mette la formula T nel giudice che assegna gli esempi, si
perde il risultato sulla formazione. Se si conosce già la
dimostrazione conviene usarla.

**Una sconfitta di T.** Con gli esiti ammessi
`{a,b}, {b,c}, {a,c}` del [20](2026-12-13-pertinenza-e-scelta.md)
ogni coppia può ancora rispondere e la terna no. Anche una versione
di T che confronti le coppie per intersezione lascia passare una
consultazione costante. Qui deve riaprirsi **la grandezza del
gruppo confrontato**. Il criterio del §II resta valido. Le regioni
di decisione sovrapposte sono anche il problema di
[Javdani e colleghi](https://proceedings.mlr.press/v33/javdani14.html).
La loro garanzia sul costo atteso richiede un modello probabilistico.

## V. Quando è insufficiente ciò che arriva al circuito

Il passaggio cruciale per il [monito](../../TODO_TEORY.md#punto-di-partenza--dallo-stimolo-alla-missione)
è uscire dall'elenco di spiegazioni che ci siamo già dati. Applico
il criterio appena ricavato **a ciò che il circuito vede**.

Nella quinta frase del 75, *Earth's* fa cadere V. Provo a comporre
due delle previsioni scegliendo con un'uguaglianza fra due qualunque
dei valori disponibili prima dell'uscita. Con il primo riscontro
di r420, sulle 90 righe c'è una sola soluzione fra le forme del
[conto D](2026-12-14-conti-del-78.md#d-quando-bisogna-cambiare-ingresso).
Riguarda proprio `c`.

    Se v = B usa V. Altrimenti usa B.

La congelo e prendo i prefissi degli altri 26 testi. **Fallisce
6 volte su 541.** Due righe, entrambe la sedicesima del loro testo,
mostrano perché conviene smettere di allungare la formula.

| Fonte | `a,b,u,v` | `c` richiesto |
|---|---|---:|
| [r090](../../tests/fixtures/prose/ladder/r090.txt), *from ancient* | 92, 96, 92, 96 | 97 |
| [r340](../../tests/fixtures/prose/ladder/r340.txt), *wood (or* | 92, 96, 92, 96 | 98 |

La coppia realizza T. Gli esiti uguali sono ora le **quattro
coordinate in ingresso**, invece dei risultati di una domanda.
Anche una tabella con una risposta per ogni quadrupla sbaglia
almeno una volta. Qualunque circuito che debba anche traslare
la risposta quando si sposta l'origine sbaglia almeno sei volte
su questi dati. La regola che ha appena perso raggiunge quel limite.

### Quale ingresso aggiungere

Uso tutte le 631 righe come episodi ormai giudicati. Se sposto
l'origine sul primo token, rimangono 290 coppie con gli stessi
ingressi e uscite richieste diverse. Il posto di una nuova lettura
della fonte è libero. Provo a leggere un byte a ciascuno degli
indirizzi già prodotti dalla prova, lo stesso calcolo dell'indirizzo
per ogni episodio. Chiedo alla ricerca di eliminare tutte le
sconfitte con una lettura per episodio dove occorre.

La prima lettera del token ne lascia 19. Il byte alla fine esclusa
del token le lascia tutte. Agli indirizzi B e V **nessuna**. La
ricerca indica dove guardare senza ricevere un carattere da cercare.
Sugli ostacoli B e V coincidono. Nemmeno il conto completo autorizza
a sceglierne uno come spiegazione esclusiva.

Su questa collezione, per dare la risposta basta ora una tabella
indicizzata dai vecchi dati e dal byte. Per un ingresso nuovo
potrebbe mancare la riga o ricomparire una collisione. È diverso
avere trovato l'informazione mancante su tutte le sconfitte note
e avere imparato come leggerla dovunque. Per esempio, nelle due
varianti mie *wood (or* e *wood ((or* anche il primo byte in più
è uguale. Servirebbe un altro passo.

## VI. Cambiare l'impegno, poi cambiare la fonte

**Una previsione sul [76](2026-12-14-di-chi-e-l-ultima-parola.md).**
Prendo le cinque letture ipotizzate lì. Nella prima *warm* è una
proprietà dell'acqua, nella seconda è un luogo distinto. Tutte
le letture vedono gli stessi byte. Se mi basta ripetere il tratto
fra *in* e *water*, hanno una risposta comune. Se devo dire tutte
le proprietà attribuite all'acqua, nessuna profondità di ricerca
sui soli estremi sceglie fra le prime due. Se si chiede soltanto
se *agitated* modifichi *water*, nella famiglia del 76 posso
rispondere subito. Quella dipendenza era **assunta** nella famiglia.

**Una previsione sul [77](2026-12-14-altri-rispetto-a-chi.md).**
Lascio ferme le sette voci da *fish* a *tunicates* e l'ipotesi
del suffisso. La lettura `k` include nel confronto le voci dal
posto `k` in poi. Con 8 non ne include nessuna. Suppongo di poter
chiedere a chi conosce la lettura, una voce per volta, se l'abbia
inclusa. Ogni domanda costa uno.

| Che cosa voglio poter dire | Prima verifica necessaria per il costo ottimo nel caso peggiore |
|---|---|
| L'intero insieme di confronto interno | La quarta voce, *crustaceans*. Tre domande in tutto |
| Se vi sia almeno una voce interna | La settima, *tunicates*. Una domanda |
| Se vi siano tutte | La prima, *fish*. Una domanda |

La domanda sul posto `j` distingue `k ≤ j` da `k > j`. Due domande
residue distinguono al massimo quattro letture. Solo la quarta voce
lascia quattro letture da ciascun lato e si può dimezzare ancora
due volte. Per i due sì o no finali basta invece dividere i casi
per **risposta dovuta**. Si recupera il [61, §IV](2026-12-13-formare-il-prossimo-passo.md)
senza far entrare nomi di animali nella strategia.

Ora la fonte può dire soltanto se una voce è un cnidario. Concedo
persino che ogni voce inclusa debba esserlo davvero. Un no per
l'ultima esclude tutti i suffissi non vuoti. Un sì è compatibile
anche con l'esclusione dal confronto. Nel modello, a parità di
tutte le appartenenze positive, ogni `k` rimane possibile. Sono
ipotesi sulla forza del riscontro. **Nessun numero di domande
tassonomiche garantisce qui la prima riga della tabella.**
Usare il presupposto della lettura per confermare quella lettura
pagherebbe la prova con la sua stessa conclusione.

## VII. Che cosa vale la pena imparare

Perché riaprire la scelta di una prova, se a ogni occasione posso
semplicemente riprovare i seguiti? **Se il secondo modo costa meno,
conviene farlo.** È una spiegazione rivale anche quando la prima
mossa è quella prevista da T.

Nel §III si possono mettere insieme le proposte che fanno le stesse
previsioni sulle verifiche accessibili. Delle 37.129 scritture
restano 543 comportamenti e 94 tipi di verifica. Pagando anche
il primo giudizio, già ottenuto dalla sconfitta, la scelta per
[ricerca binaria generalizzata](https://proceedings.mlr.press/v84/mussmann18a.html)
ne costa dieci. Prendere ogni volta il primo tentativo conteso ne
costa quindici. Se si trascura la prova già fatta, il confronto
diventa dieci contro cinquanta. La traccia ha valore anche per
la via rivale.

**Si può risparmiare più lavoro decidendo che cosa riusare.**
Nella prova della sconfitta separo il frammento che tenta di
costruire il seguito. Le previsioni gli arrivano da fuori. Per la
prima regola deve poter restituire `r` quando riceve `p`, per la
seconda `s` quando riceve `q`. Ciò che esce è il giudizio di
possibilità. Al confine del frammento, secondo il criterio del
72, dall'esterno entrano quattro valori. Non serve avere già
scoperto quali confrontare.

Ripeto la stessa ricerca su **tutti** i confronti fra i quattro
valori. Le scritture sono 79. Con il primo giudizio e altri
[tre](2026-12-14-conti-del-78.md#il-confine-della-prova) esce T
da sola. **Qui non occorre nemmeno il secondo punto
di partenza.** La spiegazione S era in gara perché avevo esposto
anche i dati che servivano a produrre le previsioni. Si può
conservare il percorso fino a quei dati senza passarli tutti come
argomenti al giudice. È un modo di rendere più corta la ricerca
usando la struttura della prova.

La riduzione vale finché il frammento è sufficiente. Se dopo il
primo esito rimane un'altra consultazione capace di separare le
due regole, con gli stessi quattro valori posso vincere dove prima
perdevo. Ciò che resta accessibile deve tornare fra gli ingressi.

Se formare e mantenere una regola costa `F`, rifare ogni volta il
lavoro costa `d` e riconoscere e applicare la regola costa `s`,
per `n` riusi uguali conviene conservarla quando `n(d − s) > F`.
Fra i costi vanno contate anche le applicazioni inutili e le
revisioni. È il problema dei [risultati appresi costosi da riconoscere](https://projects.iq.harvard.edu/files/teamcore/files/1990_1_teamcore_mlj.pdf)
di Soar. È anche un precedente diretto per la quinta abilità.
In [Soar](https://www.khoury.northeastern.edu/~shivers/papers/soar-learn87.pdf)
una prova può lasciare conoscenza che guida la scelta di operatori.
In [DreamCoder](https://people.csail.mit.edu/asolar/papers/EllisWNSMHCST21.pdf)
si imparano sia una libreria di programmi sia una guida alla ricerca.
Per parrot0 vogliamo poter discutere e ritirare anche il motivo
per cui una proposta ha preceduto un'altra.

**Se la ricerca si interrompe.** Un piano verificato dà un limite
superiore al costo minimo. Un ostacolo dimostrato può darne uno
inferiore per un'intera famiglia. Se costa almeno quanto un piano
che già ho, posso sospenderla quando cerco un solo ottimo. Conservo
la prova del taglio e riapro se cambia il piano, il repertorio o
il costo. Una stima orienta l'ordine. Per valutarla sulla traccia
di un [LLM](2026-12-14-appunti-campionamento-funzione-di-valutazione.md)
distinguerei quante volte sceglie una mossa da come finisce il
compito se si impone quella prima mossa a parità di mezzi residui.
Per darle credito sulla formazione servono anche seguiti nuovi
giudicati indipendentemente. Qui non ho campionato alcun modello.

## VIII. Una previsione che si può perdere

Nella [KB delle azioni informative](../../kb/core/inquiry.p0#L44)
una prova entra fra le candidate se separa **almeno due mondi**.
Con più prove la [risposta](../../kb/core/inquiry.p0#L67) ammette
la pluralità. Il [caso delle due leve](../../tests/p0t/reasoning/informative_action.p0t#L28)
prevede già l'aggiunta e il ritiro di un fatto `observes` tramite
il banco. Con due mondi e due risposte diverse quel caso non
separa i criteri. Resta distinto l'impegno di poter insegnare
la condotta [parlando](../../MANTRA.md#L18).

Conservo del §IV solo le coincidenze. In questa variante teorica
suppongo due prove disponibili e la possibilità di farne una sola.
Gli esiti sono dichiarati in ciascun mondo. Una mancata derivazione
nella KB aperta non darebbe da sola lo zero. La tabella mette alla
prova la meccanica. Non certifica la comprensione di un turno.

| Mondo | Prova α | Prova β | Richiesta G | Richiesta G′ |
|---|---:|---:|---|---|
| 1 | 1 | 1 | x | x |
| 2 | 0 | 1 | x | y |
| 3 | 1 | 0 | y | x |

1. **Cambio soltanto l'impegno.** Per G deve uscire la sola β.
   Per G′ la sola α. La regola che cerca una coppia distinta
   propone entrambe in tutti e due i casi.
2. **Ritiro la lezione che rende accessibile β.** Per G rimane
   una possibilità informativa ma nessuna garanzia. Per G′ la
   prova e la ragione della scelta restano intatte. Una nuova
   lezione che renda osservabile la stessa distinzione a esiti invertiti
   riapre G a motore invariato.
3. **Ritiro invece il decimo giudizio del §III.** Se quello era
   l'unico sostegno che separava S da T, tornano due metodi
   compatibili. Rimangono il riscontro 88 e le prove indipendenti.
   Se è già disponibile la dimostrazione del §IV, T conserva
   quel sostegno. Anche la formazione sui quattro posti del §VII
   sopravvive. Il ritiro di un esempio non abolisce un teorema.

Una previsione più severa riguarda **quando** si può escludere
la seconda riga del §IV. Fermo il conto ai medesimi quattro giudizi
del §VII. Con i soli posti che entrano nel frammento resta una
formulazione e impone l'esclusione. Con tutti e 17 i valori ne
restano 808. Sul conflitto fra A e V sette segnalano l'ostacolo
e 801 lo ignorano.
Il secondo procedimento può tentare la scelta giusta, ma non può
giustificarla con l'accordo fra le sue rivali. La previsione riguarda
la prova disponibile **prima** che arrivi un altro riscontro.

Il primo e il secondo punto possono riuscire anche ricalcolando
ogni seguito. **Il terzo è essenziale per attribuire il risultato
all'apprendimento.** Deve essere possibile risalire dalla prima mossa
alla relazione formata, alla prova da cui è uscita e al lavoro che
ha sostituito. A parità di mezzi, dove quella formazione era il solo
vantaggio, ritirarla deve far perdere il vantaggio specifico. Può
sopravvivere la risposta. Se a cambiare sono soltanto i nomi nella
spiegazione, la tesi sul cambiamento del circuito ha perso.

La [lettura delle clausole](2026-12-14-conti-del-78.md#e-fin-dove-arriva-la-kb)
mostra il primo vuoto. Parrot0 può già descrivere gli usi di una
variabile e alcune dipendenze di una prova riuscita. Nelle vie lette
manca il passaggio generale che fa delle prove tentate, con le
alternative che le hanno battute, altrettanti casi su cui il
generatore possa tornare. La garanzia del 72 riguarda la forma
dei frammenti positivi. L'impegno, le fonti, il giudice, l'accesso
alle tracce e i limiti delle famiglie in questo capitolo sono
scelte di chi scrive.

**Domanda successiva.** Davanti a una risposta già sostenuta,
come ricava la ricerca dal turno e dalla KB viva **quale seguito
deve ancora garantire** e dove cercare un giudizio indipendente?
Qui ho imposto io la richiesta di saper rispondere anche dopo che
una fonte è diventata inaccessibile. Se occorre che l'autore
indichi ogni volta la prova da rigiocare, l'iniziativa è rimasta sua.
