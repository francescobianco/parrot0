# 80. Come avanza la frontiera della IR

**Perché leggere una frase sull'acciaio può cambiare ciò che parrot0
riesce a fare con una frase già letta su Einstein?**

Il tentativo su Einstein è rimasto in sospeso. Nel tentativo
sull'acciaio si ripresenta lo stesso ostacolo. Accostando i due casi
si può costruire un modo di leggerli e usarlo subito. È il punto del
[circuito dinamico](2026-11-15-circuito-dinamico.md) che interessa qui.
Come fa il risultato di una mossa a cambiare le mosse successive
**dentro lo stesso ragionamento**?

> **Precisazione di F., 15 dicembre 2026.** Fra le forme dell'ignoto
> c'è la frontiera della rappresentazione interna (IR). Vi si trovano
> cose ancora da battezzare e cose che hanno pochi collegamenti con
> quanto è già noto. La ricerca può incorporare una parte di questa
> frontiera nella conoscenza e, proprio così, raggiungere una nuova
> frontiera. Nelle occasioni in cui questo accade potremmo trovare
> regolarità sufficienti a orientare la ricerca con una funzione.
>
> **Statuto.** Riprendo due esperienze d'archivio e le clausole a
> `0eb9549e`. Dal §II sviluppo l'ipotesi. La funzione proposta nel §V
> è una candidata da confrontare con altre. Nessuna nuova misura.

## I. Un circuito che cambia già in parrot0

