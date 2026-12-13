# Che cosa deve cambiare insieme

> **Statuto.** Ventiseiesimo testo della serie. Il
> [venticinquesimo](2026-12-13-variazioni-legittime.md) prendeva per
> dati gli esiti possibili di un piano. Qui proviamo a costruirli
> conservando il legame con la storia da cui si parte. I §§3–6 danno
> risultati per meccanismi deterministici parzialmente conosciuti.
> Gli esempi sono esperimenti mentali. Il controllo del §7 riguarda
> il modello matematico. L'integrazione in parrot0 è una proposta.

«Ieri alle 17:55 ho ritirato il libro al banco centrale. Se la
biblioteca fosse rimasta aperta mezz'ora in più, avrei potuto
ritirarlo lo stesso?»

L'ora del ritiro precede perfino la vecchia chiusura. Eppure ci sono
almeno due storie sensate.

Nella prima, alle 18 la responsabile si accorge che c'è ancora gente
in sala e decide di tenere aperto fino alle 18:30. Il ritiro è già
avvenuto.

Nella seconda, la direzione ha programmato l'apertura prolungata la
settimana prima. Per coprire la sera ha spostato il cambio di turno
alle 17:50. Alle 17:55 il banco centrale è chiuso per il passaggio
di consegne.

Nelle due storie abbiamo scritto lo stesso nuovo valore accanto a
«ora di chiusura». Abbiamo cambiato due eventi diversi. E dobbiamo
ancora scoprire se durante il cambio ci fosse un altro banco.

**Qual è la prima cosa che deve divergere fra la storia accaduta e
quella immaginata perché la domanda abbia il senso che le diamo?**

## 1. Tre letture della stessa mezz'ora

La [disciplina dei contesti](../../kb/core/context-scope.p0) permette
di tenere distinta una supposizione dal mondo in cui è stata fatta.
Resta da capire quali altri fatti si possano portare nella supposizione.

| Domanda | Operazione richiesta | Una differenza osservabile |
|---|---|---|
| «Ho scoperto che ieri chiudevano alle 18:30. Che turno c'era?» | Rivedere quali storie passate sono compatibili con la nuova informazione | Un turno serale può spiegare l'orario appena scoperto |
| «Se alle 18 avessero deciso di restare aperti?» | Cambiare una decisione a partire da un momento preciso | La decisione successiva non può aver disposto il cambio delle 17:50 |
| «Come avrebbero potuto restare aperti fino alle 18:30?» | Cercare azioni praticabili capaci di produrre il risultato | Prolungare un turno e convocare una seconda squadra possono costare diversamente |

La prima lettura può cambiare ciò che parrot0 crede sia accaduto alle
17:50. Nella seconda il passato fino alla decisione resta fermo per
l'ordine temporale assunto. La terza ammette di intervenire molto prima
e richiede di verificare i mezzi disponibili. Se il personale non può
restare oltre il turno, scrivere «aperto» sull'orario ipotetico
non procura la seconda squadra.

Per la domanda iniziale è già possibile una risposta che tenga conto
di due letture.

> Se avessero deciso alle 18, il tuo ritiro delle 17:55 sarebbe già
> avvenuto. Se l'apertura prolungata fosse stata programmata prima,
> bisognerebbe sapere come avrebbero coperto il cambio di turno.

L'ordine degli eventi fornisce un pezzo di risposta prima ancora di
sapere come funziona quella biblioteca.

## 2. Il minimo cambiamento può dipendere da quante cose si sanno

Supponiamo che l'apertura prolungata sia stata decisa in anticipo.
Il regolamento permette due soluzioni.

- Spostare il cambio di turno. Occorre aggiornare il turno e gli
  avvisi che ne riportano l'ora.
- Prolungare il turno corrente. Occorrono il consenso dell'addetto e
  l'autorizzazione della responsabile.

