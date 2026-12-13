# Che cosa deve restare vivo di un ragionamento

> **Statuto.** Diciannovesimo testo della serie. Una proposta teorica sulla
> costruzione della cognizione in parrot0. Il risultato del §3 vale sotto
> ipotesi esplicite. Il modo di arrivarci descritto nei §§4–8 è una
> congettura. Gli esempi sono deduzioni sulla carta, senza attribuire al
> motore la capacità di compierle in conversazione.

La domanda di F. è come la conoscenza viva possa generare la comprensione,
la memoria profonda e il ragionamento che servono per affrontare il mai
visto. C'è una difficoltà anteriore a quella di aggiungere una competenza.
**Come fa un sistema a scoprire di aver trattato come uguali due situazioni
che avrà bisogno di distinguere, se la distinzione gli manca?**

La mia proposta è che possa scoprirlo anche quando ha risposto bene a
entrambe. Basta che ciò che sa già fare, applicato *dopo*, le separi.
Da quella differenza si può risalire al posto in cui è andata perduta.
Questo dà una direzione alla costruzione della IR e un compito alla
memoria profonda anche in assenza di errori segnalati dall'interlocutore.

## 1. Un successo che cancella un oggetto

Due conversazioni possibili, identiche salvo un nome.

| | Prima storia | Seconda storia |
|---|---|---|
| «Parto da…» | Napoli | Roma |
| «Voglio raggiungere la capitale del Paese in cui mi trovo. Qual è?» | Roma | Roma |
| «Quindi devo cambiare città?» | Sì | No |

