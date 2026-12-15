# 81. Che cosa salvare di un tentativo fallito

Un ramo si è fermato perché gli manca una premessa. Un altro ha
ottenuto qualcosa che il primo avrebbe saputo usare e si è fermato
più avanti. **Posso sapere perché sono falliti entrambi e aver già
buttato via la loro soluzione.**

La [domanda dell'80](2026-12-15-come-avanza-la-frontiera.md#vi-una-trappola-per-la-ricerca)
era quale traccia permetta di costruire sia la mossa sia l'obiezione
alla mossa. Provo a ricavare le due cose dalla stessa operazione.
**Prendere ciò che è riuscito dentro un tentativo e cambiare il
seguito a cui lo si consegna.** La prima volta si cerca chi ne
ha bisogno. La seconda si cerca a quale altra conclusione, già
sostenuta, la nuova via potrebbe fare concorrenza.

> **Statuto, 15 dicembre 2026.** Costruzione teorica e conti sui
> sorgenti a `caca78ed`. Ho scelto la famiglia delle trasformazioni
> e gli impegni con cui giudicarle. Il primo conto percorre i file
> sotto `kb/` senza indicargli il punto o i predicati. Il secondo
> ricostruisce un uso locale di una delle proposte. I dialoghi
> costruiti qui sono variazioni sulla carta. Nessuna nuova esecuzione
> di parrot0. [Dati e conti ripetibili](2026-12-15-conti-del-81.md).

## I. Due tentativi possono completarsi

Supponiamo che per ottenere una conclusione servano insieme un dato
e una catena di conseguenze. Una via per trovare il dato si è
esaurita. Di quella catena **non è stato provato neppure il primo
passo**. Altrove ho trovato il dato per un'altra via, ma la catena
che lo aspettava si è spezzata. Una memoria che elenchi solo le
premesse mancate mi invita a cercare due cose. Potrei già averle.

Che cosa dovrei ritrovare nella IR?

- **L'impegno** che giustifica ancora la ricerca, la sua origine e
  quali esiti potrebbero soddisfarlo o smentirlo.
- **L'applicazione** della regola, in quale turno e sotto quali
  ipotesi. Per ogni uso, il posto nella clausola, i valori che vi
  sono arrivati **insieme** e da dove. Due chiamate alla stessa
  regola possono aver legato la stessa variabile a valori diversi.
- **Dove riprendere** con quei valori. Che cosa era riuscito, che
  cosa è stato escluso, che cosa rimaneva da visitare. Per una
  ricerca interrotta servono anche il limite incontrato e il lavoro
  che resta disponibile.

Basta poter ricostruire queste informazioni al costo ammesso. Per
esempio, se la clausola è ancora la stessa, la continuazione può
essere indicata dalla posizione di arresto. Da una lista di valori
senza le rispettive applicazioni rischierei di comporre il soggetto
di un tentativo con la destinazione di un altro.

C'è un precedente molto vicino. Nell'[esempio 3 di Lee, Ludäscher
e Glavic](https://www.cs.uic.edu/~bglavic/dbgroup/assets/pdfpubls/LL18.pdf#page=3)
una condizione riuscita è lasciata fuori dalla spiegazione di una
derivazione fallita. Per spiegare quel fallimento basta risalire a
ciò che l'ha impedita. **Per cambiare la derivazione, proprio una
parte riuscita può essere il pezzo da trasferire.** In
[ProSynth](https://r-mukund.github.io/pdf/2020-POPL.pdf) la
provenienza di esiti presenti e mancanti serve già a vincolare
la sintesi di programmi Datalog da specifiche di ingresso e uscita.
Qui fra le cose da cercare c'è anche un altro ingresso sul quale
la modifica avrebbe conseguenze giudicabili.

## II. Come trovare il posto da aprire

Prendo una famiglia piccola delle [mosse del 72](2026-12-14-il-generatore-delle-mosse.md).
In ogni regola copro a turno il nome di una chiamata positiva.
Restano al loro posto la testa, tutti gli argomenti, le identità
fra variabili, l'ordine, le altre chiamate e le negazioni. Chiamo
`C` tutto ciò che resta. Scrivo `p × C` se la chiamata in quel
posto è a `p`. Due scritture che cambiano solo i nomi delle variabili
contano una volta.

| Quale chiamata | Contesto C | Contesto D |
|---|---|---|
| p | presente | presente |
| q | da proporre | presente |

Se in `D` le due vie esistono già, provo a dare a `q` il seguito
che in `C` attende `p`. La ricerca visita anche lo scambio inverso.
Richiedo che i due contesti abbiano lo stesso predicato di testa
con la stessa arità. Le due chiamate devono avere la stessa arità
fra loro. Ogni altro vincolo di `C` rimane. È una congettura di
riuso. Potrebbe esserci un'ottima ragione per lasciare vuota la
casella.

Su **6.626 regole distinte** trovo 71 proposte. Per quattro di esse
lo stesso scambio si vede già in due contesti diversi. Tre riguardano
il significato di una parola. Una riguarda il modo di arrivare a un
verdetto. Sono emerse anche proposte come giustificare la presenza
di un luogo in un altro con quella stessa conclusione. Senza una
prova ulteriore quel giro lascia tutto come prima.

Come scegliere? Si può partire dall'altro capo. Per ogni tentativo
ancora dovuto cerco le proposte in cui `p` si è fermata e `q` ha
consegnato dei valori in un altro ramo dello stesso problema.
Provo quei valori **sul seguito rimasto da fare**, sotto i vincoli
del ramo che li riceve. È qui che la traccia del §I fa un lavoro
che manca al [conto sulle sole forme](2026-12-15-conti-del-81.md#a-dove-si-può-tentare-uno-scambio).

## III. Quale dei due rami possiede il dato

Scelgo io un impegno per rendere controllabile il passaggio. Nel
[dialogo sul contenimento](../../tests/p0t/crossing/mix_place_containment.p0t#L24)
dopo *Is Tokyo in Asia?* si passa a *And Madrid?* e poi a *What
about Beijing?*. Chiedo che, nella stessa lettura, passando a un
altro soggetto si possa rendere conto di ciò che si sa come per
la domanda intera. Il file dà esempi di questa condotta. Estenderla
è un'ipotesi sul dialogo.

**Quale posto cambia?** Con la sola parola piena del frammento
provo a sostituire, una per volta, le quattro parole della domanda
piena. Due sostituzioni tolgono l'accesso alla lettura. Una chiede
se Tokyo sia a Madrid o a Pechino e perde il verdetto atteso.
Solo la sostituzione di *Tokyo* conserva entrambi i giudizi del
dialogo. Un meccanismo che riprendesse sempre l'ultima parola qui
sceglierebbe *Asia*.

Incrocio le quattro diverse domande piene del file con i due
frammenti, ogni volta in una storia separata. In sette casi la
via ellittica sostiene già lo stesso verdetto della domanda
ricostruita. Nell'ottavo si parte da *Is Paris in Spain?*. La
risposta a quella domanda menziona la Francia. **La domanda ha
lasciato in memoria la Spagna.** Ora viene *What about Beijing?*.

Seguo il [piano che deve produrre la risposta](../../kb/core/place-questions.p0#L103).
Gli occorre un verdetto. Qui ci sono cinque modi di cercarlo.
Indico con `F` la lettura piena e con `E` la ripresa. I nomi
compaiono dopo aver fatto il conto del §II.

| Dove si cerca il verdetto | Via F | Via E |
|---|---|---|
| Si raggiunge il luogo chiesto | Manca la coppia esplicita | Arriva Pechino–Spagna. Manca il percorso |
| Si raggiunge un altro continente | Manca la coppia esplicita | Arriva Pechino–Spagna. La Spagna non occupa il posto del continente |
| Si raggiunge un altro paese | Manca la coppia esplicita | Nessuna clausola |

Il ramo che sa trattare un altro paese si è fermato **prima** di
chiedere se la Spagna sia un paese. L'altro ramo ha già ottenuto
Pechino e Spagna. Dei 19 posti aperti nelle cinque regole uno
solo dà una regola nuova col criterio del §II. Mette la via `E`
nella [terza continuazione](../../kb/core/place-questions.p0#L39).
Il ricordo del fallimento su *continente* da solo avrebbe potuto
suggerire di cambiare la classificazione della Spagna.

Rigioco la parte mai visitata. Manca una via ammessa da Pechino
alla Spagna. La Spagna ha un continente. Da Pechino c'è un passo
alla Cina, che ha un continente ed è diversa dalla Spagna. Si può
dire dove porta il passo noto, con la riserva prevista dalla
[forma di risposta](../../kb/core/place-questions.p0#L73).
L'assenza riguarda la ricerca finita di quei percorsi nella KB.
Non autorizza una negazione geografica.

**Quale relazione si è formata?** Raccolgo le due vie per fornire
la premessa. I posti che attraversano il confine danno `R(T,X,Y)`.
Il turno `T` torna nella testa, `X` è ciò di cui si parla e `Y`
entra nel seguito anche quando sparisce dalla risposta. Prima
potevo raccogliere le due vie solo nei primi due usi conservando
le prove di partenza. Usare `R` anche nel terzo aggiunge la prova
appena ricostruita. Per ora resta una proposta.

Come controllo, dopo la stessa domanda *And Madrid?* porta alla
Spagna per una via già presente. Proprio quella via fa fallire
la premessa che autorizzerebbe la nuova risposta. Se la ricerca
del percorso fosse stata interrotta per costo, anche il nuovo
ramo dovrebbe restare sospeso.

## IV. Come costruire un'obiezione alla propria mossa

Chi potrebbe smentire il trasferimento? La nuova via si fida di
una premessa di `E`. L'attuale lettura piena non ha riconosciuto
una coppia nel turno. **E se l'apertura che ha autorizzato la
ripresa avesse impedito di vedere una domanda già completa?**

Per trovare il caso riapro la prova di `E`. Dipende insieme dal
riconoscimento dell'apertura e dal fallimento di `F`. Risalgo
alla prima premessa fallita di `F`, la verifica sulla parola
iniziale. Quali pezzi potrebbero superarla se venissero per primi?
Le quattro domande piene la superano già. Le provo dopo l'apertura.
Per giudicare il risultato c'è un
[vincolo su un'altra famiglia di domande](../../tests/p0t/conversation/question_resumed.p0t#L42).
Dopo una domanda sulla Francia, *And what is the capital of Spain?*
mantiene il proprio argomento. Assumo che anteporre quell'*and*
a ciascuna domanda completa del nostro insieme debba conservarne
il giudizio. È la fonte dell'obiezione. Il risultato della nuova
regola non interviene nel calcolo di ciò che va conservato.

È la mossa del [test metamorfico di Chen, Cheung e Yiu](https://www.cse.ust.hk/faculty/scc/publ/CS98-01-metamorphictesting.pdf).
Una relazione fra gli esiti di due ingressi consente di usare
il primo per controllare il secondo. Qui la prova della mossa
suggerisce **quale parte del secondo ingresso variare**. La validità
della relazione fra gli esiti richiede una ragione propria.

Vario anche i frammenti. Per ognuna delle quattro domande di
partenza combino le due aperture con i quattro soggetti incontrati
fin qui. Sono 32 seguiti brevi. Aggiungo le 16 riprese con *and*
e una domanda intera. Fra le combinazioni così prodotte, dopo
*Is Paris in Spain?* si incontrano queste due.

| Seguito | Che cosa arriva per la via E | Quale giudizio è dovuto |
|---|---|---|
| *And Tokyo?* | Tokyo, Spagna | Dare il passo noto verso il Giappone |
| *And is Tokyo in Asia?* | Tokyo, Spagna | Confermare la via per l'Asia attraverso il Giappone |

La [via piena](../../kb/core/place-questions.p0#L27) cerca *is* in
posizione zero. Trova *and*. La [via ellittica](../../kb/core/place-questions.p0#L55)
può prendere *Tokyo* fra le parole e la Spagna dall'ultima domanda
di questa famiglia. La proposta ora dà in entrambi i casi la
risposta con riserva sul Giappone. Nel secondo contraddice una
[risposta che avevamo già](../../tests/p0t/crossing/mix_place_containment.p0t#L12).
Si può scartare il trasferimento incondizionato **prima di sapere
come risolvere il secondo caso**.

## V. Il punto in cui serve una differenza

Nel confronto appena visto lascio al seguito il soggetto, la
destinazione ereditata e tutte le loro conseguenze geografiche.
Gli tolgo la possibilità di rileggere il turno. Ai due ingressi
arriva lo stesso valore. Qualunque decisione presa solo su quello
è sbagliata almeno una volta. Ritroviamo la [condizione del 78](2026-12-14-quando-la-ricerca-impara.md).
Qui la coppia che la viola è uscita **dalla modifica del circuito**.

**Dove cercare il controllo?** Riapro la via trasferita. Per
ciascuna delle sue premesse positive cerco nelle regole chi usa
una chiamata a quel predicato, espone nella testa esattamente i
suoi argomenti e richiede almeno un'altra premessa. Provo
ad aggiungere il giudizio così trovato all'uso nuovo. La ricerca
può incontrare la distinzione dove la KB ha già avuto bisogno
di farla per tutt'altro scopo.

Su cinque premesse soltanto una offre proposte, la lettura di
una parola del turno. Dà **tre** controlli. La parola può indicare
un referente noto, essere il soggetto di una proprietà o essere
l'unica parola piena distinta. A memoria del discorso e conoscenze
fissate, se uno dei primi due passa su *And Tokyo?*, la stessa prova
passa anche aggiungendo *is*, *in* e *Asia* intorno a *Tokyo*.
Nessuna congiunzione di quei due può risolvere il conflitto.
L'[appendice C](2026-12-15-conti-del-81.md#dalla-differenza-al-controllo)
riporta tutte le vie e le condizioni del confronto.

[`resume_referent`](../../kb/core/discourse.p0#L621) verifica che
`X` sia una parola piena del turno e che non ce ne sia un'altra
diversa. Per *And Tokyo?* riesce. Per *And is Tokyo in Asia?* trova
anche *Asia*. Posso far dipendere l'uso nuovo di `E` da quel giudizio.
**Un bit basta e due stati sono necessari** per decidere se lasciar
passare la nuova prova nei casi in conflitto. Anche un'altra
distinzione che separi gli stessi casi andrebbe bene. Se il turno
resta consultabile, il bit si può ricalcolare.

| Solo piano esaminato | Frammenti risolti su 32 | Complete risolte su 16 | Complete con errore | Complete senza verdetto |
|---|---:|---:|---:|---:|
| Prima | 26 | 5 | 8 | 3 |
| Con lo scambio | 32 | 6 | 10 | 0 |
| Con il controllo sullo scambio | 32 | 5 | 8 | 3 |

Lo scambio libero guadagna anche una risposta che sembra dargli
ragione. Se la domanda completa ripete la Spagna, ereditarla
produce lo stesso giudizio. Basta cambiare l'antecedente per
mettere in dubbio la ragione di quel successo.

**L'impegno decide dove fermarsi.** Se si chiedeva di acquisire
le sei prove mancanti senza introdurre nuovi verdetti incompatibili,
il controllo basta in questo campo. Se si chiedevano tutte le
risposte, restano undici casi. Una via per chiuderli consiste nel
provare anche la lettura del resto dopo l'apertura e, quando ha
una domanda autonoma sotto il vincolo del §IV, far valere quel
giudizio. Il diritto di dare precedenza a quella lettura è ancora
un'ipotesi. Il conto locale lascia aperto che cosa decida parrot0
fra le diverse facoltà.

C'è una rivale ancora più economica da descrivere. **Se ho ricostruito
la domanda piena per giudicare la risposta, posso anche rispondere
con quella.** Su questi casi è sufficiente. Per accreditare alla
nuova relazione un vantaggio bisogna includere nel confronto il
costo di ricostruire la domanda, di conservare la relazione e di
cercare le obiezioni. La [nota sulla proprietà](../../kb/core/property-questions.p0#L123)
documenta persino un caso in cui raccogliere due vie dietro uno
stesso predicato esauriva il lavoro disponibile.

## VI. Quanta traccia basta

Fissiamo ora le cose che si possono ancora chiedere alla memoria.
Ho un numero finito di tentativi, un collegamento proposto e un
insieme finito `K` di controlli possibili. Posso aggiungere al
collegamento una qualunque congiunzione `G` di quei controlli,
anche vuota. I controlli leggono valori già fissati. Esigere una
condizione in più può soltanto togliere vie. Presuppongo copertura
delle vie e risorse sufficienti per valutarle.

Per ogni caso e per ciascun esito tengo separate le vie che possono
produrlo. Su una via `v` raccolgo in `S(v)` i controlli riusciti
insieme. Mi interessa sapere se, introdotta `G`, l'esito resta
raggiungibile.

    L'esito passa se esiste una via v per cui G ⊆ S(v).

Unisco le alternative solo a questo punto. Con una via che verifica
`a` e un'altra che verifica `b`, l'unione dei due elenchi inventerebbe
una prova di `a` insieme a `b`. Il guasto è lo stesso che nel §I
mescolava valori di applicazioni diverse.

**Risultato.** Per rispondere a tutte queste domande basta tenere
gli insiemi `S(v)` massimali per inclusione, distinti per caso ed
esito. Due tracce danno le stesse risposte esattamente quando hanno
gli stessi massimali.

Infatti, ogni insieme omesso è contenuto in un massimale. Qualunque
richiesta che il primo soddisfaceva è soddisfatta anche dal secondo.
Nell'altro verso, fra tutte le congiunzioni che ricevono risposta
positiva, quelle massimali sono proprio gli insiemi conservati.
Le risposte permettono dunque di ricostruirli. È la [frontiera
positiva di Mannila e Toivonen](https://www.cs.helsinki.fi/u/htoivone/pubs/dmkd97borders.pdf#page=8)
applicata alle prove che sopravvivono. Una via con insieme vuoto
lascia passare la congiunzione vuota. La mancanza di vie blocca
anche quella.

Per ogni risposta dovuta occorre che resti almeno una via. Per
ogni esito vietato dalla richiesta bisogna impedirle tutte. Una
via vietata con insieme `S` obbliga perciò a scegliere almeno un
controllo in `K ∖ S`. Se ogni via di una risposta dovuta è contenuta
in qualche insieme vietato, **nessuna di queste congiunzioni può
riuscire**. Occorre riaprire le prove per trovare un'altra
osservazione o cambiare il collegamento.

### Se domani si ritira una lezione

Una prova che passa `a,b` deve tutto alla lezione `l`. Un'altra
passa solo `a` e dipende da `m`. Per oggi basta ricordare la prima.
Dopo il ritiro di `l` la seconda decide se si può ancora esigere
`a`. È il [problema di aggiornamento del 63](2026-12-13-ricordare-per-correggersi.md#ii-quando-una-memoria-breve-può-aggiornarsi-da-sola).

C'è un'estensione esatta se i ritiri possono solo togliere prove.
Sia `L` la famiglia finita di origini ritirabili e `D(v)` quelle
necessarie insieme per la via `v`. Distinguo le alternative che
giustificano anche i controlli, in modo che ciascuna via abbia
dipendenze fissate. Se ritirare una fonte fa cadere soltanto un
controllo facoltativo, conservo anche la via che ne fa a meno.

    Passa dopo i ritiri W se, per una stessa via v,
    G ⊆ S(v)   e   W ⊆ L ∖ D(v).

Tengo i massimali delle **coppie** `(S(v), L ∖ D(v))` ordinate
per inclusione su entrambi i lati. La dimostrazione si ripete
chiedendo tutte le combinazioni di controlli e ritiri. Una prova
può sostituirne un'altra per sempre, in questo gioco, se supera
almeno gli stessi controlli dipendendo al più dalle stesse fonti.
Contare le fonti o le prove non basta.

Per esempio la [capitale della Cina](../../kb/facts/geography-world.p0#L765)
offre due vie verso lo stesso passo. Una legge la capitale
direttamente, l'altra passa per [`administrative_capital`](../../kb/core/procedures.p0#L80).
Se viene meno il sostegno della capitale, nessuna delle due lo regge.
Per Parigi c'è anche un [fatto distinto](../../kb/core/world-facts.p0#L1691).
Il confronto riguarda la dipendenza di quei passi da quelle righe.
Due righe potrebbero ancora provenire dalla stessa testimonianza.

**Limiti della compressione.** Con due controlli e due origini,
ammettendo tutte le combinazioni, occorre distinguere
[168 stati](2026-12-15-conti-del-81.md#e-un-conto-sulla-memoria)
per un solo esito. Il risultato riguarda le risposte a quelle
domande. Ricostruire una prova può richiedere molto di più.
Già tutti i sottoinsiemi di metà dei controlli, per un numero pari
di controlli, possono essere massimali insieme. Una via ancora da
esplorare lascia aperta un'esclusione che dipende da lei. E se un
ritiro rende vera una premessa per assenza può persino nascere
una prova. Nel §III basta perdere il percorso verso il luogo chiesto
per dover riesaminare proprio quella premessa. Qui occorre tornare
alle applicazioni, alle assenze e alle fonti del §I. Anche il
controllo trovato nel §V dipende da un'assenza.

## VII. Che cosa cambia nella ricerca

Un ordinamento invitante darebbe la precedenza agli scambi già
visti in due contesti. Lo si può giudicare sulla sua stessa prova.
Quante regole scritte si potrebbero ritrovare dalle altre tre
caselle? Nel [conto sulle forme](2026-12-15-conti-del-81.md#b-unobiezione-al-criterio-di-ricerca)
sono **28**. Per quante ci sarebbero stati due precedenti dello
stesso scambio una volta nascosta la risposta? **Zero.** La soglia
che lasciava quattro proposte nel §II avrebbe scartato tutte le
ricostruzioni disponibili. È una ragione per riaprire la regola
che decide quando rinunciare a cercare. Resta da valutare quanto
convenga visitare prima quei quattro casi a parità di lavoro.

Il circuito proposto tiene insieme le cinque domande della
[missione](../../TODO_TEORY.md#punto-di-partenza--dallo-stimolo-alla-missione).
Comprendere il seguito richiede di ritrovare quale posto può
cambiare conservando l'impegno. Ragionare richiede di consegnare
valori ottenuti insieme a una catena che li sappia usare. Trasferire
quella via espone un caso in cui invade una decisione già presa.
Da qui l'iniziativa di cercare quel caso senza attendere la
correzione. Quando la decisione esaminata è il taglio di un ramo,
l'obiezione investe il modo di imparare. In tutti i passaggi si
riapre la destinazione di una prova.

**Una previsione che distingue le spiegazioni.** A parità di
tempo, se resta solo l'esito finale dei rami e ricostruirli costa
più del residuo, la nuova combinazione del §III perde il vantaggio
della coppia già trovata. La risposta su Madrid può restare intatta.
Se alla stessa spesa basta ridire la domanda intera, quel vantaggio
cade. Se invece si conserva la coppia e si perde ogni accesso alla
differenza del §IV, la correzione incondizionata torna a fallire
anche disponendo di tutta la geografia.

**Dove siamo.** [Le clausole e le prove riuscite](2026-12-15-conti-del-81.md#d-che-cosa-si-può-ritrovare-oggi)
sono in parte interrogabili. L'unione dei tentativi, la ricerca
dell'obiezione e la revisione del taglio sono costruzioni di questo
capitolo. Ho scelto la famiglia degli scambi, il dialogo da seguire
e la portata dei due impegni. Cambiare il solo nome di una chiamata
non basta già per le [due letture della proprietà](../../kb/core/property-questions.p0#L100),
dove a una premessa ne corrispondono due.

**Questione successiva.** Se la traccia consente sia di rifare
la strada nota sia di cambiare il circuito, da che cosa si può
prevedere, prima di pagarle entrambe, quale strada lascerà più
problemi risolvibili al prossimo incontro? Nel costo rientrano
anche ritrovare i tentativi e mettere alla prova la propria scelta.