Per semplicità contiamo le differenze, oltre alla nuova ora di chiusura,
rispetto a un giorno ordinario. Nella prima soluzione cambia un turno.
Nella seconda cambiano due autorizzazioni. Se la memoria di parrot0
conserva anche dieci avvisi generati automaticamente dal turno, il
conto diventa undici contro due. La soluzione che sembrava più vicina
è cambiata solo perché abbiamo imparato a leggere le copie dell'avviso.

Una copia può avere conseguenze proprie. Una persona può leggerla e
modificare il viaggio. Qui abbiamo assunto apposta che nessuno le
legga e che siano prodotte senza decisioni ulteriori. In queste
condizioni moltiplicare le copie è un cattivo motivo per scegliere
quale storia immaginare.

Proviamo a conservare qualcosa di diverso. Il modo in cui l'avviso
viene ricavato dal turno può rimanere identico **proprio mentre
cambia ciò che l'avviso dice**. La regola che assegna l'addetto
potrebbe continuare a valere e produrre un nome diverso. Un altro
fatto potrebbe rimanere vero per una ragione completamente nuova.

Questa distinzione raggiunge la memoria profonda. Sapere che ieri
un banco era aperto è utile. Sapere per quali condizioni si fosse
aperto permette di chiedersi che cosa resterebbe vero se una di
quelle condizioni cambiasse. Il caso interessante è quando di quel
meccanismo abbiamo visto appena qualche applicazione.

## 3. Immaginare con una legge che si conosce solo in parte

Prendiamo una porzione finita della situazione. Le grandezze hanno
valori in domini finiti non vuoti. Le disponiamo in un ordine tale
che ogni grandezza prodotta dipenda soltanto da grandezze precedenti.
Un orario deciso oggi può dipendere dall'affluenza di ieri e produrre
l'affluenza di domani. Gli indici di tempo possono sciogliere un ciclo
apparente. I cicli che rimangono sono fuori da questo modello.

Fissiamo tre specie di informazioni.

1. **Sfondo dell'episodio.** I dati iniziali che la domanda lascia
   fermi. Un dato può essere ignoto a parrot0 e tuttavia dover avere
   lo stesso valore nelle alternative dello stesso episodio.
2. **Meccanismi.** Per ciascuna grandezza prodotta sappiamo quali
   ingressi ne determinano il valore. La funzione può essere nota
   per intero, per alcune combinazioni soltanto o per niente.
3. **Interventi.** Indichiamo dove, in una storia, una decisione
   esterna impone un valore al posto di quello che darebbe il
   meccanismo ordinario. Gli usi successivi ricevono il valore imposto.

Che un elenco di ingressi sia sufficiente è già un'ipotesi forte.
Lo è anche che lo stesso meccanismo rimanga in vigore fra le storie
confrontate. Una nuova disposizione della direzione potrebbe cambiare
la regola con cui si organizzano i turni. Bisognerà allora distinguere
le versioni della regola o includere la disposizione fra i suoi ingressi.

### 3.1 La domanda che si può fare a una singola riga

Chiamiamo E la decisione anticipata di estendere l'orario, V la
disponibilità di una squadra di rinforzo e R la decisione di anticipare
il cambio di turno. Per l'esempio assumiamo che R dipenda da E e V.
Zero significa no, uno significa sì. Abbiamo ricostruito due episodi
in cui ha operato la stessa regola.

| E | V | R |
|---|---|---|
| 0 | 0 | 0 |
| 1 | 1 | 1 |

Due spiegazioni restano possibili. Il cambio potrebbe seguire sempre
l'estensione di orario. Oppure potrebbe seguire la disponibilità della
seconda squadra, che ha coinciso finora con l'estensione. Nella prima
spiegazione R = E, nella seconda R = V.

Ieri valeva la prima riga. Supponiamo di cambiare E lasciando ferma V.
Le due spiegazioni danno ora risposte opposte. Altri mille episodi
nelle sole due righe originarie lascerebbero intatta la differenza.
La domanda utile alla memoria è precisa.

