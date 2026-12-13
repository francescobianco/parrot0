# Che cosa può cambiare senza perdere la soluzione

> **Statuto.** Venticinquesimo testo della serie. Il
> [ventiquattresimo](2026-12-13-formazione-della-composizione.md)
> ricavava parti di un ragionamento dai cambiamenti che la risposta
> deve seguire. Qui cerchiamo da dove vengano quelle leggi. I §§3–6
> stabiliscono un risultato finito sul rapporto fra imparare che una
> soluzione esiste e saperla indicare. Gli esempi sono esperimenti
> mentali. L'uso proposto della memoria di parrot0 è da costruire.

«La biblioteca ha cambiato l'orario. Devo rifare il piano per ritirare
il libro?»

«Hanno solo posticipato la chiusura di mezz'ora.»

Sembra possibile rispondere senza aver visto il piano. Se potevi
ritirare il libro prima, puoi ancora farlo alla stessa ora.

«Passo sempre dieci minuti prima della chiusura, quando esco dal lavoro.»

Qui si apre una differenza. L'ora di uscita dal lavoro è rimasta la
stessa? Il lettore intende arrivare quando esce, oppure arrivare dieci
minuti prima che chiudano? Le due istruzioni potevano coincidere ieri.
Spostare la chiusura le separa. Anche l'ultima corsa dell'autobus
potrebbe essere rimasta dov'era.

Ci interessano entrambe le intuizioni. La prima contiene una capacità
preziosa per parrot0. **Si può sapere che una soluzione sopravvive a
un cambiamento prima di conoscere la soluzione.** La seconda indica
che per usare questa capacità occorre capire esattamente che cosa si
sta conservando.

## 1. Quale legge ci serve davvero

Il testo precedente chiedeva a una funzione di risposta F di seguire
un cambio di nomi g.

    F(g h) = g F(h)

Quella forma è esigente. Immaginiamo che prima fosse possibile ritirare
il libro solo alle 17 e ora si possa anche alle 17:30. Un pianificatore
che preferisce l'ora più tarda cambierà risposta. Un altro può
continuare a dire le 17. Entrambi possono soddisfare la richiesta
«indicami un'ora possibile».

Chiamiamo V(h,p) il giudizio che il piano p soddisfa l'impegno nella
storia h. Una variazione porta da h a k. Una trasformazione t porta
un vecchio piano a un piano proponibile nella nuova situazione.
Per riusare una soluzione basta

    per ogni p,    V(h,p) implica V(k,t(p)).

Un allungamento dell'orario può ammettere t identica. Una rinomina
coerente degli sportelli richiede di aggiornare le indicazioni. Un
trasferimento di sede potrebbe richiedere un tragitto diverso.

Se in ciascuna storia esiste un solo piano valido, questa implicazione
costringe il secondo a essere il trasformato del primo. Ritroviamo la
legge del ventiquattresimo testo dove ne avevamo bisogno. Con più
soluzioni, imporre che parrot0 scelga proprio la vecchia aggiungerebbe
un impegno da giustificare.

Un altro equivoco riguarda i giudizi negativi. Se dopo l'estensione
dell'orario è ancora impossibile passare, lo era anche prima, sotto
le stesse ipotesi. Dall'impossibilità precedente si ricava ben poco
sulla nuova. La direzione in cui si può riusare una risposta dipende
anche da quale risposta avevamo dato.

## 2. Risalire da come si controlla un piano

Supponiamo che parrot0 sappia controllare un piano proposto da un'altra
persona. Per ogni eventualità che il piano deve coprire può ricavare
l'ora di arrivo a, la durata d del ritiro e l'ora di chiusura c.
Uno dei controlli, se la biblioteca permette di finire alla chiusura, è

    a + d ≤ c.

Conserviamo il piano concreto. Se arrivo e durata restano fermi e c
aumenta, quel controllo continua a riuscire ogni volta che riusciva.
Non serve conoscere a né d. Lo stesso vale se a + d cresce al più
quanto c. Questa seconda condizione potrebbe salvare anche un piano
che sposta l'arrivo.