Il secondo turno è già un piccolo ragionamento. Nella KB ci sono le localizzazioni di
[Napoli e Roma](../../kb/core/world-facts.p0) e la
[capitale dell'Italia](../../kb/facts/geography-world.p0). Assumiamo il
senso geografico usuale, il Paese pertinente univoco e nessuno spostamento
già compiuto. La destinazione desiderata e il luogo attuale sono due ruoli.
Possono avere lo stesso occupante.

Se si conserva soltanto la risposta, le due storie diventano uguali. Se si
conserva anche il Paese e perfino la regola che ne dà la capitale, restano
uguali. Si può essere impeccabili sull'ultimo passaggio e aver già perso
ciò che servirà.

Un primo rimedio conserva un bit, *coincidono*. Ora regge anche il terzo
turno. Aggiungiamo Milano come terza partenza, anch'essa nella KB. Milano e
Napoli hanno lo stesso bit. «Se poi tornassi da dove sono partito, dove
arriverei?» le separa. Un altro rimedio conserva la partenza e la
destinazione come insieme. Appena il viaggio si inverte, non sa più quale
delle due indicare.

Che cosa conservare allora? Per i seguiti considerati bastano due legami
orientati con lo stesso episodio, con l'identità di ciò che li occupa.
L'uguaglianza si può ricalcolare. Il Paese si può ricalcolare se restano
accessibili i sostegni pertinenti *al tempo e nel mondo della domanda*.
Se domani la capitale cambia, «dove volevo andare ieri?» e «dove dovrei
andare adesso?» possono separarsi a loro volta.

Questa successione costruisce una rappresentazione sempre più ricca per
una ragione precisa. Ogni volta c'è una continuazione che la rappresentazione
precedente rendeva impossibile. **La forma di quella continuazione indica
quale relazione manca.** La prima chiede identità, la seconda il valore di
un ruolo, la terza l'orientamento, l'ultima il tempo di validità.

## 2. Il punto lasciato aperto dai quattro testi precedenti

| Acquisizione | Domanda che ne discende |
|---|---|
| [Apprendimento come lettura, §§6–8](2026-11-15-apprendimento-come-lettura.md). La memoria riporta episodi della stessa struttura. | Chi li accosta quando la struttura decisiva è ancora ignota? |
| [Schemi di formazione, §§3 e 6](2026-11-15-schemi-di-formazione.md). Si generalizza il meno possibile fra cose vicine. | Vicine rispetto a che cosa? La medesima risposta rende vicine tutte e tre le partenze. |
| [Mantra come schemi, §§4 e 7](2026-11-16-mantra-come-schemi-di-formazione.md). Aprire i luoghi non essenziali. | Come si scopre che un luogo è essenziale? Il nome è sostituibile, il legame con la partenza può essere essenziale. |
| [Isolare un circuito, §§5–7](2026-11-16-definire-e-isolare-un-circuito.md). Conta anche ciò che subentrerebbe sotto intervento. | Quali interventi hanno senso per questo interlocutore, con questa conoscenza, adesso? |

La risposta comune che propongo è **relativa a ciò che può seguire**.
Due episodi possono stare insieme per una conseguenza e separati per
un'altra. Avere la stessa destinazione è una buona classe per riservare
una stanza nella città di arrivo. È insufficiente per decidere chi debba
viaggiare. Sopravvive il [reticolo](2026-11-15-chiusura-sotto-astrazione.md)
della serie. Si precisa da dove può venire un suo nuovo asse.

## 3. Una definizione di stato complessivo

Chiamiamo *storia* ciò che è accaduto fino a un certo punto, inclusi gli
atti del sistema. Fissiamo una versione del sapere di partenza, le regole
di revisione e le operazioni ammissibili. Una continuazione può comprendere
una frase, un'osservazione, il ritiro di una fonte, una supposizione dentro
un contesto, una domanda sulla supposizione, una lezione. Può anche essere
vuota. Le operazioni sono descritte per ruolo, così che «ritira l'ultima
premessa» abbia senso su storie diverse.

Indichiamo con J(h, u) il giudizio richiesto dopo la storia h e la
continuazione u. Si fissa prima che cosa conta come differenza osservabile.
Qui contano contenuto, forza, contesto, impegni ancora aperti e stato
epistemico. Una richiesta di giustificazione può rendere osservabile la
fonte. Due parafrasi fedeli possono valere come la stessa uscita. Se la
forma è oggetto della richiesta, entra anch'essa nel giudizio.

Per l'argomento assumiamo transizioni determinate. Anche una pluralità
irrisolta di letture può essere un esito determinato. Un'operazione non
applicabile ha un esito distinto. L'ignoto, il conflitto e la ricerca
interrotta rimangono distinti. Consideriamo tutte le sequenze finite
sull'insieme fissato di operazioni.

    h ≡ k    se e solo se    per ogni u, J(h, u) = J(k, u)

**Lo stato necessario è la classe di storie che nessun seguito ammesso
distingue.** È una specifica di ciò che una memoria deve rendere
recuperabile. Non richiede di tenere tutto simultaneamente nel campo.

Due conseguenze si dimostrano subito.

1. Se due storie hanno la stessa rappresentazione completa disponibile al
   ragionamento, un aggiornamento determinato applicato allo stesso seguito
   darà lo stesso risultato. Se un seguito le distingue, quella
   rappresentazione è insufficiente. Anche un indirizzo tramite cui si può
   rileggere il passato fa parte della rappresentazione disponibile.
2. Se h ≡ k, allora dopo una qualunque operazione a si ha h·a ≡ k·a. Infatti
   ogni seguito u delle nuove storie era già il seguito a·u delle vecchie.
   Si può quindi aggiornare la classe conoscendo solo la classe e a. Nel
   senso delle distinzioni richieste, questa è la rappresentazione più
   grossolana sufficiente. Non segue che sia finita o calcolabile a buon
   mercato.

La seconda proprietà è la ragione per cui il criterio può **comporre**.
Una somiglianza fra risposte presenti non la possiede. Una somiglianza
misurata su dieci seguiti non la possiede in generale. Se si conoscono solo
quei dieci, l'equivalenza resta una congettura locale rivedibile.

Due limiti sono decisivi. Se si ammette «ripeti parola per parola tutto
quello che ho detto», quasi ogni storia è unica. La compressione utile
sta allora nel separare il documento recuperabile dalla struttura che serve
per operare su di esso. E se J è semplicemente ciò che parrot0 risponde
oggi, una macchina che dice sempre «non so» ha già raggiunto la perfezione
con uno stato solo. Occorrono vincoli indipendenti dall'uscita corrente.

## 4. Come si ottiene una distinzione senza conoscerne il nome

Il §3 sembra chiedere di conoscere già tutte le risposte future. Per
**separare** due storie ne basta una coppia incompatibile. Per **fonderle
definitivamente** occorrerebbe molto di più. Questa asimmetria permette
di cominciare.

Prendiamo un giudizio già disponibile, per esempio che due riferimenti
indichino lo stesso oggetto. Cerchiamo nella KB le operazioni che producono
ciò che quel giudizio legge. Per ogni operazione a possiamo formare una
domanda sullo stato precedente.

    Prima(a, D)(s) = D(Applica(s, a))

Si legge «che cosa deve valere qui perché, dopo a, valga D?». Se a ha una
descrizione per regole, si può sostituire alla sua uscita la condizione che
la produce, conservando i legami fra variabili. Se ha solo esempi, si può
proporre una condizione, con lo statuto di ipotesi. Se non se ne sa nulla,
resta una domanda aperta. L'operazione può introdurre un intermedio che
nessuna parola del turno nomina.

Nel primo caso del §1, scriviamo p per la partenza, c per il Paese e d
per la destinazione. La domanda di coincidenza è p = d. Sostituendo la
derivazione di d e poi quella di c si ottiene, nella lettura univoca fissata,

    esistono c, d tali che PaeseDi(p, c) e Capitale(c, d) e p = d
    ossia
    esiste c tale che PaeseDi(p, c) e Capitale(c, p).

PaeseDi qui abbrevia la localizzazione nel verso e nel tipo richiesti.
La stessa variabile è comparsa ai due estremi. È nata una proprietà della
partenza, «essere già nella capitale del proprio Paese». Nessuno ha dovuto
sceglierla in un repertorio di proprietà delle città. È stata costruita
facendo incontrare una domanda di identità con due relazioni disponibili.
Da sola l'antiunificazione di *Roma, Roma, Roma* non poteva produrla.

La dimostrazione positiva vale per Roma. Per Napoli il mancato ritorno a
Napoli non sarebbe una prova negativa. Serve la destinazione determinata
Roma e serve sapere che i due nomi designano città distinte. Con due mete
ammissibili, una coincidente e una diversa, la risposta resta condizionata.
La generalizzazione deve portare con sé queste condizioni.

Anche il **verso** della costruzione si può giustificare. Se un seguito
minimo au separa due storie e a da sola non le separa nell'uscita, u
distingue gli stati raggiunti. Riportare la distinzione di u attraverso
a dà una distinzione sufficiente prima di a. Ripetendo il passaggio si
risale da un giudizio disponibile a un predicato sulle storie iniziali.
Possono esistere molte formule equivalenti e molti seguiti minimi.
L'argomento garantisce una distinzione semantica. La sua espressione
compatta nella lingua degli schemi rimane il problema di costruzione.

## 5. Da dove viene il seguito, prima che qualcuno lo chieda

Se ogni continuazione deve essere suggerita da chi sviluppa il motore,
abbiamo spostato altrove il catalogo delle competenze. Si può fare un
passo ulteriore osservando che **ogni procedura già posseduta è anche
una domanda su ciò che deve ricevere**. Una procedura che confronta
due oggetti richiede due riferimenti confrontabili. Una che giustifica
richiede sostegni. Una che corregge richiede l'identità di un atto e le
conseguenze da rivedere. Persino una procedura che produce una frase
può richiedere numero, prospettiva e antecedente.

Chiamiamo D₀ le distinzioni già lette da giudizi, vincoli e impegni.
Chiamiamo A le trasformazioni descrivibili dal sapere attuale, incluse
quelle che cambiano la conoscenza. La legge più semplice da tentare è

    Dₙ₊₁ = Dₙ ∪ { Prima(a, D) per a in A e D in Dₙ }

Una condizione di applicabilità va conservata insieme alla domanda.
Si identificano qui le distinzioni che hanno lo stesso valore su tutti
gli stati considerati. La formula definisce una chiusura ideale. In un
frammento finito, determinato, con esiti finiti, si può capirla senza
enumerare formule.

1. Raggruppare gli stati che oggi danno gli stessi giudizi iniziali.
2. Separare due membri di un gruppo quando una stessa operazione li
   porta in gruppi diversi. Conservare l'operazione e la distinzione di
   arrivo che hanno richiesto la separazione.
3. Ripetere finché nessun gruppo si divide.

Dopo n passi si distinguono esattamente le storie separabili entro n
operazioni. Per induzione, un seguito di lunghezza n+1 è una prima
operazione seguita da al più n altre. Ogni giro che modifica la partizione
aggiunge almeno un gruppo, quindi su m stati si hanno al più m−1 giri
che la modificano. Alla stabilità, qualunque sequenza finita preserva
l'accordo all'interno di un gruppo. Questo è il caso costruttivo del §3.

**Il punto per parrot0 è il testimone conservato al passo 2.** Quando si
separa un gruppo si ottiene anche una sequenza che spiega perché. Si
può risalire al legame richiesto, ritrovare episodi su cui agisce e
chiedere all'interlocutore di dirimere la lettura. Il sistema può così
costruire una coppia minima per il proprio apprendistato.

Nel mondo aperto manca l'elenco degli stati. Propongo di partire dai due
versi della stessa composizione.

- In avanti, un atto fornisce oggetti con identità, ruoli e ambito.
  La memoria offre schemi in cui occupano un posto e altri episodi in
  cui lo hanno occupato.
- All'indietro, un impegno attuale o un uso passato richiede una
  distinzione. Si risale attraverso i produttori dei suoi argomenti.
  I posti ancora liberi sono una richiesta strutturata di memoria.
- All'incontro, si provano i legami compatibili, inclusi quelli fra
  ruoli diversi occupati dalla stessa cosa. Si chiede se esistano due
  episodi che il riassunto corrente confonde e che il seguito separa.
  Il luogo della differenza diventa un candidato per la IR.

Perché provare proprio il confronto del §1? Raggiungere una meta pone
una condizione di riuscita. Se il sapere contiene già che un obiettivo
soddisfatto non richiede una mossa ulteriore, la sua precondizione
richiama il confronto fra stato desiderato e stato corrente. Il seguito
è già implicito nella possibilità di decidere se agire. Se la domanda
fosse soltanto «qual è la capitale d'Italia?», mancherebbe questo motivo.
Il criterio dà anche una ragione per *non* espandere il campo.

Un ordine di esplorazione possibile dà precedenza agli impegni presenti,
poi alle continuazioni già occorse in episodi con gli stessi ruoli, poi
alle composizioni compatibili ancora inesplorate. È condotta rivedibile.
Se si esplora solo ciò che è già servito, il terzo caso sparisce e il
sistema resta prigioniero della propria storia. Se si esplora tutto, il
costo cresce con le combinazioni dei posti. Il punto fisso finito non
risolve questo problema.

### 5.1 Il caso in cui nessun seguito è stato pronunciato

Si può ricavare una proposta più selettiva di «prova ogni procedura
compatibile». Quando una scelta è sospesa fra due letture, si cerchino i
posti in cui le letture **differiscono**, poi gli usi che dipendono da
quei posti. Si mantengano le altre condizioni della procedura come
vincoli condivisi. La prima conseguenza incompatibile raggiunta in
questo modo dà un seguito candidato. Se le due vie tornano allo stesso
valore si può chiudere quella ricerca locale, lasciando disponibili gli
altri usi delle differenze iniziali.

Nel viaggio, due letture possono invertire partenza e meta. La distanza
fra le città potrebbe essere la stessa nei due versi. Anche la domanda
«occorre spostarsi?» dà lo stesso esito. Il primo uso che chiede una
sola delle due estremità le separa. Se è disponibile l'operazione di
ritorno, la sua destinazione è la partenza dell'andata. Comporre quel
legame con le due letture produce due destinazioni diverse. Si è ricavato
un motivo per chiarire il verso senza disporre di un esempio precedente
di qualcuno che abbia chiesto del ritorno.

Questo procedimento ha un limite preciso. Seguire le sole dipendenze
delle prove riuscite perderebbe un'operazione che in una lettura diventa
applicabile per la prima volta. Bisogna poter incontrare anche requisiti
ancora aperti, condizioni d'assenza e motivi di esclusione. È qui che
le riserve del diciottesimo testo contano per **generare** il circuito.

## 6. La memoria profonda ha due lavori diversi

Una conoscenza nuova può cambiare sia la risposta a una vecchia domanda
sia **quali vecchie domande vale la pena accostare**. È il secondo effetto
che rende insufficiente indicizzare ogni episodio una volta sola secondo
la sua lettura di allora.

Occorre distinguere tre cose recuperabili nella stessa KB.

| Che cosa resta | A quale domanda risponde | Che cosa può cambiare |
|---|---|---|
| Atto situato, con il detto, la fonte e l'ordine | Che cosa è accaduto? | Una correzione è un ulteriore atto. |
| Lettura di allora, con alternative e dipendenze disponibili | Perché avevo risposto così? | Si può scoprire che era infondata. |
| Lettura ricalcolata sotto un sapere e un contesto specificati | Che cosa ne ricavo adesso? | Una lezione o un ritiro può riorganizzare anche episodi lontani. |

Un sistema può ricordare perfettamente le parole e avere dimenticato il
ragionamento. Può anche avere conservato una prova e aver dimenticato
quale occorrenza corrispondeva a quale ruolo. Il
[contratto di derivazione](../../tests/p0t/reasoning/derivation.p0t)
di parrot0 offre un esempio preciso. Due applicazioni della stessa regola
transitiva contano una volta fra le dipendenze. È la risposta esatta a
«quale clausola, ritirata, spezza questa prova?». Da quell'insieme da solo
non si legge quante volte sia stata usata la regola e con quali legami.
Per imparare a ricomporre i passi occorre poterli ricostruire o conservarne
le istanze. È una differenza fra due domande sulla stessa prova.

Il *sogno* della [lettura di secondo piano](2026-11-15-apprendimento-come-lettura.md)
acquista così un oggetto preciso. Al comparire di una distinzione D si
riaprono le vecchie classi in cui le sue precondizioni potevano essere
soddisfatte. Si cerca **dentro ciascuna** una coppia prima confusa.
Anche gli episodi riusciti sono materiale. Si possono mescolare le storie
per confrontarle conservando l'ordine degli atti dentro ciascuna.

La ritrattazione ha un effetto doppio. Può far cadere una conclusione e
può togliere il motivo per tenere attiva una distinzione. Altri usi
possono tenerla in vita. La testimonianza storica del perché era nata
resta disponibile. Così si può cambiare idea anche sul proprio modo di
ricordare.

## 7. Lo stesso problema ricompare quando si impara

Consideriamo due apprendistati. In entrambi un'espressione sconosciuta
compare due volte, con due coppie di oggetti, e la lettura proposta
funziona. In uno dei due, per la seconda coppia è disponibile un fatto
da una fonte autonoma. Nell'altro il fatto è stato scritto leggendo
l'espressione proprio con l'ipotesi che si sta valutando. Il conteggio
degli esempi, la lettura presente e il contenuto dei fatti possono
coincidere.

La continuazione che li separa è «sospendi questa ipotesi e chiedi
ancora che cosa sostiene la seconda coppia». Nel primo caso sopravvive
una via. Nel secondo, per costruzione, cade l'unica disponibile.
È la precauzione già riconoscibile in
[`contact_independent_here`](../../kb/core/contact.p0), qui letta
come una proprietà che si può ricavare dai seguiti di una formazione.

Si vede anche il limite di un'ablazione ingenua. Una via superstite può
essere la copia congelata dell'altra o due documenti possono citare la
stessa fonte. La sospensione deve attraversare le dipendenze delle copie.
L'esistenza di una prova senza l'ipotesi stabilisce indipendenza logica
da quella ipotesi, per quanto è nota la provenienza. Non dimostra
indipendenza statistica delle fonti.

In questo esempio il sistema può generalizzare in due direzioni.

- Dalle prove con nomi diversi ricava uno schema che conserva il legame
  tra i ruoli e lascia aperti gli occupanti.
- Dai confronti fra **formazioni** ricava una condizione per fidarsi di
  uno schema nuovo. Una conseguenza che dispone soltanto di vie dipendenti
  dallo schema stesso non può confermarlo.

Il secondo enunciato è un candidato al terzo piano. Ha una condizione
(la conseguenza è offerta come conferma), una mossa (cercare una via
che sopravviva alla sospensione), una misura (almeno una via ammissibile
prima di contare quell'episodio). Distingue il valore di un uso dal
valore di una conferma. Per estenderlo oltre il contatto linguistico
bisogna conservare il rapporto di dipendenza anche cambiando il tipo
di oggetto, per esempio da una lettura a una regola di decisione.

Qui si può collocare con precisione il ruolo del maestro. Può consegnare
un fatto, oppure un seguito discriminante, oppure il criterio con cui
cercare seguiti. «E se lo avessi saputo solo perché lo hai dedotto da
quello che stai cercando di dimostrare?» insegna dove guardare in
un'intera famiglia di apprendistati. La frase illustra il contenuto di
una lezione possibile. Non è sintassi dichiarata operativa.

## 8. Come la conoscenza viva costruirebbe la comprensione

Il [mondo allargato](../plans/train-the-learning-process.md) dà cittadinanza
a contenuti, atti, contesti, giudizi e derivazioni. La IR individua dove
qualcosa è stato detto e in quale relazione sta con il resto. La conoscenza
viva contiene anche procedure, lezioni e condotte. Fin qui il progetto.
L'aggiunta proposta è una dipendenza nell'altro verso.

> **Ciò che il sistema sa fare con una distinzione contribuisce a determinare
> ciò che dovrà saper vedere e ricordare.**

Supponiamo che due letture della stessa frase assegnino gli stessi oggetti
agli stessi ruoli, una come desiderio e l'altra come fatto acquisito. Se
il solo lettore a valle estrae entità, la differenza non serve. Appena
diventa disponibile una procedura che confronta l'attuale col desiderato,
essa può chiedere ciò che le due letture separano. Quell'esigenza risale
fino alla forza dell'atto e al tratto di frase che la sostiene. Il sapere
su come perseguire uno scopo può così esercitare una pressione sulla
grammatica.

**Come si evita di vedere nella frase ciò che farebbe comodo al piano?**
Si mantengono separati il motivo per cercare una distinzione e il titolo
per sceglierne un valore. Il piano può esigere di distinguere una meta
da una posizione. Solo il detto, il contesto, un'inferenza sostenuta o
una chiarificazione possono assegnarle. Se le letture portano a mosse
incompatibili e nessuna prevale, il sistema ha ricavato il contenuto
di una domanda utile. Se tutte autorizzano la stessa mossa, può procedere
conservando l'ambiguità per il seguito.

### 8.1 Dal bisogno di un ruolo alla sua forma nella lingua

Immaginiamo che in un documento «Napoli → Roma» accompagni un viaggio di
cui si conosce la meta da una prenotazione esplicita, acquisita per altra
via. Si sanno leggere i nomi, si conserva il segno con la sua posizione,
si ignora il verso della convenzione grafica. Quali sono le conclusioni
legittime?

1. Il sapere sul viaggio rende pertinenti due ruoli. La IR offre due
   occorrenze ordinate e un tratto ancora inspiegato. Se il documento
   identifica proprio quel viaggio, si possono proporre i due allineamenti.
2. La prenotazione indipendente della destinazione separa gli allineamenti
   per questo episodio. Una prenotazione dedotta dalla freccia sarebbe
   circolare. Una prenotazione per un altro viaggio sarebbe irrilevante.
3. Restano compatibili «la meta è a destra», «la meta è Roma» e «la
   freccia punta alla meta». Una seconda osservazione indipendente
   «Roma → Milano» con meta Milano elimina la seconda ipotesi. Ripetere
   mille viaggi scritti in quel verso non separa le altre due.
4. Le due ipotesi superstiti indicano **quale esempio cercare in memoria**.
   Serve un caso in cui destra e punta divergano. Se la IR distingue
   l'orientamento del segno, «Milano ← Roma» con meta confermata Milano
   separa le due previsioni. Se non lo distingue, rimane almeno la
   differenza fra i segni registrati. Se il lettore li ha cancellati
   entrambi e ha perso l'originale, questa via è chiusa.

L'esempio assume che posizione e orientamento siano candidati accessibili.
Con i soli segni opachi si può imparare una convenzione per ciascun segno.
Per estenderla a una freccia mai vista serve anche un modo di riconoscerne
la punta. Il ragionamento non fa apparire dal nulla quella percezione.

La costruzione è circolare in un senso utile. Il mondo suggerisce quali
ruoli distinguere nella forma. La forma così appresa permette di popolare
un nuovo mondo, anche in assenza della prenotazione. Il nuovo viaggio
rimane dipendente dalla convenzione appresa. Un eventuale cambio di
convenzione per un altro documento può allora rivederne la lettura
senza riscrivere il viaggio per cui c'era una prova autonoma. È qui che
si chiude l'[autoproblema grammaticale](2026-11-15-autoproblemi-e-grammatica.md)
per questo frammento, sotto le ipotesi dichiarate.

### 8.2 Dove si innesta la proposta

| Nel progetto | Che cosa offre alla costruzione | Che cosa manca per dedurne la chiusura |
|---|---|---|
| [IR e frame](../../kb/core/turn-frames.p0) | Occorrenze, relazioni candidate, ruoli e letture concorrenti | Una richiesta a valle deve poter far riesaminare una distinzione scartata. |
| [Contesti](../../kb/core/context-scope.p0) e [giudizi](../../kb/core/epistemic-status.p0) | Ambiti, impegni, conflitti, ignoranza | L'operazione immaginata deve mantenere il proprio ambito lungo tutta la derivazione. |
| [Derivazioni](../../kb/core/derivation.p0) | Dipendenze congiunte, alternative, assenze, aggregati | Risalire agli usi dei ruoli e alle alternative ancora possibili richiede più della prima prova riuscita. |
| [Arresti](../../kb/core/arrests.p0) e [discorso](../../kb/core/discourse.p0) | Bisogni aperti, turni conservati, rientro | Anche un successo può nascondere la perdita di una distinzione. |
| [Contatto](../../kb/core/contact.p0) e [ponti](../../kb/core/bridges.p0) | Episodi, proposte, controesempi e ritiro | Le formazioni devono essere confrontabili fra famiglie senza perdere le condizioni di validità. |

La tabella indica corrispondenze di rappresentazione lette nei sorgenti.
La presenza di una porta non dimostra che l'intero ciclo sia attivo.

In questa lettura il ragionamento si manifesta anche in ciò che il
sistema **sceglie di dire**. Dopo la domanda sul viaggio potrebbe dire
«La meta è Roma. Se parti da Napoli devi spostarti, se sei già a Roma
hai raggiunto la meta». Se l'utente corregge solo la partenza, il Paese
e la meta possono rimanere validi mentre cambia la necessità di partire.
Saper circoscrivere la revisione è una conseguenza più impegnativa del
saper raccontare una catena di passaggi.

## 9. Quale nucleo e quale limite

La parola *nucleo* copre due funzioni. Il supporto fisso deve permettere
identità, legame, composizione, confronto, conservazione delle dipendenze
e revisione. La **conoscenza viva è il nucleo generativo** se determina
quali trasformazioni si possono immaginare, quali differenze contano,
quali episodi richiamare e con quale titolo impegnarsi. Una nuova
procedura può allora cambiare la lettura del passato, e una nuova
lettura del passato può cambiare le procedure che saranno proposte.

Ci sono tre gradi di novità da tenere distinti.

1. **Ricomposizione.** Il §4 ricava un predicato mai nominato da operazioni
   già esprimibili. Si guadagna una distinzione utilizzabile, senza
   apprendere un nuovo fatto esterno.
2. **Induzione.** Si ipotizza che quel predicato spieghi altre differenze,
   con altri oggetti o in altri mondi. La validità fuori dalle condizioni
   della derivazione richiede sostegni propri.
3. **Nuova osservazione.** Due storie restano uguali per ogni osservazione
   e ogni trasformazione disponibile, ma nel mondo richiedono giudizi
   diversi. Nessuna composizione interna delle stesse operazioni le separa.
   Occorre un contatto ulteriore, per esempio una lezione, una fonte o
   un modo nuovo di osservare. Se l'atto originario era stato conservato,
   a volte basta imparare a leggerlo.

Questo corregge tre punti della serie.

- Il [residuo](2026-11-15-dinamica-discreta.md) può avere la forma di
  **due successi che diventano incompatibili sotto lo stesso seguito**.
  La perdita può precedere di molto il primo arresto visibile.
- La prudenza del [seme](2026-11-15-schemi-di-formazione.md) tutela solo le
  distinzioni già rappresentate. Anche la generalizzazione più specifica
  su una rappresentazione povera può unire cose incompatibili. La memoria
  del detto è una condizione per rimediare.
- L'[economia](2026-11-15-chiusura-sotto-astrazione.md) deve confrontare
  rappresentazioni a parità di obblighi preservati. Comprimere cancellando
  la domanda a cui non si saprebbe più rispondere darebbe un vantaggio
  spurio. Fra due forme sufficienti conta anche il costo di ricostruire
  ciò che non si tiene attivo.

**Dove la proposta rischia di fallire.** La costruzione potrebbe produrre
solo formule lunghe quanto le storie, o la ricerca dei seguiti utili
potrebbe richiedere proprio il giudizio che si voleva far emergere.
Inoltre una scelta di tono può essere gradualmente migliore di un'altra
senza che nessun vincolo netto le separi. Per trattarla occorrerebbe
sapere da dove vengono le preferenze, come sono apprese e come si
propagano le approssimazioni dopo molte composizioni. Il risultato del
§3 non lo stabilisce. Rimane aperto il problema del
[parlare naturale](2026-11-15-esatto-e-graduato.md).

La tesi forte sarebbe smentita se, per ottenere ogni distinzione utile,
qualcuno dovesse già introdurre nella KB una procedura specifica che la
presuppone. Il punto discriminante del viaggio è quindi che la procedura
preesistente sappia soltanto confrontare uno stato con una meta, e che
la relazione «essere già nella capitale del proprio Paese» venga dalla
composizione. Il punto discriminante del terzo piano è ancora più severo.
La stessa costruzione dovrebbe poter scoprire che due modi di apprendere
si separano quando viene meno una fonte. **La serie ha ora un criterio
per riconoscere quella crescita. La sua possibilità generale resta aperta.**

Il seguito, [Fin dove deve arrivare un ragionamento](2026-12-13-pertinenza-e-scelta.md),
prende in esame il caso di più risposte legittime. Una differenza che
occorre saper recuperare domani può essere superflua per decidere oggi.
Da questa distinzione ricava un criterio per cercare le domande utili.

## 10. Parentele e debiti

Tre lavori aiutano a situare la proposta. Nessuno dei tre dimostra la
congettura sul linguaggio o l'equivalenza con un modello di frontiera.

- Littman, Sutton e Singh, [*Predictive Representations of State*](https://papers.neurips.cc/paper/1983-predictive-representations-of-state.pdf).
  Descrivono lo stato mediante previsioni di osservazioni su più passi
  condizionate alle azioni. Qui interessano anche giudizi giustificati,
  revisioni e atti che cambiano ciò che si potrà imparare.
- Clarke, Grumberg, Jha, Lu e Veith, [*Counterexample-Guided Abstraction
  Refinement for Symbolic Model Checking*](https://www.cs.cmu.edu/~emc/papers/Papers%20In%20Refereed%20Journals/Counterexample-guided%20abstraction%20refinement.pdf).
  Una traccia spuria rivela un'astrazione troppo grossolana. Qui il
  testimone è un seguito che separa due storie confuse, con l'ulteriore
  difficoltà di dover ricavare dal sapere anche le domande da porre.
- Mitchell, Keller e Kedar-Cabelli, [*Explanation-Based Generalization:
  A Unifying View*](https://link.springer.com/content/pdf/10.1023/A%3A1022691120807.pdf).
  La struttura di una prova permette di generalizzare oltre l'esempio.
  Qui resta da costruire anche il legame fra quell'operazione, le prove
  alternative e la selezione di ciò che merita di essere spiegato.