> È mai stata programmata un'apertura prolungata senza una seconda
> squadra disponibile? Come hanno organizzato il cambio in quel caso?

Un episodio con E = 1 e V = 0 potrebbe rispondere, purché il cambio
sia stato deciso secondo la regola di cui ci stiamo occupando. Se
quel giorno un commissario ha imposto R per un'esigenza straordinaria,
il verbale ci dice che cosa è successo. Il valore imposto non ci
autorizza a completare con quel valore la tabella della regola ordinaria.
Può invece insegnarci che cosa succede al banco quando R viene imposto.

Parrot0 può quindi usare **lo stesso episodio per imparare un passaggio
e sospendere il giudizio su quello immediatamente precedente**.

### 3.2 Il criterio di coerenza congiunta

Immaginiamo di avere davanti la storia effettiva e più alternative
complete, eventualmente ricostruite per ipotesi. Vogliamo sapere se
possono essere prodotte tutte da una stessa scelta dei meccanismi
ignoti. Per ogni meccanismo raccogliamo in una tabella le coppie

    (valori degli ingressi, valore prodotto)

provenienti dalle lezioni già ammesse e da ogni impiego nelle storie
considerate. Escludiamo gli impieghi in cui il risultato era imposto
dall'esterno. Includiamo sempre nelle righe successive i dati che
quelle operazioni hanno effettivamente ricevuto.

**Proposizione.** Controllati lo sfondo comune, i valori imposti e i
meccanismi già noti, le storie sono congiuntamente possibili se e solo
se nessuna tabella assegna due uscite diverse agli stessi ingressi.
Qui ammettiamo ogni completamento deterministico delle tabelle, senza
ulteriori vincoli fra meccanismi distinti.

**Necessità.** La stessa funzione sugli stessi argomenti dà lo stesso
valore.

**Sufficienza.** Per ciascuna tabella conserviamo i valori registrati
e assegniamo un valore qualsiasi del dominio agli ingressi mai usati.
Otteniamo una funzione totale. Usiamo quella stessa funzione in tutte
le storie. Procedendo nell'ordine delle dipendenze, ogni ingresso è
già quello previsto dalla storia. Un intervento fornisce il valore
imposto, ogni altro passo trova la propria riga nella tabella. Per
induzione riproduciamo esattamente tutte le storie. □

Se nei documenti mancano alcuni valori, il criterio si applica ai
possibili completamenti dei documenti. Le celle ignote che si
riferiscono allo stesso oggetto nello stesso episodio devono ricevere
un valore comune. Trovare un completamento può costare molto. Il
risultato evita di dover inventare anche il comportamento del mondo
nei casi che nessuna delle storie incontra.

## 4. Che cosa abbiamo diritto di lasciare fermo

Ora confrontiamo la storia effettiva con una variazione. Assumiamo
che esista almeno una ricostruzione congiunta. Per ogni grandezza
possiamo chiedere separatamente se esista una ricostruzione in cui
conserva il valore e se ne esista una in cui lo cambia.

| Stesso valore possibile | Valore diverso possibile | Giudizio |
|---|---|---|
| Sì | No | Deve restare uguale |
| No | Sì | Deve cambiare |
| Sì | Sì | La conoscenza attuale lascia aperte le due possibilità |

Due no chiedono di riesaminare la compatibilità delle ipotesi o la
completezza della ricerca. Una ricerca interrotta non giustifica
nessuna delle esclusioni della tabella.

La prima riga si ottiene talvolta molto a buon mercato. Se una
grandezza conserva il proprio meccanismo e tutti i suoi ingressi,
conserva il valore anche quando la funzione ci è del tutto ignota.
Per induzione, un cambiamento può propagarsi solo attraverso una
catena di dipendenze a partire da un punto variato. Quando i due
calcoli tornano allo stesso valore, quel ramo cessa di portare
una differenza ai passi successivi. Altri rami possono ancora farlo.