Da dove viene la legge? Dalla composizione di tre conoscenze che
possono essere state apprese in occasioni indipendenti.

- La biblioteca chiede di avere finito entro la chiusura.
- Arrivo e durata determinano l'ora a cui si finisce.
- Se due quantità ordinate aumentano e quella maggiore cresce almeno
  quanto la minore, l'ordine si conserva.

La terza si riusa per una consegna o un limite di spesa. La prima
potrebbe essere corretta domani con «basta essere in fila alla
chiusura». Cambierebbero il controllo e le variazioni ammesse. Un
aumento della durata dopo essersi messi in fila potrebbe perdere
ogni importanza per quel requisito.

Abbiamo così una sorgente di variazioni candidate. Si legge la prova
richiesta dal controllo e si cerca, per ciascun passaggio, che cosa
preserva il suo esito. Possono emergere variazioni coordinate di più
grandezze. Variare una cosa per volta avrebbe potuto farci scartare
sia un arrivo più tardo sia una durata maggiore, entrambi ammissibili
con il nuovo orario.

Rimangono tre obblighi.

1. **Possibilità della variazione.** Se la sede chiude più tardi,
   rimane aperto anche il banco di ritiro? È una domanda sul mondo.
2. **Identità del piano.** «Alle 17» e «dieci minuti prima che chiuda»
   richiedono trasformazioni diverse anche quando oggi prescrivono
   la stessa azione.
3. **Copertura del compito.** Il piano può superare il controllo sulla
   chiusura e far perdere l'autobus. Si può trasportare quel controllo
   e dover riaprire il giudizio complessivo.

Fin qui conoscevamo la parte di V che stavamo usando. Nel dialogo
spesso la conosce meglio l'altro. Quanto si può imparare quando
l'interlocutore sa dire che una variazione gli va bene, ma tace la
regola generale con cui giudica?

## 3. Imparare una conseguenza senza sapere se la premessa vale

«Se ho già accettato di fare un certo tratto a piedi, per me va bene
anche camminare meno, a parità di tutto il resto.»

Questo dice qualcosa che «posso camminare per dieci minuti» lascia
aperto. E lascia aperto se la persona sia disposta a camminare per
dieci minuti. Perfino due persone che accettano distanze massime
molto diverse potrebbero darci la stessa lezione.

Fissiamo persona, scopo e circostanze. Chiamiamo X un insieme finito
di esiti descritti per ciò che importa al compito. Nel nostro esempio
un esito riporta i minuti di cammino e il margine che rimane dopo il
ritiro. Tutti gli altri requisiti sono, per ipotesi, già soddisfatti.
Più avanti torneremo sul rischio di avere dimenticato una dimensione.

