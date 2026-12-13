# 58. Una teoria a livelli di concretezza

> **Statuto.** Proposta di organizzazione dell'intera teoria. Il §4 dà un
> criterio di realizzazione fra due livelli. I circuiti del §3 sono ipotesi.
> Il [capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md) svolge la discesa
> fino alla conoscenza già scritta in parrot0 e controlla che cosa se ne
> possa ricavare risalendo. Nessuna prova sul motore.

## 1. Il salto che abbiamo fatto

Avremmo dovuto cominciare con due fogli. Sul primo, oscurando tutta la
conoscenza di parrot0, descrivere che cosa rende un sistema capace di
ragionare. Sul secondo, oscurando il nome delle abilità che speriamo di
trovare, ricostruire quali trasformazioni la sua conoscenza rende possibili.
**Dove si incontrano i due fogli?** È lì che ha senso dire che abbiamo già
qualcosa, o spiegare che cosa manca.

Nelle ultime prove abbiamo dato a un lettore intelligente una teoria e
una situazione. Il lettore ha scelto le entità da seguire, immaginato le
alternative, trovato la domanda decisiva e giudicato quando bastava.
Il [controllo del capitolo 57](2026-12-13-dove-la-differenza-non-ce.md)
lascia aperto quanto di quel lavoro facesse il lettore da sé. Un dialogo
è una delle manifestazioni da spiegare. Se lo prendiamo come unità della
teoria, un solo verbo come *capisce* può nascondere quasi tutto il lavoro.