Occorre poter giustificare la completezza degli ingressi rilevanti
prima di concludere che nessun cammino arriva a un certo fatto.
Nella KB aperta, avere trovato una sola ragione per cui il banco apre
lascia impregiudicata l'esistenza di una seconda.

Un vantaggio meno evidente riguarda le domande sul cambiamento stesso.
Supponiamo che, a parità di turno, l'assegnazione della chiave dipenda
soltanto dal responsabile presente. Ignoriamo a chi l'abbia data.
Se sappiamo che il responsabile e il turno rimangono gli stessi e
che l'assegnazione segue la stessa regola deterministica, possiamo
rispondere «la chiave rimarrebbe alla stessa persona» senza sapere
rispondere a «chi ha la chiave?».

**L'identità fra due valori può essere una conoscenza più accessibile
dei valori stessi.** Se la IR sostituisce entrambi con due vuoti
indipendenti, perde la conclusione. Se dà lo stesso nome a tutti i
vuoti, inventa identità anche fra cose che non hanno alcun rapporto.
L'identità qui si guadagna dalla dipendenza condivisa.

## 5. Quando la memoria può rispondere anche per una riga mai vista

Riprendiamo E, V e R del §3.1. Supponiamo di apprendere una cosa
sulla direzione della biblioteca.

> A parità di orario, se avrebbero anticipato il cambio anche senza
> rinforzi, lo anticiperebbero pure avendo una squadra disponibile.

Questa lezione vieta una combinazione senza dire come si comporti la
direzione in nessuno dei due casi preso da solo. A orario esteso,
le risposte alle due domande «senza rinforzo?» e «con rinforzo?»
potrebbero essere, in quest'ordine,

    (no, no)    (no, sì)    (sì, sì).

La coppia (sì, no) è esclusa già dalla lezione. Se usiamo anche la
seconda riga osservata nel §3.1, cade (no, no). Una nuova testimonianza
secondo cui il cambio si anticipa anche senza rinforzo risolverebbe
entrambe le domande da sola. Se la prima testimonianza venisse poi
ritirata, la conclusione sul caso con rinforzo conserverebbe una
ragione per restare.

### 5.1 Completare la legge solo dove serve

Restringiamoci a meccanismi con uscita zero o uno. Per ciascuno
ammettiamo confronti fra configurazioni dei suoi ingressi. Scriviamo
x ≤ y quando una risposta positiva su x obbliga a una risposta
positiva su y. Comprendiamo l'identità e la transitività. Un ingresso
su cui nulla è stato detto può richiedere uguaglianza fra le due
configurazioni. Il confronto può essere diverso per ciascun meccanismo.

È la stessa forma di lezione del
[venticinquesimo testo](2026-12-13-variazioni-legittime.md), ora
applicata al funzionamento di una parte del mondo. La domanda di
allora riguardava quali esiti la persona accettasse. Ora riguarda
quali esiti potrebbero prodursi insieme sotto una legge comune.

**Proposizione.** Il controllo del §3.2 si estende alle funzioni
monotone sostituendo il conflitto fra due uscite sugli stessi ingressi
con il seguente conflitto più generale.

    Una riga x dà 1, una riga y dà 0 e x ≤ y.

**Dimostrazione.** Una funzione monotona esclude il conflitto.
Viceversa, per ogni ingresso z, anche mai visto, costruiamo due leggi.

    L(z) = 1 se esiste una riga positiva x con x ≤ z, altrimenti 0.
    U(z) = 0 se esiste una riga negativa y con z ≤ y, altrimenti 1.

Entrambe sono monotone. In assenza di conflitti entrambe rispettano
ogni riga registrata. Qualunque completamento monotono f deve
soddisfare L(z) ≤ f(z) ≤ U(z). Possiamo dunque usare L per ciascuna
tabella e concludere come al §3.2. Usando U si ottiene un altro
completamento, eventualmente coincidente col primo. □

