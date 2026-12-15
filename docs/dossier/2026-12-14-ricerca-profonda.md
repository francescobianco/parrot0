# Cercare la struttura che manca

> **Ipotesi di F., 14 dicembre 2026.** Modellare i circuiti in modo che
> una ricerca profonda con potatura, sul modello di Negamax negli scacchi,
> possa trovare una struttura che parrot0 ancora non vede. F. precisa
> che l'antagonista è **l'ignoto**. A misurarsi con lui è **quello
> che ho capito del mondo**.
> Nota di lavoro per la [fase 2](2026-12-14-bilancio-e-roadmap.md).
> Il piccolo risultato del §III è una deduzione su quattro casi costruiti.
> Nessun comportamento di parrot0 è stato misurato.
>
> Nel [capitolo 71](2026-12-14-il-confine-mobile.md) F. identifica lo
> spazio delle mosse con la IR borderless. La ricerca esplora una
> lista ordinata di passi a ogni posizione e restituisce la scelta.
> Può cambiare anche quali alternative l'ignoto è in grado di opporre.
> Il [72](2026-12-14-il-generatore-delle-mosse.md) sviluppa il
> generatore sulla meridiana. Il [73](2026-12-14-la-contromossa-dell-ignoto.md)
> ricava dalle regole rivali le prove che possono distinguerle.
>
> **15 dicembre 2026.** F. propone di cercare l'ignoto anche sulla
> [frontiera della IR](2026-12-14-il-confine-mobile.md#la-frontiera-della-ir).
> Può mancare il collegamento necessario per costruire la prima
> obiezione. Il [capitolo 80](2026-12-15-come-avanza-la-frontiera.md)
> segue il passaggio da quella lacuna a una nuova mossa del circuito.
> L'[81](2026-12-15-che-cosa-salvare-di-un-tentativo.md) cerca
> fra i rami interrotti il materiale per costruirle entrambe.

## I. Come gioca l'ignoto

Due situazioni possono differire in cento fatti e autorizzare la stessa
risposta. In quel caso si è capito abbastanza per rispondere, anche
se resta moltissimo da imparare. Viceversa una sola differenza può
far cadere un piano intero. Il risultato della partita dipende
dall'impegno preso con la domanda.

**Regole proposte.** Parto da un insieme non vuoto H di situazioni
compatibili con le evidenze e le ipotesi dichiarate. Per ogni situazione
h, A(h) contiene le risposte che soddisfano la richiesta in h.

| Mossa di chi cerca di capire | Replica ammessa all'ignoto |
|---|---|
| «Questa risposta basta» | Esibire una situazione ancora compatibile in cui la risposta manca l'obiettivo |
| «Posso distinguerle con questa osservazione» | Scegliere un esito possibile che lasci il seguito più difficile |
| «Questi due casi sono equivalenti per il compito» | Esibire una variazione ammessa per cui la sostituzione cambia che cosa si può concludere |

La seconda riga serve a **progettare** la ricerca. Nell'esecuzione
l'esito lo dà la fonte interrogata. Il ramo peggiore immaginato non
diventa un fatto. Ogni replica deve rispettare anche le osservazioni
precedenti. Se nessuna situazione è più compatibile, occorre rivedere
le premesse.

Per una risposta proposta basta un controesempio per ritirare la
pretesa di garanzia. Per vincere con una risposta occorre che appartenga
all'intersezione di tutti gli A(h). Il [capitolo 20](2026-12-13-pertinenza-e-scelta.md)
mostra perché il controllo a coppie può ingannare. Con insiemi
{a,b}, {b,c}, {a,c}, ogni coppia ammette una scelta comune e la
terna nessuna. L'ignoto può rispondere a **ogni** scelta, anche se
nessuna coppia basta da sola a dimostrare l'impossibilità.

### Una partita intera in due mosse

Uso il [problema A del capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md).
Tre bit ignoti p, q, r. Se p vale zero la risposta è q, altrimenti è r.
Si possono leggere solo due bit. Ogni prima lettura elimina metà delle
otto situazioni. Quale scegliere?

- Se leggo q, l'ignoto può rispondere zero. Se poi leggo p può
  rispondere uno, lasciando libero r. Se invece leggo r può rispondere
  uno, lasciando libero p. In entrambi i casi può smentire qualunque
  risposta secca. Lo stesso vale cominciando da r per simmetria.
- Se leggo p, qualunque replica dell'ignoto mi dice **quale altra
  lettura costruire**. Con zero leggo q, con uno leggo r. Poi posso
  rispondere. Il terzo bit resta ignoto e non ha più una replica utile.

L'esito generato è una strategia condizionale. La proprietà decisiva
di p emerge confrontando i seguiti. La quantità iniziale di ignoranza
è identica per tutte le mosse. Qui abbiamo dato noi la formula e i tre
bit. Il salto ancora aperto consiste nel ricavare da un turno quali
differenze possano svolgere il ruolo di p.

### Che cosa dovrebbe generare la ricerca

La proposta diventa particolarmente interessante se una mossa può
**modificare la descrizione del problema**. Per esempio, collegare due
occorrenze che finora erano considerate separatamente, sostituire una
costante con una variabile condivisa, oppure riutilizzare l'uscita di
un passo come ingresso del successivo. Si può cercare tanto la prova
di oggi quanto una regola che produrrà prove domani. Sono obiettivi
diversi, con verifiche diverse.

Un limite preciso. Se due casi partono dallo stesso stato, ammettono
le stesse mosse, hanno gli stessi esiti visibili per ciascuna mossa e
ricevono le stesse valutazioni, la ricerca li tratta allo stesso modo
a qualsiasi profondità. La prova è per induzione sulla profondità.
L'uguaglianza vale alle foglie e risale da figli uguali. Con scelte
casuali resta uguale la distribuzione degli esiti. Per separarli basta
che fra le mosse possibili ce ne sia una che recuperi una differenza
conservata, anche se all'inizio il valutatore non la usa.

È il motivo per cui conta che [il testo originale](../../src/brain/99-registry.c#L7480)
resti accessibile. Dato il solo fatto sulla piastra, nessuna profondità
ricostruisce con certezza quale coda della frase lo accompagnasse.

## II. Che cosa prendere da Negamax

Negamax sfrutta il cambio di punto di vista fra due giocatori con
utilità opposte. Nel nostro problema ci sono almeno tre operazioni
diverse quando si risale dai figli al padre.

| Che cosa rappresentano i figli | Come risalire | Quando ci si può fermare |
|---|---|---|
| Modi alternativi di provare la stessa cosa | OR. Per l'esistenza basta un successo | Alla prima prova valida, se basta una prova |
| Premesse necessarie della stessa via | AND. Devono valere insieme, con legami compatibili | Alla prima premessa impossibile si può abbandonare quella via |
| Esiti possibili di un'osservazione | Se si chiede una garanzia, conta il peggiore fra gli esiti compatibili | Un solo esito dimostrato irrisolvibile impedisce la garanzia |

La terza riga è il punto di contatto più stretto con il gioco.
Fissato un numero di letture, possiamo persino usare Negamax alla
lettera nel gioco finito a due turni alterni. Chi cerca sceglie
l'osservazione, l'ignoto sceglie l'esito. Alla foglia assegniamo
vittoria o sconfitta in base alla possibilità di dare una risposta
garantita nel limite, cambiando il segno con il giocatore. La potatura
alfa-beta conserva il valore del gioco se i limiti sono validi.
Un limite di tempo del calcolatore può lasciare la partita indecisa.

Il [capitolo 59, §II](2026-12-13-dal-ragionamento-alla-kb.md)
contiene già la ricorrenza. Se una lettura costa uno e vogliamo
minimizzare le letture nel caso peggiore, la sua forma quantitativa è

```text
V(stato conclusivo) = 0
V(stato aperto) = 1 + min per mossa (max per esito possibile V(seguito))
```

Vale qui per osservazioni affidabili su un insieme finito di situazioni,
con mosse che restringono l'insieme e risorse comprese nello stato.
Se manca un piano garantito il valore è infinito. Un calcolo interrotto
lascia il valore ignoto. Per un obiettivo di costo medio servirebbe
giustificare la distribuzione degli esiti. Quando due premesse devono
essere verificate entrambe, il lavoro della seconda può dipendere da
quanto ha prodotto la prima. Prendere il massimo dei due costi può
sottostimare quel lavoro.

**Un taglio dimostrabile.** Ho già un piano che garantisce la risposta
in tre letture. Per una mossa rivale trovo un esito possibile che
richiede almeno altre due letture. Pagata la prima, la rivale costa
almeno tre nel caso peggiore. Se cerco un solo piano di costo minimo
posso smettere di esaminare quella mossa. Se voglio conoscere tutte
le mosse ottime devo conservare il pareggio. Se le due letture sono
solo una stima, posso spostare la mossa in fondo. Se cade la prova
del piano da tre, vanno riaperti i tagli che dipendevano da quel limite.

Il [capitolo 61](2026-12-13-formare-il-prossimo-passo.md) consente un
taglio ancora più ampio. Un gruppo dimostrato irrisolvibile a risorse
residue fissate esclude **tutte** le osservazioni che lo lasciano
indiviso a parità di risorse. Il [62](2026-12-13-scoprire-che-cosa-contare.md)
dice come controllare una misura del costo residuo. Si può cominciare
con quei limiti prima di avere una buona valutazione appresa.

## III. Un caso in cui occorre guardare due mosse avanti

Riprendo la [meridiana](2026-12-14-dove-si-perde-lo-gnomone.md).
Per isolare la ricerca immagino quattro descrizioni con uno stesso
prefisso che nomina una piastra. Vario il finale e la proprietà
richiesta. Chiedo se il finale aggiunga un valore per quella proprietà.
Suppongo fissati gli attacchi sintattici. Le quattro risposte sono
giudizi del lettore umano.

| Domanda | *and a gnomon* | *in the museum* |
|---|---|---|
| Quali parti sono nominate? | Sì | No |
| Quale luogo è nominato? | No | Sì |

**Modello ristretto.** Le uniche osservazioni disponibili rivelano,
una alla volta, la riga o la colonna. Si deve dare una risposta corretta
in ogni caso. Nessuna osservazione singola basta. Dopo una lettura
ogni esito lascia un sì e un no. La seconda lettura dell'altra coordinata
basta sempre. Il costo ottimo è dunque due. Con i quattro casi pesati
allo stesso modo, l'accuratezza massima passa da metà a metà e poi
a uno. Una potatura che richieda un miglioramento immediato elimina
**entrambe** le soluzioni al primo passo.

Che cosa ha generato la ricerca? Se le mosse ammesse sono soltanto
le due osservazioni, ha costruito un albero di decisione. Può ancora
aver memorizzato quattro risposte. Per ricavare una struttura riusabile
deve poter formare una relazione tra i due lati.

**Ipotesi da mettere alla prova.** Se la KB può descrivere con gli
stessi ruoli ciò che la domanda lascia aperto e ciò che la coda offre,
una mossa generale può unificare le due variabili di ruolo. La stessa
relazione funziona per un altro ruolo, a condizione che entrambe le
letture sappiano attribuirlo. I quattro casi da soli ammettono anche
una tabella di eccezioni. Non dimostrano che l'unificazione sia stata
scoperta, né che i ruoli siano disponibili. Ho fornito io sia gli
assi della tabella sia l'interpretazione corretta delle code.

## IV. Come distinguere una scoperta da una risposta preparata

Propongo di modellare la posizione come un insieme di richieste aperte,
prove parziali, alternative ancora compatibili, porzioni di testo
recuperabili e risorse. Una posizione successiva deve conservare anche
le ipotesi da cui dipendono le potature. Due stati con la stessa risposta
e fonti diverse possono comportarsi diversamente dopo un ritiro.

1. **Dare al generatore operazioni generali.** Partire dalle occorrenze
   che partecipano alla prova incompleta. Generare legami fra ruoli
   compatibili, composizioni e accessi alla memoria. Dichiarare quali
   possibilità vengono dalla KB e quali sono ancora suggerimenti nostri.
   Il [65](2026-12-13-la-dimensione-che-mancava.md) e il
   [66](2026-12-13-la-fila.md) forniscono famiglie candidate.
2. **Separare la guida dalla prova.** Approfondire per limiti crescenti.
   Usare precedenti ed esiti per scegliere l'ordine. Per scartare
   definitivamente chiedere un'incompatibilità, un limite valido o
   una dominanza dimostrata. Registrare ciò che resta inesplorato.
3. **Controllare ciò che è nato.** Una prova risolve il turno. Uno
   schema generalizzato resta un'ipotesi. Chiedere quale caso distingue
   quello schema da una scorciatoia e da dove venga il giudizio. Una
   conferma ottenuta riusando la stessa regola sarebbe circolare.
4. **Cercare il trasferimento.** Su una famiglia riservata verificare
   se il sistema costruisce il legame con meno aiuto, a parità di
   correttezza e risorse. Ritirare il contributo preciso e vedere quali
   conclusioni sopravvivono. Contare separatamente il costo di trovare
   il piano e quello di eseguirlo.

**Che cosa rimane di una vittoria.** Conservare il piano, le ipotesi
che lo rendevano valido e il controesempio che ha fatto abbandonare
la scorciatoia. Anche quando cade la prima convinzione, aver imparato
quale differenza cambia la risposta è un progresso della comprensione.
Se si ammettono solo le alternative che la teoria di partenza sa già
descrivere, la vittoria vale entro quella teoria. Un caso reale
incompatibile deve poter riaprire anche lo spazio delle alternative.

**Prima domanda per la fase 2.** Qual è la sequenza più breve di mosse
già giustificabili nella KB che mette in relazione la richiesta e il
tratto non spiegato? Se la difficoltà è l'ordine di mosse possibili,
la profondità può risolverla. Se manca proprio la mossa, bisogna
spiegare come formarla da operazioni più elementari. Se manca il
criterio per riconoscere una soluzione, la ricerca può perfino
ottimizzare il difetto del banco del capitolo 70.