L'esistenza degli LLM dà una ragione forte per cercare una spiegazione
costruttiva. Si può descrivere una famiglia di trasformazioni
[con l'architettura](https://arxiv.org/abs/1706.03762) e ottenere, dopo
l'[addestramento di un modello](https://arxiv.org/abs/2005.14165), condotte
diverse a seconda del compito indicato nel contesto. La descrizione
dell'architettura lascia liberi i parametri. La descrizione del modello con
i parametri permette di eseguire il processo. Resta ancora da derivare
quali organizzazioni interne sostengano quali condotte, come si siano
formate, quanto si possano variare mantenendo l'abilità.

Anche per parrot0 ci sono tre domande diverse. **Che cosa può eseguire
il motore? Che cosa sa fare con la conoscenza che ha? Come può acquistare
un'abilità che oggi gli manca?** Scambiare la possibilità di scrivere
una regola con la capacità di formarla sarebbe come attribuire a una
rete appena inizializzata tutto ciò che un giorno saprà fare.

## 2. Sei livelli, dal comportamento alla clausola

Un livello è una descrizione dello stesso processo a una certa precisione.
L'ordine è quello della spiegazione. Durante il ragionamento i segnali
possono viaggiare in entrambi i sensi.

| Livello | Che cosa deve spiegare | Che cosa deve consegnare a chi scende |
|---|---|---|
| I. Comportamenti e abilità cognitive manifeste | Che cosa sa fare il soggetto in una famiglia di situazioni, anche nuove | Quali cambiamenti deve tollerare, a quali deve reagire, quali esiti e costi sono accettabili |
| II. Problema da risolvere | Quale relazione deve valere fra storia, scopo, esito e stato che resta | Le differenze che possono cambiare il giudizio, gli impegni compatibili e i motivi di arresto |
| III. Circuiti cognitivi | Come nasce una successione di trasformazioni capace di mantenere quella relazione | Che cosa innesca ciascun circuito, che cosa circola, dove torna, che cosa lo inibisce o lo conclude |
| IV. Operazioni che compongono i circuiti | Come si costruisce ogni passaggio con le risorse disponibili | Su che cosa si opera, come si generano e si confrontano alternative, che cosa accade in caso di parità, conflitto o esaurimento |
| V. Rappresentazione della conoscenza e della memoria | Quali differenze devono restare accessibili alle operazioni | Identità, legami fra variabili, contesti, provenienze, tempi, alternative e condizioni di validità |
| VI. Conoscenza codificata e sua interpretazione | Quali fatti, regole e regole sulle regole esprimono quelle differenze in forma prolog-like | Una derivazione possibile, con le sue premesse e i suoi limiti, e la distinzione fra ciò che è dato, derivato o appreso |

Per esempio, al I si manifesta la capacità di cambiare piano dopo una
smentita salvando le parti ancora valide. Al II si richiede che gli effetti
ancora garantiti da vie indipendenti sopravvivano. Al III la smentita
risale verso le conseguenze e riapre la ricerca soltanto dove è caduto
l'ultimo sostegno. Al IV occorre distinguere la congiunzione delle premesse
di una prova dalla disgiunzione fra prove. Al V bisogna poter ritrovare
quali premesse, nella stessa istanza, appartenevano a ciascuna via. Al VI
si cercano i termini, le clausole e la semantica che rendono possibile
quel recupero. Una lista unica di premesse usate, anche esatta, può aver
già perso l'informazione decisiva.

Il [capitolo 15](2026-11-15-apprendimento-come-lettura.md) distingueva
leggere una situazione, leggere episodi per formare uno schema e leggere
formazioni per cambiare il modo di imparare. Sono **tre tempi** della vita
del sistema. Ognuno richiede tutti e sei i livelli. Una clausola può
esprimere tanto un rapporto nel mondo quanto una politica per rivedere
altre clausole. La seconda è altrettanto concreta della prima.

### Come una clausola diventa parte di un circuito

Al livello VI un fatto rende disponibile un legame. Una regola specifica
come ottenerne un altro. Quando un obiettivo si unifica con la testa di
una clausola, i legami acquisiti si propagano alle premesse del corpo.
Il risultato di una premessa restringe le successive attraverso le
variabili comuni. Più clausole possono offrire vie alternative. Quali
vie vengano effettivamente percorse dipende anche dalla semantica della
ricerca, dai limiti e dall'ordine di valutazione.

Al V possiamo allora domandarci quale identità porti una variabile e
quanto duri. Al IV riconosciamo, per esempio, il trasporto di un vincolo.
Al III un percorso ricorsivo può costruire una successione di sottoscopi.
Per risalire al II dobbiamo mostrare che il percorso conserva la validità
del risultato. Solo al I chiediamo se regge cambiando il compito. Questa
risalita impedisce di leggere il nome di un predicato come prova di una
facoltà.

Nel disegno KB-first la meccanica comune comprende operazioni come
l'unificazione e l'aritmetica. Quali relazioni valgano, quali preferenze
orientino una scelta e quali forme linguistiche le esprimano appartiene
alla conoscenza. Per ogni famiglia occorre dire che cosa si può apprendere
domani con il motore invariato. Si può insegnare un altro caso, un'altra
relazione, una composizione nuova o anche un diverso modo di formarla?
Sono quattro pretese di generalità progressivamente più impegnative.

## 3. Che cosa dovrebbe emergere insieme

Partiamo dalle variazioni che rendono riconoscibile un'abilità. Nella
terza colonna propongo circuiti candidati. Una spiegazione alternativa
è ammessa finché soddisfa gli stessi vincoli.

| I · Abilità | II · Differenza decisiva | III · Circuito candidato |
|---|---|---|
| Comprendere una situazione | Cambiare descrizione conservando i rapporti deve conservare le conseguenze. Scambiare due ruoli può invertirle | Formare letture concorrenti, legarne i ruoli, anticipare conseguenze e riaprire i legami incompatibili |
| Comporre un ragionamento | Riuscire quando i passi sono noti e la loro combinazione è nuova. Riconoscere il caso in cui manca un passo | Propagare effetti in avanti e condizioni all'indietro, incontrarle sulle stesse istanze, ricontrollare il risultato |
| Spiegare e ragionare sulle cause | Due spiegazioni compatibili con gli eventi possono divergere sotto un intervento | Generare ipotesi, variare una causa nel suo contesto, confrontare conseguenze e risalire alle ipotesi responsabili |
| Pianificare e prendere iniziativa | Una mossa oggi può rendere disponibile una scelta domani. Un'informazione può cambiare quale mossa conviene | Anticipare rami possibili, propagare requisiti dal fine, scegliere un passo e rientrare dopo l'esito |
| Trasferire per analogia | Conservare la soluzione dopo un cambio di dominio. Ritirarla se si rompe una dipendenza essenziale anche a nomi invariati | Accoppiare relazioni, trasportare i legami, cercare una conseguenza che separi le corrispondenze rivali |
| Esprimersi e spiegarsi | Variando destinatario cambia ciò che occorre esplicitare. Gli impegni di contenuto devono restare riconoscibili | Formare un'espressione, anticiparne le letture nel contesto del destinatario, colmare le differenze rilevanti |
| Correggersi e imparare | Un esito nuovo cambia gli usi futuri a cui si applica, compresi quelli mai visti. Una fonte duplicata non equivale a due conferme indipendenti | Risalire dall'esito alle formazioni coinvolte, confrontare episodi, restringere o estendere il campo d'uso e rimetterlo in circolo |
| Imparare a imparare | A parità di conoscenza iniziale del nuovo compito, cambia quale esperienza il soggetto cerca per prima | Confrontare storie di formazione, proporre modi diversi di scegliere evidenze, confrontarne le previsioni su nuove formazioni |

Questa tabella ha una conseguenza economica. Se si perde l'identità di un
ruolo quando si cambia contesto, possono guastarsi insieme comprensione,
pianificazione e analogia. Se la comprensione regge e il trasferimento
fallisce, va esaminato in particolare l'accoppiamento fra contesti. Lo
stesso guasto manifesto può avere più cause. Si cerca una dipendenza
comune, senza assegnare d'ufficio un organo distinto a ogni riga.

### Come nasce un circuito in un caso nuovo

Riprendo la distinzione del [capitolo 14](2026-11-15-circuito-dinamico.md)
fra il generatore e il circuito che prende forma in una situazione.
Propongo questa dinamica minima per il ragionamento orientato a un fine.

1. Un impegno attivo delimita gli esiti accettabili. Una previsione
   incompatibile con un dato può riaprire un impegno già soddisfatto.
   L'origine del fine deve essere specificata. Qui è dato.
2. Una relazione disponibile può produrre una conseguenza dai legami
   presenti. Letta nell'altro senso può produrre una condizione sui legami
   mancanti. **Quella condizione diventa a sua volta un oggetto su cui
   possono operare altre relazioni.** Qui nasce un passaggio intermedio
   che nessuno ha dovuto nominare all'inizio.
3. I cammini che si incontrano competono per lo stesso impegno. Due vie
   indipendenti possono sostenerlo. Due passi necessari devono poter
   valere insieme. L'incompatibilità scarta la combinazione, lasciando
   disponibili i passi per altre combinazioni.
4. Si arresta un ramo quando offre una garanzia sufficiente, quando
   viola un vincolo o quando ha finito le risorse. Le tre uscite restano
   distinguibili. Nel caso finito del capitolo 59 si può specificare
   perfino l'ordine di preferenza fra piani. In un campo aperto l'ordine
   di esplorazione è ancora un problema della teoria.
5. Il risultato rientra come premessa. La sequenza con le sue dipendenze
   può rientrare come episodio. Generalizzando i legami che si ripetono
   si ottiene un candidato a scorciatoia. Per autorizzarne il riuso va
   stabilito quali dipendenze possano variare. Un successo isolato lascia
   aperte molte generalizzazioni incompatibili.

È un'ipotesi sulla formazione di un percorso con relazioni disponibili.
C'è una discontinuità fra **comporre relazioni note** e **inventare la
distinzione che permette di formare una relazione nuova**. Il secondo
problema richiede di spiegare da quali confronti si trae la distinzione e
come quei confronti entrino nella ricerca. Scrivere «genera ipotesi»
nella tabella individua esattamente questo debito.

## 4. Quando il livello inferiore spiega quello superiore

Occorre una regola di passaggio. Riprendo la domanda sulle continuazioni
del [capitolo 19](2026-12-13-conoscenza-viva-e-stato.md) e l'idea di
confrontare descrizioni sotto interventi della letteratura sulle
[astrazioni causali](https://www.jmlr.org/papers/v26/23-0058.html).
Quella che segue è la condizione che propongo per il dossier.

Sia **s** uno stato dettagliato e **π(s)** ciò che se ne vede al livello
superiore. Fissiamo prima la famiglia di situazioni, le variazioni lecite,
il costo ammesso e il confine di un passo. Un passo superiore può richiedere
molti passi sotto. Il suo confine può essere anche una sospensione.
Chiamiamo **F** l'evoluzione dettagliata fino a quel confine e **G** la
legge superiore. A una variazione superiore **u** corrisponde una sua
realizzazione concreta **v**. Per un processo determinato chiediamo

    π(F(s, v)) = G(π(s), u).

In parole semplici, se correggo una premessa e rifaccio il percorso dal
basso devo ritrovare proprio il cambiamento previsto dall'alto. Se il
livello superiore ammette più esiti, quello prodotto deve appartenere
all'insieme ammesso. Se la pretesa è di saper trovare una soluzione ogni
volta che esiste, va dimostrato anche il successo entro le risorse fissate.
La possibilità di sospendere sempre renderebbe vuota la pretesa.

Tre cautele rendono utile la formula.

- **Copertura.** Ogni situazione e variazione rivendicata deve avere una
  realizzazione. La corrispondenza va fissata per l'intera famiglia. Se per
  rappresentare un ingresso dobbiamo aggiungergli il sottoproblema giusto,
  abbiamo spostato parte dell'abilità nel traduttore.
- **Sufficienza.** Se due storie si confondono nello stato conservato e
  lo stesso seguito richiede esiti incompatibili, nessun circuito che
  legga soltanto quello stato potrà riuscire su entrambe. È già una
  conclusione sulla carta. Se resta accessibile la storia originale,
  anche quella fa parte dello stato e bisogna contare il costo di rileggerla.
- **Composizione.** Due corrispondenze esatte si compongono applicando
  prima l'una e poi l'altra, purché coincidano confini, significato delle
  variabili, variazioni ammesse e risorse. Due garanzie ottenute con
  istanze diverse della stessa variabile non si possono congiungere.
  Anche la somma dei costi deve rientrare nel limite superiore.

Per l'apprendimento la stessa condizione deve reggere **dopo** che
un'esperienza ha modificato la conoscenza e dopo un eventuale ritiro.
Altrimenti abbiamo spiegato un'abilità a conoscenza ferma. Una teoria
della sua acquisizione deve far derivare anche il cambiamento del
generatore dei circuiti da esperienze accessibili al soggetto.

## 5. Che cosa significherebbe chiudere la teoria

Per una famiglia dichiarata possiamo distinguere tre risultati cumulativi.

1. **Chiusura della prestazione.** Sappiamo dire che cosa vale come successo,
   quando l'informazione è insufficiente e quali variazioni contano.
2. **Chiusura del processo.** Dalle risorse dichiarate si formano i passaggi,
   si selezionano o si mantengono le alternative e si arriva all'esito.
   La scelta decisiva non resta al lettore. Una regola insegnata è ammessa
   e va dichiarata fra le risorse.
3. **Chiusura della formazione.** Sappiamo ricavare dall'esperienza anche
   la parte della regola che pretendiamo sia appresa, spiegare il suo
   effetto su compiti nuovi e delimitare ciò che resta nel seme iniziale.

È possibile chiudere la seconda lasciando aperta la terza. È anche
possibile chiudere tutte e tre per una famiglia stretta e restare lontani
dalla generalità di un modello di frontiera. La questione della scala
attraversa tutte e tre. Una costruzione che esaurisce tutte le combinazioni
può dare una prova di esistenza e insieme mostrare dove il costo esplode.

**Ordine del lavoro.** Prima si scende da I a V dichiarando i requisiti.
Poi si risale da VI indicando per ciascun passaggio quali regole producono
davvero l'ingresso del successivo. Dove le due descrizioni coincidono si
riusa la spiegazione. Dove c'è una differenza si cerca una coppia di
storie, o un insieme più grande, che la renda necessaria. Dove restano due
meccanismi plausibili si specifica quale variazione li distinguerebbe.
Solo a quel punto una futura osservazione sul sistema avrebbe una domanda
precisa. Il [capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md) applica
questo ordine.