Se L e U concordano su z, il risultato è obbligato. Se divergono,
ciascun valore è possibile. Le scelte per z diversi restano legate
fra loro. Scegliere liberamente un valore in ogni intervallo potrebbe
reintrodurre la coppia vietata all'inizio del paragrafo.

### 5.2 Quando bastano due valutazioni per tutta la catena

Prendiamo ora una rete di grandezze binarie. Ogni ingresso di ciascun
meccanismo contribuisce in senso crescente o neutro, nell'ordine
ordinario 0 ≤ 1. I dati di memoria sono righe locali già determinate
e compatibili. Possiamo scegliere i completamenti di meccanismi
distinti indipendentemente. Fissiamo lo sfondo e gli interventi da
valutare.

Eseguiamo l'intera rete con le sole leggi inferiori L. Eseguiamola
poi con le sole leggi superiori U. **Per ciascuna grandezza i due
valori trovati sono il minimo e il massimo esatti** su tutti i
completamenti ammessi.

Infatti al primo passo gli ingressi sono fissi. A ogni passo
successivo, per induzione, la configurazione inferiore a è minore
o uguale alla configurazione effettiva b, a sua volta minore o uguale
a quella superiore c. Per il meccanismo in esame vale

    L(a) ≤ L(b) ≤ f(b) ≤ U(b) ≤ U(c).

I valori imposti da intervento coincidono nelle due valutazioni.
Entrambi gli estremi sono raggiunti perché le scelte di tutte le L
e di tutte le U sono esse stesse modelli ammessi.

Il risultato vale anche per una domanda finale monotona sulle grandezze
così ottenute, per esempio «rimane aperto almeno un banco?». Per sapere
se *lo stesso* banco resti aperto in due storie serve attenzione.
L'uguaglianza di due valori è una domanda che può passare da vera a
falsa e tornare vera mentre gli argomenti aumentano. Per quella rimane
disponibile il controllo congiunto del §5.1.

Se le osservazioni riguardano solo il risultato finale e lasciano
ignoti i passaggi intermedi, potrebbero vincolare insieme due tabelle.
In quel caso prendere il minimo di ciascuna separatamente potrebbe
violare proprio l'osservazione da cui siamo partiti.

## 6. Come si inventa un mondo impossibile con due fatti possibili

Supponiamo che durante il cambio anticipato il servizio si trasferisca
dal banco centrale A al banco laterale B. Per la sola ora che ci
interessa, in assenza di altri impedimenti, poniamo

    A = 1 − R       B = R.

Ignoriamo se ci sarà il cambio anticipato. A può essere chiuso. B può
essere chiuso. Entrambi chiusi è impossibile. Se in memoria resta per
ciascun banco soltanto «aperto o chiuso», la combinazione indipendente
dei due resoconti inventa sia un'interruzione sia una doppia apertura.

Questo cambia ciò che si può dire al lettore.

> Alle 17:55 il ritiro sarebbe ancora possibile. Durante il cambio
> dovresti andare al banco laterale, altrimenti a quello centrale.

La risposta presuppone che il lettore possa riconoscere il cambio
in tempo e raggiungere il banco giusto. Se il taxi deve lasciarlo
adesso davanti a uno solo dei due ingressi e i banchi sono lontani,
la presenza garantita di un banco aperto potrebbe essere insufficiente.
Ritroviamo la distinzione fra una soluzione per ciascuna situazione
e una [mossa comune](2026-12-13-pertinenza-e-scelta.md).

### 6.1 Due estremi concordi possono anche dare una falsa certezza

Rendiamo meno rigide le regole del trasferimento. Il cambio anticipato
può ostacolare l'apertura del centrale e favorire quella del laterale.
Poniamo

    R = f(E,V)       A = g(E,1 − R)       B = h(V,R).

Le tre funzioni sono monotone nei due argomenti scritti fra parentesi.
Il passaggio da R ad A contiene però un'inversione. Ieri, con E = 0
e V = 0, abbiamo osservato R = 0, A = 1, B = 0. Le righe di memoria
sono quindi

    f(0,0) = 0       g(0,1) = 1           h(0,0) = 0.