Il criterio della persona è un sottoinsieme U di X, gli esiti che
accetterebbe. Parrot0 può ignorare quale sia U. Assumiamo che la
persona giudichi allo stesso modo uno stesso esito prima e dopo la
variazione. Se nel frattempo è cambiato il suo impegno successivo,
anche il valore di dieci minuti di margine potrebbe essere cambiato.
Il [testo sull'origine del compito](2026-12-13-origine-del-compito.md)
spiega perché persino un suggerimento può richiedere di riesaminare
questa ipotesi.

Considerando le eventualità ammesse, a ogni piano p associamo un
insieme non vuoto di esiti E(p). Per ora la richiesta è una garanzia.

    Il piano p va bene per U quando E(p) ⊆ U.

Chi chiede di tentare nonostante il rischio o di massimizzare una
probabilità ha posto un altro compito. Se in una delle eventualità
il banco è irraggiungibile, occorre rappresentare anche quel fallimento.
Togliere il ramo perché manca un orario di arrivo falserebbe la garanzia.

Possiamo ricevere lezioni di tre forme.

| Lezione | Vincolo su U |
|---|---|
| «Questi esiti mi vanno tutti bene» | Tutti gli elementi di A appartengono a U |
| «Se mi vanno bene tutti gli esiti in A, allora mi va bene anche b» | Se A è contenuto in U, anche b appartiene a U |
| «Con questi esiti possibili, il piano non mi garantisce ciò che chiedo» | Almeno un elemento di A è fuori da U |

La terza lezione non dice quale esito sia inaccettabile. Occorre anche
che il rifiuto riguardi davvero la garanzia, a parità di scopo e con
gli esiti intesi come li intende la persona.

La forma intermedia è particolarmente fertile. Può essere valida
senza che parrot0 abbia mai osservato un singolo esito accettato.
Anche «se il piano di prima andava bene, quello nuovo va bene»
si esprime così, usando E del vecchio piano come premessa e una
conseguenza per ciascun esito del nuovo.

## 4. Quanto si può dedurre da quelle lezioni

Prendiamo un vecchio piano p. Facciamo la supposizione locale che
andasse bene e vediamo che cosa ci obbligherebbe ad accettare.

1. Riuniamo gli esiti esplicitamente accettati ed E(p).
2. Ogni volta che sono presenti tutte le premesse di una conseguenza,
   aggiungiamo il suo esito. Ripetiamo fino a quando nulla cambia.
3. Se a questo punto è interamente presente un insieme vietato dalla
   terza forma di lezione, la supposizione è incompatibile con le lezioni.

Chiamiamo C(p) l'insieme ottenuto. Al più |X| aggiunte effettive bastano
per arrivare alla stabilità. Se le lezioni erano già incompatibili
prima di supporre p, il conflitto riguarda prima di tutto le lezioni.

**Proposizione.** Se il controllo del punto 3 passa, C(p) è il minimo
criterio, per inclusione, compatibile con le lezioni e con l'accettazione
di p. Per sapere se ogni tale criterio accetterebbe anche q basta
controllare se E(q) è contenuto in C(p).

**Dimostrazione.** Qualunque criterio compatibile deve contenere ciò
da cui siamo partiti. Ogni aggiunta gli è imposta da una conseguenza.
Quindi deve contenere anche C(p). Viceversa C(p) soddisfa i fatti
iniziali, tutte le conseguenze per stabilità e tutti i divieti per il
controllo finale. È esso stesso uno dei criteri possibili. Se un esito
di q rimane fuori, C(p) ci offre un criterio concreto che accetta p
e rifiuta la garanzia di q. □

Due cautele. C(p) descrive il minimo che siamo autorizzati a inferire
sotto una supposizione. La persona potrebbe accettare molto di più.
E se il vecchio piano è incompatibile con le lezioni, l'implicazione
formale ha premessa impossibile. Da quella via non abbiamo ottenuto
un piano da proporre.

### 4.1 Due variazioni che si somigliano

Supponiamo di avere appreso che, per questo ritiro, camminare meno
e avere più margine sono entrambi accettabili a parità del resto.
Scriviamo ogni esito come coppia (cammino, margine), in minuti.

| Piano | Primo esito possibile | Secondo esito possibile |
|---|---|---|
| p, vecchio | (4, 10) | (9, 20) |
| q, nuovo | (3, 12) | (8, 25) |
| r, alternativo | (3, 12) | (6, 16) |

Se p andava bene, q va bene. Il primo esito di p sostiene il primo
di q, il secondo sostiene il secondo. Non abbiamo dovuto stimare se
nove minuti di cammino siano tanti.

Per r potrebbe venire naturale prendere i nove minuti di cammino
accettati in una circostanza e i dieci minuti di margine accettati
nell'altra. Così (6, 16) sembrerebbe ampiamente coperto. Si è però
introdotta di nascosto l'indipendenza dei due requisiti. La persona
potrebbe voler riposare dopo un tragitto lungo.

Ecco un criterio compatibile con entrambe le lezioni che separa p e r.

    Accetto se cammino al più 4 minuti e me ne restano almeno 10,
    oppure se cammino al più 9 minuti e me ne restano almeno 20.

È proprio la chiusura dei due esiti di p nel dominio considerato.
La parte rimasta scoperta suggerisce una domanda molto circoscritta.

> Se cammini per sei minuti e dopo il ritiro te ne restano sedici,
> ti va bene?

«Con almeno un quarto d'ora di margine posso camminare fino a sette
minuti» autorizza r e può coprire altri piani futuri. Da una domanda
locale può arrivare una lezione più generale. Se era già disponibile
q e bastava dare un piano, potrebbe essere superfluo porre la domanda.

### 4.2 Da quale lato bisogna coprire le alternative

Quando le sole lezioni sono confronti fra singoli esiti, scriviamo
x ≤ y se accettare x obbliga ad accettare y, includendo i confronti
derivati per transitività e l'identità. In assenza di altri vincoli
il controllo del §4 si riduce a

    Per ogni esito nuovo y esiste un esito vecchio x con x ≤ y.

Se il vecchio piano garantiva la riuscita, ogni rischio nuovo va
coperto. Si possono perdere possibilità favorevoli senza intaccare
la garanzia.

Se invece la domanda è «rimane almeno una possibilità di riuscire?»,
il criterio esatto per trasferire un sì, con le stesse lezioni, è

    Per ogni esito vecchio x esiste un esito nuovo y con x ≤ y.

Infatti x avrebbe potuto essere l'unica ragione del sì fra esiti
incomparabili. Più precisamente, se per un x il controllo fallisce,
il criterio che accetta esattamente gli esiti sopra x permette una
riuscita prima e nessuna dopo. Se il controllo riesce, qualunque x
accettato prima ha un seguito accettato anche dopo.

**La stessa aggiunta di un esito possibile conserva sempre la possibilità
e può distruggere la garanzia.** La direzione del confronto viene dalla
forma dell'impegno. Un elenco di trasformazioni buone per la biblioteca
perderebbe questa differenza.

## 5. Quando si può indicare un piano comune

Torniamo alla garanzia. È cambiata la situazione e abbiamo a
disposizione diversi piani nuovi. Supponiamo di avere accertato che,
qualunque sia il criterio della persona compatibile con le lezioni e
col vecchio piano, ci sia ancora un piano che va bene.

In generale il piano potrebbe dipendere dal criterio che ci sfugge.
Eppure con le lezioni del §3 possiamo fare un passo ulteriore.

**Risultato.** Se il vecchio piano p è compatibile con le lezioni e
per ogni criterio possibile che accetta p esiste un piano nuovo
accettabile, esiste un piano nuovo che va bene per tutti quei criteri.

**Dimostrazione.** Anche C(p) è un criterio possibile. Prendiamo un
piano nuovo q che va bene per C(p). Tutti i suoi esiti appartengono
a C(p), quindi a ciascun criterio possibile che accetta p. Lo stesso
q va bene per tutti. □

Per trovarlo si possono cercare piani che tengano tutti gli esiti
entro C(p). Potrebbe essere difficile costruirne uno. Il guadagno
è che ora basta cercare rispetto a un criterio preciso ricavato dalle
lezioni, per quanto numerosi siano quelli che ignoriamo.

La conseguenza per il [testo sulla composizione](2026-12-13-formazione-della-composizione.md)
è diretta. Ammettiamo persino di conoscere soltanto la legge «se prima
c'era una soluzione, dopo ce n'è ancora una», valida per tutti i criteri
compatibili. Per ogni vecchio piano p ancora possibile, prendiamo
C(p). Prima una soluzione c'era, proprio p. Quindi troviamo un q per
C(p) e possiamo porre t(p) uguale a q. Ripetendo la costruzione
otteniamo una trasformazione dei piani senza conoscere il criterio
effettivo della persona.

Qui t può dipendere dal piano di partenza e dalle due situazioni.
Se parrot0 ignora anche quale fosse il vecchio piano, per applicare t
potrebbe doverlo chiedere. E se si cerca una regola breve per tutti i
futuri cambi d'orario, la costruzione caso per caso lascia ancora da
scoprire quella regola.

### 5.1 Il punto esatto in cui si perde la possibilità di scegliere

Consideriamo ora qualunque famiglia di criteri ammessi dalle lezioni.
Chiamiamo K la parte non vuota di questa famiglia che accetta p.
Indichiamo con I l'intersezione di tutti i membri di K.

    I = gli esiti che ogni criterio ancora possibile accetta.

Un piano è garantito per tutti se e solo se i suoi esiti sono contenuti
in I. Resta da capire quando la sola esistenza di un piano per ciascun
criterio garantisca di trovarne uno per I.

**Proposizione.** Per un p fissato, il passaggio vale per ogni offerta
di piani nuovi se e solo se I appartiene a K. Per la necessità
permettiamo come piani astratti tutti gli insiemi non vuoti di esiti.

**Dimostrazione.** Se I appartiene a K, ripetiamo la prova precedente.
Altrimenti offriamo, per ciascun U in K, un piano il cui insieme di
esiti è proprio U. È non vuoto perché contiene E(p). Ognuno trova il
proprio piano accettabile. Nessuno di questi piani sta dentro I, perché
ogni U contiene I e nessuno è uguale a I. □

Se il mondo permette solo certi piani, l'offerta usata nella prova
potrebbe essere irrealizzabile. L'appartenenza di I a K rimane
sufficiente. Per una specifica offerta basta controllare se qualche
piano realmente accessibile ha tutti gli esiti in I.

Quale proprietà delle lezioni produce questo effetto? Un fatto
positivo comune resta nell'intersezione. Se vi cade tutta la premessa
di una conseguenza, anche la conclusione deve trovarsi in ciascun
criterio. E un insieme vietato che fosse contenuto nell'intersezione
sarebbe contenuto in ogni criterio, cosa impossibile. Le lezioni del
§3 sopravvivono quindi all'intersezione. Nel loro caso I coincide
con C(p).

Possiamo precisare anche quanto di questa proprietà serva. Per tutti
i vecchi piani **non vuoti** e tutte le offerte astratte basta ed è
necessario che l'intersezione di due criteri sia ancora ammessa ogni
volta che è non vuota. Infatti le intersezioni fra criteri che accettano
p conservano sempre E(p). Si può procedere a due a due, dato che X è
finito. Viceversa, se due criteri hanno intersezione non vuota J, usiamo
J come esiti del vecchio piano. L'intersezione di tutti i criteri che
accettano quel piano è esattamente J. La proposizione obbliga dunque
ad ammettere J.

### 5.2 Una lezione minuscola che cambia il risultato

Il vecchio piano portava al banco centrale. Per domani rimangono il
banco della stazione e quello del mercato. Ciascuno dà un esito certo.

> «Il centrale mi andava bene. Fra gli altri due ce n'è almeno uno
> che mi va bene, devo controllare quale.»

Un criterio ammette centrale e stazione, un altro centrale e mercato,
un terzo tutti e tre. La loro intersezione contiene soltanto il centrale.
La frase esclude precisamente quel criterio. Chi parla ci ha garantito
che esiste una soluzione e ci ha lasciato senza un banco da indicare
con sicurezza.

Convertire quella frase in due conferme separate porterebbe parrot0 a
scegliere senza motivo. Conservarla intera suggerisce invece un
chiarimento breve. «Ti va bene quello della stazione?» Con un sì si
può proporre la stazione. Con un no si può proporre il mercato, finché
rimane in vigore la lezione di partenza. Se la persona non sa ancora
rispondere, la scelta resta aperta.

Il [ventesimo testo](2026-12-13-pertinenza-e-scelta.md) studiava quando
una domanda scioglie un ostacolo. Qui possiamo vedere esattamente che
cosa ha aggiunto la lezione. Prima era possibile che entrambi i banchi
fossero inadatti. Ora possiamo escluderlo. Per decidere *quale*
indicare manca ancora un'informazione.

## 6. Controllo finito

Ho enumerato le famiglie di criteri su tre esiti. Ogni criterio è uno
degli otto sottoinsiemi dei tre esiti. Ci sono 255 famiglie non vuote.
Come piani astratti ho preso i sette insiemi di esiti non vuoti e come
offerte i 127 insiemi non vuoti di quei piani.

Per ciascuna famiglia e ciascun vecchio piano ho conservato i criteri
che lo accettano. Se ne rimaneva almeno uno, per ogni offerta ho
confrontato direttamente le due domande.

    Per ogni criterio rimasto esiste un piano accettato?
    Esiste un piano accettato da ogni criterio rimasto?

| Controllo | Risultato |
|---|---:|
| Confronti fra le due domande | 180.848 |
| Sì alla prima domanda e no alla seconda | 3.456 |
| Famiglie chiuse rispetto a tutte le intersezioni fra due membri | 121 |
| Famiglie chiuse rispetto alle intersezioni non vuote fra due membri | 179 |
| Famiglie in cui il passaggio riesce per ogni vecchio piano compatibile e ogni offerta | 179 |

Ho verificato la coincidenza delle ultime due classi famiglia per
famiglia e, per ogni vecchio piano compatibile, l'equivalenza con
l'appartenenza di I a K. I conteggi controllano l'argomento matematico.
Non misurano il comportamento di parrot0 in conversazione.

## 7. Come imparare le condizioni di una variazione

La difficoltà principale rimane a monte del calcolo. Chi ha deciso
che si potesse conservare il piano quando la biblioteca chiude più
tardi? Il §2 ricavava una ragione dall'ora di fine. Il §3 consentiva
una lezione diretta. Una terza possibilità è rileggere gli episodi
in cui un trasferimento atteso si è rotto.

Immaginiamo di trovare in memoria due casi. Nel primo il prolungamento
ha lasciato valido il ritiro. Nel secondo la biblioteca ha esteso
l'apertura della sala di lettura e anticipato la chiusura del banco
prestiti. Il lettore è arrivato davanti a un banco chiuso.

È facile aggiungere un'eccezione per quella sede. Il fallimento offre
un'informazione più precisa se sappiamo ricostruire **quale passaggio
della vecchia giustificazione si è perso**.

| Domanda sulla vecchia prova | Che cosa si scopre nel secondo caso |
|---|---|
| Che cosa doveva poter fare la persona? | Ricevere una copia prenotata |
| Quale disponibilità richiedeva quell'atto? | Un banco abilitato alla consegna durante il ritiro |
| Di chi era l'orario aggiornato? | Della sala di lettura |
| Che cosa univa i due orari nella vecchia prova? | Una coincidenza o una regola locale ancora da controllare |

Se parrot0 conosce il legame fra atto e servizio, può ora formulare
una condizione più mirata. Per conservare quella parte del piano deve
continuare a essere disponibile **il servizio richiesto, nel tratto
di tempo in cui viene usato**. Un orario complessivamente più lungo
può perfino contenere una nuova pausa proprio durante il ritiro.

La revisione raggiunge la IR. Prima il posto «chiusura» poteva essere
occupato da una sola ora associata all'edificio. Ora occorre poter
legare intervalli diversi a servizi diversi, riconoscere a quale
servizio si riferisce un avviso e conservare da dove veniva l'eventuale
identificazione fra i due. Le prove precedenti che avevano usato
un orario dell'edificio come orario del servizio meritano una rilettura.

### 7.1 Quanto insegna davvero un fallimento

Supponiamo che l'episodio abbia lasciato soltanto «non ho potuto
ritirarlo». La copia avrebbe potuto mancare, l'autobus arrivare tardi,
la prenotazione scadere. Se il vecchio piano prevedeva più eventualità,
un singolo esito sfavorevole può smentire una garanzia. Resta da
stabilire se l'esito rientrasse nelle eventualità dichiarate e se
l'errore riguardasse il vecchio piano o il suo trasferimento.

Per smentire «se prima valeva, dopo vale ancora» occorre un sostegno
per entrambi i lati, compreso che prima valesse. Il racconto di un
successo passato certifica al più quella riuscita. Il vecchio piano
poteva essere rischioso già allora. Questo è un motivo per conservare
separatamente la previsione, le sue ipotesi e l'esito osservato.

Una volta documentato un vero controesempio, possiamo formulare una
richiesta precisa alla memoria. Supponiamo di cercare una condizione
costituita da requisiti che devono valere tutti. Vogliamo che ammetta
alcuni trasferimenti giustificati e che escluda i controesempi noti.

Prendiamo i requisiti comuni a tutti i casi che vogliamo conservare.
Per ogni controesempio cerchiamo quali di questi requisiti vi cadono.
Con dati completi e un repertorio finito, una congiunzione adatta
esiste esattamente quando **in ogni controesempio cade almeno uno dei
requisiti comuni**. Nessun altro requisito potrebbe entrare nella
congiunzione senza perdere un caso da conservare. Se la condizione
vale, prenderli tutti basta. Per ottenere una congiunzione minima
per inclusione si possono togliere quelli la cui rimozione lascia
ancora esclusi tutti i controesempi.

Più congiunzioni possono riuscire. «È la sede centrale» e «il banco
segue l'orario generale» potrebbero spiegare altrettanto bene le
osservazioni. La seconda ha una relazione con la prova del §2 che
la prima, da sola, lascia da trovare. Un caso in cui la centrale
separi i due orari potrebbe distinguerle. Se quella separazione è
vietata da una regola effettiva della centrale, anche la sede può
essere un motivo valido, con la sua dipendenza dalla regola.

Se nessuna congiunzione riesce, il caso rimasto indistinto indica
dove cercare un'altra proprietà o una forma diversa di condizione.
Con informazioni parziali, ignorare se il banco fosse aperto lascia
quel controllo in sospeso. Trattarlo come chiuso produrrebbe una
separazione inventata.

La selezione sugli episodi propone una legge. A estenderne la portata
può contribuire una prova che ne spiega il funzionamento, una conferma
esplicita o un'altra osservazione. Ogni sostegno conserva i suoi limiti.

## 8. La stessa lezione dentro parrot0

Consideriamo una variazione della conoscenza viva. Ieri parrot0
conosceva una derivazione di una conclusione. Oggi ha acquisito una
seconda via. Quale dei giudizi di ieri può conservare?

| Giudizio di ieri | Che cosa occorre verificare oggi |
|---|---|
| «Esiste una prova dalle premesse del turno» | Che la vecchia prova rimanga valida, oppure trovarne un'altra ammessa |
| «Ogni prova usa questa fonte» | Che anche le vie nuove debbano passare per la fonte |
| «Ritirando questa fonte non saprei più concludere» | Che nella situazione successiva al ritiro manchi ancora ogni via alternativa |
| «Ho usato questa fonte nel turno di ieri» | La traccia storica di quel turno |

Il primo e il secondo giudizio hanno proprio i versi diversi del §4.2.
Il terzo richiede un controllo in più. Il ritiro potrebbe rendere
applicabile una regola che dipendeva dall'assenza di un sostegno.
Passare in rassegna le sole prove riuscite prima del ritiro perderebbe
quella possibilità. È il problema delle riserve del
[circuito cognitivo](2026-11-16-definire-e-isolare-un-circuito.md).

La domanda sulla biblioteca e la domanda sulla dipendenza da una fonte
si incontrano in un punto preciso. In entrambi i casi conta se per
mantenere il giudizio basti salvare una via, occorra coprirle tutte
o si debba ricostruire quali vie esisterebbero dopo una variazione.
Questa distinzione può guidare anche la decisione su quali vecchi
giudizi rimettere in esame dopo una lezione.

In parrot0 ci sono appigli concreti.

- Le [decisioni](../../kb/core/decisions.p0) dichiarano in KB la
  monotonia della somma e la usano per risalire ai limiti sulle parti.
- Le [situazioni](../../kb/core/situation.p0) separano le precondizioni
  dagli effetti e descrivono lo stato dopo una sequenza di azioni.
  L'[isolamento](../../kb/core/isolation.p0) legge una legge d'effetto
  per trovare una mossa che potrebbe distinguere le ipotesi.
- Le [derivazioni](../../kb/core/derivation.p0) espongono anche dipendenze
  da assenze e aggregazioni. Gli [episodi](../../kb/core/episodes.p0)
  conservano candidati, aspettativa ed esito del verdetto.

La proposta è che una prova possa insegnare anche **a quali cambiamenti
saprebbe resistere**. Per usarla occorre conservare il giudizio completo
che quella prova autorizzava. Ridurre i primi tre giudizi della tabella
a «fonte pertinente» cancellerebbe la differenza che serve alla revisione.

Una lezione al terzo piano degli
[schemi di formazione](2026-11-15-schemi-di-formazione.md) potrebbe
suonare così.

> Quando una modifica manda a monte un piano che credevi ancora valido,
> torna alla condizione sulla quale contavi. Controlla se l'avviso
> riguardava proprio chi doveva garantirla e per tutto il tempo necessario.

La lezione potrebbe trasferirsi dall'orario di una biblioteca a quello
della biglietteria di una stazione che resta aperta tutta la notte.
«Qui la biglietteria segue sempre l'orario della stazione» darebbe
una ragione locale per riusare l'orario generale. Ritrattarla dovrebbe
riaprire la domanda sull'orario della biglietteria, lasciando intatti
gli orari documentati da fonti indipendenti. Ritirare invece la lezione
sul modo di esaminare gli avvisi toglierebbe un motivo per cercare quel
controllo in futuro. Le differenze già accertate fra servizi resterebbero
conoscenze sul mondo.

## 9. Un confine fra due lavori

Possiamo ora distinguere due modi di apprendere una variazione utile
prima di saper risolvere il problema. Un controllo conosciuto permette
di ricavare trasformazioni che lo preservano. Dove il controllo è noto
solo in parte, le lezioni sulle conseguenze fra giudizi possono bastare
per trasportare una soluzione. Il §5 determina quando la promessa che
una soluzione sopravvive autorizza a cercarne una sola per tutti i
criteri rimasti aperti.

Il punto più fragile della costruzione è rimasto nella prima riga del
§3. Abbiamo fissato gli esiti e, per ogni piano, assunto di conoscere
quelli possibili. Riprendiamo il ritardo di mezz'ora. Prolungare
l'apertura può richiedere un cambio di turno. Il cambio di turno
può sospendere il servizio. Può perfino esserci una regola per cui
il banco deve chiudere ogni volta che il personale si avvicenda.
La sola modifica dell'ora di chiusura avrebbe costruito una situazione
che in quella biblioteca non potrebbe mai esistere.

La conoscenza viva svolge qui due lavori diversi. Dice quali
conseguenze interessano al compito. Dice anche quali cose del mondo
possono essere cambiate separatamente. Una conseguenza che appare
irrilevante al primo esame può essere un passaggio necessario verso
una conseguenza decisiva.

**Come si costruisce una situazione alternativa coerente quando si sa
che cosa cambiare, ma si deve ancora scoprire che cosa cambia insieme
e che cosa si ha diritto di lasciare fermo?**

Il [ventiseiesimo testo](2026-12-13-mondi-alternativi.md) cerca le
condizioni sotto cui la storia accaduta e più alternative possono
essere spiegate da uno stesso insieme di meccanismi.

## 10. Precedenti e debiti

- Mitchell, [*Generalization as Search*](https://www.cs.cmu.edu/~tom/pubs/generalizationassearch1982.pdf),
  1982. Mantenere le ipotesi compatibili con gli esempi permette di
  ragionare prima di averne scelta una. Qui interessa anche quali
  conclusioni operative siano comuni a tutte le ipotesi rimaste.
- Angluin, Frazier e Pitt, [*Learning Conjunctions of Horn Clauses*](https://link.springer.com/content/pdf/10.1007/BF00992675.pdf),
  1992. Le tre forme del §3 sono clausole di Horn proposizionali.
  Il loro lavoro studia l'apprendimento esatto con interrogazioni di
  appartenenza ed equivalenza. Nel dialogo qui considerato nessuno
  garantisce la disponibilità di quelle risposte.
- Le [note di Cornell sui powerdomain](https://www.cs.cornell.edu/courses/cs6110/2025sp/lectures/powerdomains.pdf)
  presentano gli ordini di Smyth e di Hoare. Sono, rispettivamente,
  i due confronti fra insiemi del §4.2. Qui il loro impiego dipende
  dall'impegno che si sta cercando di conservare.