Nel [dialogo del 25 settembre](../labs/l3/I5/strumenti.p0t#L11)
il maestro dice *Einstein was born in Ulm* e riformula con
*in other words, his Geburtsort is Ulm*. Alla domanda sul *Geburtsort*
di Napoleone manca ancora la risposta. Un'altra nascita, quella di
Galileo, lascia la situazione aperta. Poi arriva *Steel is made of
iron*, seguito da *in other words, its Werkstoff is iron*.

Nel [resoconto sulla KB completa](../plans/l3-upgrade.md#L2849),
alla domanda su Napoleone ora arriva *Ajaccio*. Poi il maestro passa
a una terza relazione. Dice che la Francia confina con la Spagna e
riformula con *in other words, its Nachbar is Spain*. Questa volta
basta il primo tentativo. Alla domanda *What is the Nachbar of Italy?*
fra le risposte compare *Austria*.

Possiamo seguire il cambiamento nel Prolog-like.

1. [Il primo tentativo](../../kb/core/contact.p0#L726) conserva la
   relazione riconosciuta, gli individui e le parole rimaste senza
   spiegazione. Nel primo caso restano *words* e *Geburtsort*.
2. [Il confronto](../../kb/core/contact.p0#L761) con un tentativo su
   un'altra relazione isola la parte comune. Tolta *words*, rimane
   una parola da ciascun lato. È una ragione per provare a leggere
   *words* come parte del modo di presentare la relazione.
3. [Nello stesso passaggio](../../kb/core/contact.p0#L773) la KB
   registra l'ipotesi con le sue origini e rilegge i due tentativi.
   Gli episodi nati così conservano la via usata.
4. [Al prossimo ingresso](../../kb/core/contact.p0#L335) cambia già
   il calcolo di quali parole restano da spiegare. Per questo la frase
   sui confini può riuscire al primo tentativo.

È cambiato **che cosa il lettore prende in esame per imparare**.
L'autore ha predisposto il confronto fra relazioni diverse e la
condizione di una parola residua per lato. Il sistema ricava dai casi
quale materiale riusare. Qui ha ricavato `words`. Attribuirgli la
comprensione generale della locuzione *in other words* andrebbe oltre
il risultato.

Nel [secondo dialogo](../labs/l3/H1/riferimento.p0t#L10) si vede
l'altra possibilità. La KB [percepisce già](../../kb/core/contact.p0#L324)
la ripetizione di due parole diverse. Inizialmente soltanto pronomi
e possessivi sono ammessi come indizi di riferimento in questo
circuito. Due casi su relazioni diverse possono
[far entrare quella percezione](../../kb/core/contact.p0#L877) fra le
condizioni che ammettono episodi futuri. In una storia separata, due
coincidenze ingannano il lettore. [Le smentite](../plans/l3-upgrade.md#L3091)
tolgono infine credito a quella via. La ripresa con un pronome funziona
ancora. Il [63, §VI](2026-12-13-ricordare-per-correggersi.md#vi-risalire-da-un-circuito-già-descritto-in-parrot0)
ricostruisce anche i limiti di questa attribuzione del credito.

## II. L'ignoto che si può già indicare

Nella [ricerca profonda](2026-12-14-ricerca-profonda.md) l'ignoto
può opporre una situazione compatibile che smentisce la mia risposta.
Per farlo devo già saper rappresentare la differenza fra due situazioni.
La precisazione di F. porta la ricerca un passo prima. **Che cosa
incontro quando quella differenza deve ancora prendere forma?**

| Che cosa posso già indicare | Che cosa resta da costruire |
|---|---|
| Una porzione della fonte, con il suo indirizzo | Un'identità che permetta di ritrovarla in un'altra lettura |
| La parte comune a tentativi rimasti in sospeso | Una relazione che ne spieghi l'uso e si possa provare altrove |
| Una distinzione che la KB sa già fare | Un legame che la porti alla decisione in cui serve |
| Una conclusione che dipende da una sola origine | Un riscontro indipendente, se occorre poter contare su quella conclusione anche dopo un ritiro |

Il [71](2026-12-14-il-confine-mobile.md) dava un indirizzo al *naro*
prima di conoscerne la funzione. Possiamo fare lo stesso con una
relazione. Conserviamo le occorrenze che dovrebbe collegare e il
passo che ne avrebbe bisogno. Due tentativi possono così riferirsi
alla stessa lacuna prima che qualcuno sappia darle un nome.

Il confine passa **fra un dato e uno dei suoi usi**. Il nome
`repeated_name` esisteva già quando mancava la via per usarlo.
All'inverso, una composizione ancora senza nome nella lingua del
maestro può già fornire un risultato al passo seguente. E la stessa
cosa può essere ben conosciuta per un uso e quasi isolata per un altro.

Si può cercare il contatto dai due lati. Partendo dall'impegno,
si risale a una premessa che nessuna via trovata riesce a soddisfare.
Partendo da una traccia, si cercano le premesse che potrebbero usarla.
Quando i due percorsi si incontrano si ha una **mossa candidata**.
Se le altre condizioni reggono insieme, si è guadagnato **un uso
giustificato in quel caso**. Per generalizzarlo occorre ancora
stabilire quali variazioni tolleri e quali origini lo sostengano.
Un ritiro può riportare alla frontiera quel solo uso.

Distinguerei anche ciò che rimane fuori dalla portata attuale. Se
due storie richiedono risposte diverse e ogni fonte accessibile le
presenta nello stesso modo, ricombinare quelle letture lascia intatta
la difficoltà. Possiamo aver individuato quale riscontro ci manca.
Per ottenerlo servirà una nuova occasione di osservare.

## III. Una mossa cambia la costruzione in corso

Il [58, §3](2026-12-13-teoria-a-livelli.md#come-nasce-un-circuito-in-un-caso-nuovo)
proponeva di far rientrare il risultato di un passo fra le premesse
del successivo. Il salto del [72](2026-12-14-il-generatore-delle-mosse.md)
è farvi rientrare **anche la costruzione che lo ha prodotto**.
Seguiamo un ramo del ragionamento sulla [meridiana](../../tests/fixtures/prose/ladder/r150.txt).
Assumo risolto il riferimento di *it* e mantengo la restrizione
*in the narrowest sense*. Le modifiche vivono nell'ipotesi del ramo.

**Primo confine.** In *it consists of a flat plate and a gnomon*
la [lettura diretta](../../kb/core/input-structure.p0#L597) cerca il
soggetto e l'oggetto partendo dallo stesso nodo `V` del verbo.
La preposizione ferma la ricerca dell'oggetto. Cambiare il valore di
`V` sposterebbe insieme entrambe le ricerche.

**Prima trasformazione.** Si separano i due usi. Dalla radice del
verbo e dalla parola vicina si può provare a ricavare il nodo `Z`
di *of*. Il [frammento chiamato provvisoriamente `u`](2026-12-14-il-generatore-delle-mosse.md#come-si-ricava-la-firma-della-nuova-relazione)
esprime quel legame. Ora si può cercare il soggetto da `V` e
l'oggetto da `Z`. In questa variante diventano disponibili insieme
la meridiana e la piastra. Si è conservata la ragione per cui altrove
una preposizione può fermare la lettura diretta.

**Il passo che si apre in questo ramo.** Il risultato ha la forma
della premessa che la [coordinazione](../../kb/core/input-structure.p0#L610)
attende. Nello stesso ramo si può provare a raggiungere lo gnomone.
Ora è sensata un'obiezione nuova. Se al posto di *and* ci fosse *or*,
avremmo ancora gli stessi due nomi. Potremmo ancora attribuire
entrambi come parti? La [proiezione sui due oggetti](../../kb/core/input-structure.p0#L976)
lascia cadere l'identificatore del connettivo. La
[lettura grammaticale](../../kb/core/english-grammar/reading.p0#L190)
può distinguerne il valore. La lacuna è nel collegamento fra le due.

**Seconda trasformazione.** Il [73, §III](2026-12-14-la-contromossa-dell-ignoto.md#iii-una-contromossa-che-cambia-il-generatore)
fa riapparire il problema dentro il connettivo. Il nodo che segue il
primo gruppo è anche quello che precede il secondo. In *as well as*
questi due usi spettano a occorrenze diverse di *as*. Si possono
separare, cercare una lettura che leghi i due estremi e far passare
insieme l'intervallo e il valore grammaticale. Anche la portata di
quella lettura resta da giudicare. *Or rather* basta a mostrare perché
fermarsi al primo token può essere prematuro.

La frontiera si è spostata due volte. Un primo legame ha reso
raggiungibile una premessa. Il seguito ha poi rivelato che un altro
legame, sufficiente per produrre due nomi, era insufficiente per
decidere che cosa affermarne. **Insieme alle mosse disponibili
possono crescere anche le obiezioni che sappiamo formulare.**

C'è un passaggio ancora più diretto nel [72, §VIII](2026-12-14-il-generatore-delle-mosse.md#quando-la-mossa-nuova-diventa-a-sua-volta-modificabile).
La stessa `u` si può provare su *grow in*. In [*grows mainly in*](../../tests/fixtures/prose/ladder/r140.txt)
la parola adiacente è *mainly*. Ora la ricerca può riaprire **dentro
`u`** il punto da cui parte la ricerca del vicino. Nel linguaggio
del 72, `T` indica la frase, `R` la radice verbale, `M` il nodo del
modificatore. Si vede esattamente quale argomento cambia.

| Passo | Legame provato | Che cosa arriva al seguito |
|---|---|---|
| *grow in* | `u(T,V,R,Z)` | Dal vicino di *grow* si ricava `Z`, il nodo di *in* |
| *grows mainly in* | `u(T,V,R,Z)` | Il vicino di *grows* è *mainly*. Questa via si ferma |
| Nello stesso tentativo, dopo aver riconosciuto il modificatore | `u(T,M,R,Z)` | Si usa ancora la radice di *grows* e si trova *in* accanto a *mainly* |

Per trovare *in* ora basterebbe restituire `Z`. Se il seguito deve
anche stabilire se il testo escluda altri ambienti, conviene conservare
`M`. La variante *grows only in* arriverebbe allo stesso `Z` lasciando
da verificare la portata di *only*. Così il passo appena costruito
può cambiare ancora, questa volta in ciò che restituisce.

## IV. Quale regolarità cercare sulla frontiera

Per accostare questi tentativi si possono lasciare da parte le parole
e i nomi delle relazioni. Si conservano l'origine di un valore,
gli usi che lo ricevono e il punto in cui uno di essi fallisce o
confonde due casi. La KB espone già [dove ricorre una variabile](../../kb/core/clause-content.p0#L60).
Resta da legare quei posti ai valori di un tentativo anche fallito,
come spiega il [quaderno del 78](2026-12-14-conti-del-78.md#e-fin-dove-arriva-la-kb).

| Valore condiviso | Che cosa conviene provare a conservare | Che cosa conviene provare a variare |
|---|---|---|
| Nodo del verbo | Dove cercare il soggetto | Dove cominciare la ricerca dell'oggetto |
| Nodo del connettivo | Estremo a cui arriva il primo gruppo | Estremo da cui riparte la ricerca del secondo |
| Inizio della ricerca in `u` | Identità dell'operatore | Punto da cui cercarne la particella |

La regolarità candidata è questa. **Se un valore serve in più
posti, provare a conservare gli usi riusciti e a sostituire negli
altri l'identità obbligata con una relazione da cercare.** Il
seguito della prova dovrà dire se la sostituzione regge. Nel 73
anche la variabile della lingua si ripete come quella del connettivo.
Il conteggio delle occorrenze suggerisce dove guardare e produce
anche questa rivale. Per preferire un punto occorre vedere che cosa
diventa possibile a valle.

Il [78, §II](2026-12-14-quando-la-ricerca-impara.md#ii-quando-una-mossa-deve-cambiare-il-circuito)
dà una ragione per investire nella modifica. Se a un passo arrivano
gli stessi ingressi in due casi che richiedono uscite incompatibili,
ogni calcolo deterministico sui soli ingressi attuali fallisce in
almeno uno. La ricerca può risalire al punto in cui la differenza
era ancora disponibile. Se quel passo decideva **quale esperienza
cercare**, cambiare i suoi ingressi può modificare il modo di imparare.

Il [79](2026-12-14-il-motore-della-volonta-interiore.md) aggiunge la
ragione per farlo adesso. Una rettifica può far mancare il sostegno
a un consiglio su cui qualcuno conta ancora. Ritirare quel piano può
lasciare identica la zona poco collegata della IR e togliere la ragione
per occuparsene subito. La frontiera offre lavoro possibile. Gli
impegni e le conseguenze attese ne cambiano la priorità.

Può bastare anche un'occasione. Nella storia del §I nessuno,
parlando di acciaio, ha ripetuto la domanda su Napoleone. La nuova
frase offre un confronto prima impossibile. Riconoscere che una
fonte appena incontrata può sbloccare un tentativo conservato è
una via concreta verso l'[iniziativa del 79](2026-12-14-il-motore-della-volonta-interiore.md#vii-da-dove-viene-il-primo-impegno).

## V. Che cosa potrebbe misurare una funzione

La difficoltà è che **non conosciamo il denominatore**. Quante
relazioni restano da scoprire nella IR, comprese quelle che ancora
non sappiamo formulare? Posso però osservare dove una prova arriva,
quali usi rimangono in sospeso e che cosa accade loro quando cambia
un legame. Qui vedo il margine quantitativo suggerito da F.

### Quali collegamenti vale la pena esplorare?

Per una conclusione già sostenuta si può riprendere la robustezza
dei capitoli [31](2026-12-13-correggere-il-modo-di-imparare.md)
e [44](2026-12-13-titolo-e-robustezza.md).
Su una famiglia finita di prove positive, quante origini distinte
devo ritirare come minimo perché cadano tutte le vie note? Molte
derivazioni possono dipendere dalla stessa frase. Un riscontro
indipendente può cambiare questa misura lasciando identica la
risposta. Per un uso ancora privo di prova osserverei invece in
quante famiglie di tentativi ricompare lo stesso ostacolo, tenendo
distinte le origini dalle riletture di uno stesso episodio.

Un confronto più selettivo viene dagli [ostacoli del 61](2026-12-13-formare-il-prossimo-passo.md).
Prendo i gruppi minimi di casi che arrivano indistinguibili a una
decisione e per i quali, con le risorse residue, manca un seguito
comune ammissibile. Per una mossa `m` conto **quanti di questi gruppi
rimangono interi al primo uso del nuovo legame**. Un gruppo si divide
se almeno due dei suoi membri consegnano al seguito valori diversi.
Una distinzione registrata altrove nella IR non cambia il conto.

Nel [78, §VIII](2026-12-14-quando-la-ricerca-impara.md#viii-una-previsione-che-si-può-perdere)
le due osservazioni dividono le stesse tre situazioni in due più una.
Per la richiesta `G` la prima lascia insieme due casi che richiedono
risposte diverse. Per `G′` si inverte il giudizio. Tutti i collegamenti
disponibili sono rimasti gli stessi. È cambiato quale gruppo costituisce
un ostacolo. È un motivo per preferire questa misura al solo numero
dei collegamenti.

Il criterio esatto del 61 richiede una famiglia finita coperta,
osservazioni deterministiche e gli stessi mezzi residui. Se la
mossa aggiunge un'operazione, può diventare risolvibile anche un
gruppo rimasto intero. Occorre allora riesaminare i seguiti con
l'operazione nuova. Se ignoro l'esito di una prova, lascio aperto il
giudizio. Registro a parte gli ostacoli **nuovi** che la mossa ha
reso formulabili. Confonderli con i precedenti penalizzerebbe proprio
chi si è accorto per primo di una distinzione trascurata.

### Che cosa ha permesso di imparare la mossa?

Per giudicare la previsione dopo aver visto i seguiti propongo un
confronto. Dalla stessa posizione `S` si provano `m` e una scelta
di riferimento `m₀`. Fissiamo un insieme `E` di storie tenute fuori
dalla formazione, un limite di lavoro `B` e pesi non negativi `w`
con somma uno. Ogni storia specifica l'impegno, le fonti accessibili
e un criterio indipendente per giudicare l'esito.

```text
V_B(S, m, E) = Σ_{e ∈ E} w(e) · riuscita_B(S, m, e)
Δ_B          = V_B(S, m, E) − V_B(S, m₀, E)
```

`riuscita` vale uno se il sistema mantiene l'impegno entro il limite
e può giustificarlo, zero negli altri casi giudicabili. Si annotano
separatamente errori e sospensioni. Se manca un riscontro, si può
lasciare il suo contributo fra zero e il peso della storia. Il
confronto può così rimanere indeciso. In ogni ramo si paga anche il
lavoro per cercare, costruire e usare i legami. Si conservano i casi
guadagnati e perduti anche quando nella somma si compensano.

Distinguerei due momenti, riprendendo gli
[appunti sul valore del confine mobile](2026-12-14-appunti-campionamento-funzione-di-valutazione.md#7-la-proprietà-più-sottile-il-valore-del-confine-mobile).

- **Oggi.** Suppongo che due lettori abbiano conservato gli abbinamenti
  già acquisiti con le loro origini. Entrambi rispondono *Ajaccio*
  e *sand*. Soltanto il secondo riusa come strumento la parte comune
  ai due tentativi. Su quelle domande pareggiano. La domanda su
  Napoleone era già comparsa e serve da controllo della memoria.
- **Dopo un'occasione nuova.** Entrambi ricevono la stessa frase su
  Francia e Spagna, senza istruzioni aggiuntive. Si chiede poi il
  vicino dell'Italia usando il nome appena incontrato. Qui può
  emergere quanto la prima trasformazione abbia reso più facile
  **imparare ancora**. Il primo lettore è un termine di confronto
  proposto qui. Il banco storico documenta il secondo percorso.

Il conto degli ostacoli può servire a **ordinare** le mosse.
Il vantaggio `Δ_B` può giudicare quell'ordine su altre famiglie,
includendo il costo del conto stesso. Se anticipare le mosse che dividono più ostacoli
lasciasse sistematicamente meno occasioni di riuscita, converrebbe
riaprire la prova che ci ha fatto scegliere quell'indizio. È il
ritorno del 78 sul metodo stesso.

## VI. Una trappola per la ricerca

Immaginiamo due modifiche separate. Una conserva il valore grammaticale
di *and* e *or* nella prova della coppia. L'altra rende la conclusione
sensibile a quel valore. Supponiamo che manchino altre vie per
recuperarlo e che la portata sia stata stabilita indipendentemente.

| Che cosa cambia | Il seguito può distinguere l'elenco dall'alternativa? |
|---|---|
| Si conserva il valore, ma il seguito legge solo i nomi | No |
| Il seguito sa usarlo, ma riceve solo i nomi | No |
| Il valore arriva al punto che sa usarlo | Sì, nelle condizioni dichiarate |

Giudicata soltanto dalla risposta immediata, la prima modifica può
valere zero. **Potarla per questa ragione può eliminare la via che
avrebbe cambiato il circuito.** È una situazione in cui vale la pena
seguire la costruzione almeno fino al primo uso del risultato.
La profondità utile dipende dai collegamenti che occorre ancora fare.
Una stima bassa può orientare l'ordine di visita. Per escludere il
ramo servirebbe un limite valido anche sui suoi seguiti.

**Una previsione che può fallire.** Torniamo ai due lettori del §V.
Prima del turno su Francia e Spagna sospendiamo soltanto il riuso
di `words` nel calcolo del residuo. Manteniamo gli episodi precedenti,
le origini e il tempo disponibile. Prevedo che la risposta su
Napoleone sopravviva e che la prima acquisizione di *Nachbar* con
*in other words* perda il vantaggio. Come controllo, in una storia
parallela si può proporre la stessa relazione in una formulazione
in cui resta da spiegare soltanto *Nachbar*. Lì la sospensione
dovrebbe essere ininfluente. Se basta ripetere il ragionamento allo
stesso costo, manca il vantaggio attribuito alla trasformazione.

**Il passo ancora aperto.** I due dialoghi del §I hanno un criterio
di formazione predisposto. Nel §III abbiamo scelto noi quale ramo
seguire. Per avvicinarci alla [missione](../../TODO_TEORY.md#missione)
serve una traccia in cui, a partire dai propri tentativi, parrot0
ritrovi una differenza perduta e costruisca il collegamento che la
porta al primo uso, senza ricevere dall'autore né il punto da aprire
né il nome della relazione. Quale traccia minima di un tentativo
interrotto permetterebbe di generare, insieme alla mossa, anche
l'obiezione che può farla scartare?

Il [capitolo 81](2026-12-15-che-cosa-salvare-di-un-tentativo.md)
prova a ricavare entrambe cambiando il seguito a cui si consegna
la parte riuscita di un tentativo.