Immaginiamo E = 1, lasciando V = 0. Confrontiamo tre scelte delle
leggi compatibili con le righe. Nella terza riga della tabella, per
ciascuna funzione, x e y sono rispettivamente il primo e il secondo
argomento che le arrivano.

| Leggi usate | R | A | B | Almeno un banco aperto |
|---|---|---|---|---|
| Tutte le L | 0 | 1 | 0 | Sì |
| Tutte le U | 1 | 1 | 1 | Sì |
| f(x,y) = x, g(x,y) = y, h(x,y) = 0 | 1 | 0 | 0 | No |

Il terzo modello rispetta ogni osservazione. L'estensione dell'orario
anticipa il cambio. Il centrale chiude durante il cambio. Il
laterale resta chiuso. Basta un solo ingresso col verso opposto
perché la disuguaglianza usata al §5.2 perda un passaggio.

Possiamo localizzare la difficoltà. Separiamo le due ipotesi su R,
aggiungendo a f la riga (1,0) con il valore ipotizzato. In ciascun
ramo gli ingressi di g e h sono determinati. Nel ramo R = 0 la
vecchia riga positiva di g basta a decidere che A è aperto. Nel ramo
R = 1 le testimonianze lasciano possibile che entrambi siano chiusi.
Occorre chiedere come si copra il servizio durante il cambio.

**Ipotizzare R = 1 e imporre R = 1 fanno lavori diversi.** Quando
consideriamo che f possa dare 1, la riga impegna anche gli altri
impieghi di f. Se invece la direzione ordina eccezionalmente il
cambio, abbiamo fissato R senza apprendere quella riga. I due
ragionamenti possono dare oggi lo stesso valore per entrambi i banchi
e separarsi alla prima domanda sul giorno successivo.

## 7. Controllo finito

Ho confrontato il criterio sulle righe con l'enumerazione diretta dei
meccanismi. Ho usato due reti. Nella prima A = g(E,R), nella seconda
A = g(E,1 − R). Le altre due equazioni sono quelle del §6.1.

Una funzione monotona di due ingressi binari ha sei possibilità.
Le due costanti, le due proiezioni, la congiunzione e la disgiunzione.
Per ciascuna rete ho quindi enumerato 216 terne di funzioni.

Ho preso ciascuna delle 32 osservazioni complete di E, V, R, A e B
senza intervento. Per ognuna ho conservato solo le terne che la
riproducono. Ho poi considerato due alternative simultaneamente.
Ciascuna ammette quattro scelte dei dati E e V e tre modi di trattare
R, lasciarlo alla regola oppure imporre 0 o 1. Qui E e V sono dati
di partenza che la variazione può specificare esplicitamente.

Per ogni coppia ordinata di alternative, comprese le ripetizioni,
ho confrontato tutte le coppie di esiti (R,A,B) compatibili con i
valori imposti. Da una parte ho conservato le coppie prodotte da
almeno una stessa terna di funzioni. Dall'altra ho applicato solo il
controllo del §5.1 alle righe delle tre storie riunite.

| Verifica | Tutti i versi crescenti | Un verso invertito |
|---|---:|---:|
| Coppie di esiti esaminate, contando i contesti | 131.072 | 131.072 |
| Coppie congiuntamente possibili | 17.816 | 18.416 |
| Disaccordi fra le due costruzioni | 0 | 0 |
| Coppie in più accettando separatamente i due esiti | 8.216 | 8.836 |
| Domande «almeno un banco aperto?» in cui le sole L e U perdono una possibilità, su 384 | 0 | 12 |

Le coppie spurie dipendono anche da quali alternative si è scelto
di enumerare. I numeri non stimano quanto spesso parrot0 sbagli.
Controllano la costruzione congiunta e mostrano la perdita che può
derivare dal dimenticare l'identità della legge.

## 8. Quando il controllo fallisce, che cosa si può imparare?

Domani arrivano due verbali della stessa biblioteca. In entrambi
l'orario è stato prolungato, la seconda squadra era disponibile e
si è seguita la procedura ordinaria. Un verbale riporta il cambio
anticipato, l'altro quello alla solita ora. Nel formato attuale le
due righe sono identiche in ingresso e opposte in uscita.

Il §3.2 ha appena prodotto una richiesta alla memoria. Bisogna
ritrovare i due episodi con le parti che la vecchia lettura aveva
lasciato fuori. Una differenza utile potrebbe essere già scritta in
una frase che allora sembrava marginale.

> «Il giovedì il gruppo di lettura occupa la sala accanto al banco
> fino alle sei. Per evitare rumore ci diamo il cambio solo dopo.»

Il giorno della settimana distingue i due verbali. Anche la presenza
del gruppo può distinguerli. Una settimana in cui il gruppo abbia
spostato la riunione al venerdì può separare le due spiegazioni.
Un'indicazione su che cosa avvenga quando il gruppo annulla un
incontro può servire ancora di più. La ragione espressa nella frase
offre un primo sostegno alla seconda ipotesi.

Qui si vede anche il rischio di una soluzione sempre disponibile.
Aggiungere il numero progressivo del verbale rende ogni riga unica.
Il conflitto scompare e, con lui, l'obbligo di prevedere lo stesso
esito in due giornate diverse. Il
[ventiquattresimo testo](2026-12-13-formazione-della-composizione.md)
dà una domanda per smascherare la scorciatoia. Se l'archivio rinumera
i verbali dopo i fatti, quali decisioni di ieri potrebbero cambiare?
La data in cui nasce un identificatore può escluderlo dalle cause di
una decisione precedente, anche quando aiuta a ritrovarne il resoconto.

Altre spiegazioni restano aperte. Può essere cambiato il regolamento,
uno dei verbali può riportare la decisione iniziale e l'altro l'ora
effettiva, oppure la scelta può essere lasciata alla discrezione di chi
è in servizio. In quest'ultimo caso potrebbe essere più corretto tenere
aperti più esiti. La contraddizione dimostra l'insufficienza congiunta
delle ipotesi adottate. Non identifica da sola quella da correggere.

Per il terzo piano degli
[schemi di formazione](2026-11-15-schemi-di-formazione.md) si potrebbe
proporre una lezione come questa.

> Quando la stessa regola sembra aver dato risultati opposti, torna
> ai due episodi. Controlla se la regola era in vigore, se ha deciso
> davvero e se c'era già allora la differenza che proponi per spiegarli.

La lezione potrebbe trasferirsi alla scelta di un documento. Un ufficio
consegna di solito la revisione più recente, ma su richiesta esplicita
consegna una copia storica. Scoprire quella richiesta toglierebbe al
secondo episodio il valore di controesempio alla procedura ordinaria.
Ritirare la testimonianza sulla richiesta riaprirebbe la questione,
lasciando documentata la copia effettivamente consegnata.

## 9. Quale legame manca fra le rappresentazioni di parrot0

La [stipulazione](../../kb/core/stipulation.p0) offre un modo di
riferirsi in più turni alla medesima ipotesi. Nelle
[situazioni](../../kb/core/situation.p0) la vista `holds_after`
mantiene i fatti precedenti salvo gli effetti che li sostituiscono
sullo stesso asse. La relazione `action_consequence` esprime anche
un passaggio mediato da una legge. Le
[domande causali](../../kb/core/causal-questions.p0) percorrono legami
orientati. Sono punti di partenza diversi.

L'esempio suggerisce dove incontrarli. L'orario dell'edificio e
l'apertura del banco sono due proprietà diverse. La modifica della
prima può lasciare intatta la seconda oppure cambiarla attraverso
l'organizzazione del turno. Una catena di cause suggerisce dove cercare.
Per decidere quale dei due esiti valga in questo episodio occorrono
anche gli altri ingressi, la versione della regola e il punto in cui
si è intervenuti.

Parrot0 ha inoltre due precedenti che riguardano il proprio operare.
Il [riesame della risposta](../../src/brain/85-translate-synth-world.c)
considera che cosa avrebbe detto senza un modulo. Il
[riesame di una conclusione](../../src/brain/90-repair-robust-abduce.c)
considera il ritiro ipotetico di una credenza. Togliere una credenza
sull'apertura del banco, impedire a una facoltà di rispondere e chiudere
il banco alle 17:55 hanno conseguenze diverse. La IR deve poter nominare
il bersaglio dell'intervento anche quando la frase finale che cambia
è la stessa.

Il punto nuovo rispetto alla proposta dei
[mondi come pile](../plans/l5-upgrade.md) è che due contesti possono
condividere **un'incognita**. Una scelta ancora sospesa sulla regola
di assegnazione può vincolare più contesti contemporaneamente. Anche
un dato di sfondo del singolo episodio può essere condiviso fra le
sue alternative e variare da un episodio all'altro. La provenienza
di un fatto e l'identità di ciò che resta da stabilire sono due
informazioni da conservare insieme nella KB viva.

Si può ora formulare una prova severa per la memoria profonda.
Parrot0 scopre oggi come funzionava il cambio di turno l'anno scorso.
Questa scoperta può restringere le risposte che oggi dà su una
possibilità di ieri. Deve restare distinto che cosa avrebbe avuto
ragione di rispondere ieri, prima di ricevere la nuova informazione.
È la [prospettiva altrui](2026-12-13-prospettiva-altrui.md) applicata
al proprio passato.

## 10. Il debito che rimane

Il risultato del §3 è economico in una risorsa precisa. Per sostenere
più alternative insieme non occorre conoscere per intero tutte le
leggi. Possono bastare vincoli sulle sole applicazioni incontrate. La
stessa costruzione individua quali vecchi episodi potrebbero escludere
un'alternativa, quale informazione manca e quali uguaglianze si possono
conservare anche senza conoscere i valori.

Abbiamo però ricevuto in partenza l'orientamento dei legami, un primo
elenco degli ingressi e un'ipotesi sulla stabilità dei meccanismi.
Il conflitto fra due verbali può aiutarci a rivederli. Le due righe
del §3.1 pongono un problema più difficile. Possono continuare a
confermare due spiegazioni opposte senza produrre mai un conflitto.

**Come può parrot0 accorgersi che gli manca una distinzione causale
quando tutte le esperienze accumulate finora danno ragione a entrambe
le spiegazioni?** A quel punto serve una ragione per cercare proprio
l'esperienza che ancora manca.

Il [capitolo 27, Stop and go](2026-12-13-stop-and-go.md) colloca
questa domanda nel percorso che resta da compiere e propone il primo
lavoro da cui ripartire.

## 11. Precedenti e debiti

- Pearl, [*Causal Inference in Statistics. An Overview*](https://ftp.cs.ucla.edu/pub/stat_ser/SS-2009-57-Sup.pdf),
  2009. Le funzioni strutturali autonome e la distinzione fra osservare
  un valore e intervenire sul processo che lo produce sono alla base
  dei §§1–3.
- Balke e Pearl, [*Counterfactual Probabilities*](https://mlanthology.org/uai/1994/balke1994uai-counterfactual/),
  1994. Studiano anche i limiti alle risposte controfattuali quando la
  conoscenza dei meccanismi è incompleta. Qui chiediamo quali storie
  siano possibili insieme, senza attribuire loro probabilità.
- Wellman, [*Fundamental Concepts of Qualitative Probabilistic Networks*](https://www.sciencedirect.com/science/article/pii/000437029090026V),
  1990. Le influenze qualitative consentono di ragionare mediante
  disuguaglianze senza specificare tutti i valori numerici. Il §5 usa
  un modello deterministico con vincoli locali di monotonia.
