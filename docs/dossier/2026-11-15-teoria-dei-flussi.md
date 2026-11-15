# Teoria dei flussi — un quadro per la costruzione della cognizione

> **Statuto.** Questo documento è teoria, non piano e non codice. Non propone
> misure, banchi o interventi: propone **concetti, principi e un ordine di
> costruzione**, da cui un piano potrà essere derivato dopo. Nasce da una
> correzione di F. (15 novembre 2026): *«siamo in un regime in cui nessuna
> misura può accorciare la distanza dal nostro obiettivo; il problema è
> concettuale; quello che manca è una teoria generale della costruzione della
> cognizione e del ragionamento attraverso flussi. Gli LLM dimostrano di averli
> … il tuo difetto è pensare a un problema di coding in cui attraverso segnali
> di rinforzo costruire le parti mancanti»*.
>
> **Che cosa è evidenza e che cosa è congettura.** Il §2 riporta ciò che la
> ricerca sui circuiti ha osservato dentro modelli veri, con le fonti e i loro
> limiti dichiarati. I §3–§4 sono **definizioni e principi miei**, astratti da
> quell'evidenza. I §5–§8 sono **congettura**: coerente, argomentata, non
> dimostrata. Ogni passaggio dice a quale dei tre livelli appartiene.
>
> **Rapporto con il dossier della sessione.** Il dossier
> `2026-11-15-paradigma-automiglioramento.md` descrive un ciclo
> (attesa → lettura → residuo → mossa → …). Questa teoria sta **sotto** quel
> ciclo: dice di che cosa è fatto il mezzo in cui un ciclo simile può esistere
> senza che qualcuno lo scriva. Dove i due testi divergono, vale questo.

---

## 1. Perché la ricostruzione incrementale non converge

Prima della teoria positiva serve il risultato negativo, perché è ciò che
giustifica il cambio di livello. Lo enuncio come tre proposizioni.

### 1.1 Il comportamento sottodetermina il meccanismo

Ogni comportamento osservabile — a questo ingresso, questa uscita — è
riproducibile da una **scorciatoia**: una regola che va dall'ingresso intero
all'uscita intera. Una scorciatoia è sempre la descrizione più corta di *un*
comportamento. Un sistema costruito chiedendogli comportamenti, uno alla volta,
riceve a ogni passo la pressione più forte verso la soluzione più corta per
quel passo: la scorciatoia.

Questo non è un difetto di disciplina. È una proprietà del segnale: **qualunque
segnale definito sul comportamento è soddisfatto a costo minimo da una
scorciatoia.** Un test verde, un giudizio di un modello, un punteggio, una
conversazione riuscita: tutti premiano l'arrivo, nessuno vede il percorso.

### 1.2 Le scorciatoie non compongono

Lo spazio dei comportamenti linguistici è un prodotto di fattori (che cosa si
chiede × di che cosa × in quale contesto × con quale forma × a quale
profondità). Una scorciatoia copre un **punto** del prodotto; un meccanismo
condiviso copre un **fattore**. Con *n* fattori di *k* valori, i punti sono
*kⁿ* e i fattori *n·k*. Un sistema di scorciatoie insegue una quantità
esponenziale con aggiunte lineari: è, alla lettera, *il compendio mai colmabile
di limiti non superati*.

Che cosa distingue un LLM non è che non abbia scorciatoie — le ha, e convivono
con i circuiti (§2, fatto 5). È che la **maggior parte della sua competenza sta
in percorsi condivisi**, e quindi copre fattori.

### 1.3 La condivisione non è una virtù: è l'effetto di una strozzatura

Questa è la proposizione che conta. In un trasformatore la condivisione non è
scelta: è **imposta dal substrato**.

- C'è **un solo mezzo**: ogni componente legge e scrive nello stesso spazio
  (§2, fatto 1). Non esistono canali privati fra due componenti.
- Lo spazio è **stretto**: molte più cose da rappresentare che dimensioni
  disponibili. Ogni rappresentazione deve convivere con le altre.
- Gli stessi pesi operano **su ogni posizione**. Un'operazione non può essere
  scritta per un caso: esiste per tutti i luoghi o per nessuno.
- Le operazioni disponibili sono **due specie** (§3.3). Tutto ciò che il
  sistema impara deve essere espresso come loro composizione.

Sotto questi vincoli una scorciatoia costa: occupa capacità che servirebbe ad
altro. Un percorso condiviso si ripaga su molti casi. L'apprendimento per
gradiente non «preferisce» generalizzare: **non ha abbastanza spazio per non
farlo**.

Un substrato simbolico aperto è l'opposto. Una regola nuova, un predicato
nuovo, una forma nuova non costano niente e non sottraggono niente: lo spazio è
illimitato, i canali privati sono gratuiti. La scorciatoia è sempre
disponibile, sempre più corta, e non ha costo d'opportunità. **In un substrato
senza strozzatura la convergenza verso meccanismi condivisi non ha nessuna
forza che la produca.**

### 1.4 Conseguenze

1. La scommessa fondativa di `PRINCIPLES.md` — che ricostruire il
   comportamento in modo asintotico costringa a ricostruire la struttura — vale
   **solo se il substrato costringe alla condivisione**. Senza quella
   costrizione l'asintoto non c'è: ogni giro produce un comportamento in più e
   nessuna struttura in più. Non è un fallimento d'esecuzione; è la previsione
   della proposizione 1.3.
2. Le regole che il progetto si è dato per disciplina — «motorizza la classe»,
   «cerca il motore esistente», «una porta in C, le forme in KB», «astrai fino
   al punto fisso» — sono tutte tentativi di **simulare a mano la
   strozzatura**. Funzionano finché qualcuno le applica e cedono quando non
   guarda, perché niente nel substrato le rende necessarie.
3. Nessuna misura accorcia la distanza, e la ragione è la 1.1: una misura è un
   segnale sul comportamento, e il comportamento si soddisfa con scorciatoie.
   Misurare meglio seleziona scorciatoie migliori.
4. Ciò che serve non è quindi sapere *quali comportamenti mancano*, ma **quale
   mezzo, con quali vincoli, rende i percorsi condivisi l'unico modo di
   esistere di una competenza**. Questa è la domanda della teoria.

---

## 2. Che cosa si sa dei flussi dentro un LLM

Una precisazione rispetto alla premessa di F.: a livello di circuiti
un'evidenza **esiste**. È parziale, è ottenuta su pochi casi, e non dà una
procedura di ricostruzione; ma dà la **forma**, ed è l'unico materiale empirico
su cui una teoria dei flussi può poggiare. I suoi autori sono espliciti sui
limiti: i casi studiati sono «prove di esistenza», gli strumenti danno una
lettura soddisfacente per circa un quarto dei prompt provati, e il modello
sostitutivo usato per tracciare «cattura in modo incompleto e imperfetto
l'originale» (Anthropic 2025).

**Fatto 1 — Un mezzo unico, lineare, in cui tutti leggono e scrivono.** Il
canale residuo è la somma dell'ingresso e di tutte le uscite precedenti. Ogni
componente *legge* per proiezione da quel canale e *scrive* aggiungendovi il
proprio risultato. Le teste di attenzione operano in parallelo e in modo
indipendente; i loro contributi si sommano. Il canale in sé non elabora:
trasporta (Elhage et al. 2021).

**Fatto 2 — Due specie di operazione.** L'attenzione **sposta** informazione
da una posizione a un'altra, scegliendo da dove in base a una corrispondenza di
contenuto fra ciò che la destinazione cerca e ciò che la sorgente offre. Gli
strati densi **trasformano sul posto**: dato ciò che c'è in una posizione, vi
aggiungono ciò che vi è associato (Elhage et al. 2021).

**Fatto 3 — Il richiamo di un fatto è un flusso in tre passi, non una
consultazione.** Per «Beats Music is owned by → Apple»: (a) *arricchimento del
soggetto* — negli strati iniziali la rappresentazione sull'ultimo token del
soggetto si riempie dei suoi attributi, **prima che qualcuno li chieda**; (b)
*propagazione della relazione* — l'informazione su che cosa si chiede arriva
alla posizione finale; (c) *estrazione dell'attributo* — la posizione finale
interroga il soggetto arricchito e ne estrae l'attributo giusto, tipicamente
con teste di attenzione (Geva et al. 2023).

**Fatto 4 — Il ragionamento a più passi materializza l'intermedio.** Per «la
capitale dello stato che contiene Dallas» il modello attiva internamente una
rappresentazione di *Texas* e da quella arriva ad *Austin*; sostituendo le
caratteristiche di *Texas* con quelle di un altro stato, l'uscita diventa la
capitale corrispondente (Anthropic 2025).

**Fatto 5 — Il percorso composto convive con la scorciatoia.** Nello stesso
caso gli autori osservano un ragionamento a due passi «genuino» che *coesiste*
con un ragionamento «scorciatoia» (Anthropic 2025). I due contribuiscono
insieme all'uscita.

**Fatto 6 — Vie parallele per lo stesso risultato.** Nell'addizione il modello
calcola il risultato a precisione grossolana *in parallelo* con il calcolo
della cifra delle unità, e poi ricombina. La spiegazione che il modello dà del
proprio metodo **non corrisponde** a questo processo (Anthropic 2025).

**Fatto 7 — Operazione, operando e lingua sono fattori separati.** Nel caso
degli antonimi in più lingue il calcolo si scompone in *operazione*
(antonimo), *operando* (piccolo), *lingua*: operazione e operando sono in larga
parte indipendenti dalla lingua, che interviene soprattutto in ingresso e in
uscita (Anthropic 2025).

**Fatto 8 — Il non rispondere è il default; rispondere è un'inibizione.** Il
modello contiene circuiti «di default» che lo portano a declinare; le
caratteristiche di *entità nota* e *risposta nota* li **inibiscono**.
L'allucinazione è un guasto di questa inibizione: riconoscere un nome attiva
«so rispondere» anche quando il fatto specifico manca (Anthropic 2025).

**Fatto 9 — Il bersaglio viene scelto prima del percorso.** Scrivendo versi in
rima il modello attiva caratteristiche delle parole candidate per la fine del
verso **prima di scriverlo**; sopprimendo o iniettando quella parola, il resto
del verso si riorganizza per arrivarci (Anthropic 2025).

**Fatto 10 — Il contesto fa da programma.** Schemi presenti nel testo vengono
completati per copia strutturale (le «teste di induzione»: dopo *A B … A*,
predire *B*), e pochi esempi producono una rappresentazione compatta del
compito che condiziona l'elaborazione successiva (Olsson et al. 2022; Todd et
al. 2023). *(Citati a memoria: non riverificati in questa sessione.)*

**Ciò che l'evidenza non dà.** Non dà l'inventario dei circuiti, né il modo in
cui si formano, né una garanzia che i meccanismi osservati valgano fuori dai
casi studiati. Dà dieci forme. La teoria che segue è l'astrazione di quelle
forme, e non pretende di più.

---

## 3. Le definizioni

### 3.1 Campo

Il **campo** è il mezzo unico in cui sta tutto ciò che il sistema sta
elaborando adesso. Non è una memoria e non è un programma: è lo stato corrente
del lavoro. Ha tre proprietà che lo definiscono.

- *Unicità.* Non esiste un secondo mezzo. Due operazioni comunicano solo
  scrivendo nel campo e leggendo dal campo.
- *Additività.* Scrivere è aggiungere. Nessuna operazione cancella ciò che
  un'altra ha scritto; può solo aggiungere qualcosa che lo contrasta (§3.4).
- *Località.* Tutto ciò che è nel campo sta **in un luogo** (§3.2).

### 3.2 Luogo

Un **luogo** è un punto del campo a cui l'informazione si attacca. In un
trasformatore è una posizione della sequenza. Astratto dalla sequenza, un
luogo è **un'occorrenza di qualcosa nel discorso**: una parola detta, un
sintagma, una cosa nominata, una proposizione, una domanda.

Due specie di luogo contano più delle altre.

- Il **luogo pieno**: qualcosa è stato detto, e attorno ad esso si accumula
  ciò che se ne sa.
- Il **luogo aperto**: un punto in cui *manca* qualcosa. L'ultima posizione di
  una sequenza è il luogo aperto per eccellenza — è il posto di ciò che viene
  dopo. Una domanda apre un luogo; una frase interrotta apre un luogo; un
  pronome è un luogo aperto sul passato.

Il problema del legame — *di che cosa* è questo attributo — non richiede un
meccanismo: è risolto dal fatto che ogni informazione sta in un luogo.

### 3.3 Le due operazioni

**Arricchire.** Un'operazione *sul posto*: dato ciò che un luogo contiene, vi
aggiunge ciò che vi è associato. Non guarda altrove. È **anticipata**: avviene
perché il luogo c'è, non perché qualcuno ha chiesto. È il verso in cui la
memoria entra nel campo.

**Instradare.** Un'operazione *fra due luoghi*: porta informazione da una
sorgente a una destinazione. La scelta di *quale* sorgente avviene per
corrispondenza fra un **bisogno** espresso dalla destinazione e un'**offerta**
espressa dalla sorgente. Bisogno e offerta non sono i contenuti dei luoghi:
sono *viste* su quei contenuti, e quali viste si corrispondano è ciò che un
instradamento sa.

Tutto il resto — ricordare, riferirsi, confrontare, dedurre, pianificare — è
**composizione di queste due**.

### 3.4 Sostegno e contrasto

Ciò che sta in un luogo non è vero o falso: è **più o meno sostenuto**. Più
operazioni possono scrivere la stessa cosa (convergenza) o cose incompatibili
(concorrenza). Un'operazione può scrivere *contro* qualcosa: è l'**inibizione**.
Nel campo le alternative **convivono**; nessuna è eliminata finché non si
legge l'uscita.

### 3.5 Profondità e rientro

Il campo viene attraversato più volte: ogni passaggio legge ciò che i
precedenti hanno scritto. La **profondità** è il numero di passaggi, ed è
**finita**. Un calcolo che richiede più composizioni di quante la profondità
ne consenta non si può fare *dentro* il campo.

Il **rientro** è la via d'uscita: ciò che viene letto in uscita diventa un
luogo pieno nuovo, e il campo — ora più grande — viene riattraversato. Parlare
è pensare, in senso tecnico: l'uscita è memoria di lavoro esternata.

### 3.6 Uscita

L'**uscita** è la lettura di un luogo aperto: fra ciò che vi è stato portato,
si impegna l'alternativa più sostenuta. È **l'unico punto in cui si decide**.

### 3.7 Flusso, circuito

Un **flusso** è un percorso di informazione nel campo: una sequenza di
arricchimenti e instradamenti che porta qualcosa da dove era a dove serve.
Un **circuito** è un flusso che ricorre: una composizione stabile, che
funziona per una classe di luoghi e non per un luogo.

La **cognizione**, in questa teoria, non è l'insieme dei circuiti. È **il
regime in cui il campo si assesta**: molti flussi parziali, simultanei, che
convergono su un luogo aperto finché l'uscita si può leggere.

---

## 4. I principi

Sei principi di **forma** (che cosa dev'essere vero del mezzo) e due di
**costruzione** (che cosa fa nascere i circuiti). I primi sono astrazioni dei
fatti del §2; i secondi sono la parte congetturale.

**P1 — Mezzo unico.** *Nessuna operazione parla a un'altra; tutte parlano al
campo.* (Fatto 1.) È il principio da cui gli altri dipendono. La sua negazione
è il modulo: un componente che riceve un ingresso intero e restituisce
un'uscita intera, e che quindi non può essere aiutato, corretto o completato
da nessun altro.

**P2 — Due operazioni.** *Ogni competenza è una composizione di arricchimenti e
instradamenti.* (Fatti 2, 3.) Una competenza che non si riesce a scrivere così
è una scorciatoia: può esistere (fatto 5), ma non è ciò che generalizza.

**P3 — Contributo parziale, decisione rinviata.** *Ogni operazione scrive ciò
che può, senza sapere se basterà; si decide solo all'uscita.* (Fatti 5, 6.) Ne
segue che un'operazione non ha bisogno di essere *giusta da sola*: ha bisogno
di essere *utile insieme*. È la proprietà che rende possibile la robustezza —
e che la decisione precoce distrugge.

**P4 — Default e inibizione.** *La concorrenza si risolve per contrasto
simultaneo, non per ordine.* (Fatto 8.) Il silenzio è il default; la risposta
si guadagna inibendolo. Chi ha titolo a parlare non lo stabilisce una
precedenza: lo stabilisce ciò che nel campo sostiene e ciò che contrasta.

**P5 — Il luogo è il referente.** *Si sa qualcosa «di» qualcosa perché sta nel
suo luogo.* (Fatti 3, 4.) L'intermedio di un ragionamento non è una variabile
privata di chi ragiona: è un luogo nel campo (*Texas*), leggibile da chiunque
— e per questo sostituibile, correggibile, riusabile.

**P6 — Profondità finita, rientro.** *Ciò che non si compone in profondità si
compone in lunghezza.* (Fatti 9, 10.) Il ragionamento lungo non è un circuito
più profondo: è lo stesso campo riattraversato dopo aver scritto.

**P7 — Strozzatura (principio di costruzione).** *I circuiti nascono dove
esprimere una competenza come scorciatoia è impossibile o costoso.* (§1.3.) In
un substrato che non la impone, la strozzatura va **posta per costruzione**: un
insieme chiuso di specie di operazione, un solo mezzo, nessun canale privato.
Non una regola di buona condotta: una proprietà del mezzo, tale che ciò che la
viola non si possa scrivere.

**P8 — Attesa (principio di costruzione).** *Ciò che forma e seleziona i flussi
è la previsione di ciò che viene dopo.* In un LLM è letteralmente l'obiettivo
d'addestramento; ogni circuito osservato esiste perché riduce l'errore di
previsione. In questa teoria l'attesa non è un metro esterno: è **un luogo
aperto che il sistema pone a se stesso prima che arrivi il dato**. Lo scarto
fra ciò che vi aveva portato e ciò che arriva è l'unico segnale *interno* che
un sistema possa avere. Un sistema che non anticipa non ha scarti, e quindi
non ha niente da cui imparare se non ciò che qualcun altro gli segnala.

---

## 5. I circuiti cognitivi come composizioni

Notazione: **A**⟨τ⟩ arricchisce i luoghi di specie τ; **R**⟨bisogno ⇐ offerta⟩
instrada verso un luogo aperto; **I**⟨x ⊣ y⟩ è *y* che contrasta *x*; **U**
legge l'uscita; **↻** rientra. Questa sezione è congettura strutturata: mostra
che le funzioni che chiamiamo «cognitive» si scrivono nell'algebra del §3, e
quali fatti del §2 sostengono ciascuna scrittura.

| funzione | composizione | sostegno |
|---|---|---|
| **richiamare** un fatto | A⟨soggetto⟩ → R⟨attributo chiesto ⇐ soggetto arricchito⟩ → U | fatto 3 |
| **riferirsi** (pronome, ellissi, ripresa) | R⟨ruolo mancante ⇐ luogo precedente compatibile col ruolo⟩ | fatto 2; per analogia col 3 |
| **dedurre a più passi** | richiamare → *l'esito è un luogo pieno* → A⟨quel luogo⟩ → richiamare | fatto 4 |
| **confrontare** | due richiami instradati nello stesso luogo aperto → A⟨coppia⟩ | congettura |
| **indurre** dal contesto | R⟨ciò che seguì ⇐ occorrenza precedente della forma attuale⟩ | fatto 10 |
| **astrarre un compito** | più induzioni → un luogo che rappresenta *l'operazione* → R verso i casi nuovi | fatti 7, 10 |
| **sapere di non sapere** | default *declina* ; I⟨declina ⊣ noto⟩ | fatto 8 |
| **pianificare** | U anticipata su un luogo aperto *futuro* (il bersaglio) → R⟨vincolo ⇐ bersaglio⟩ verso i luoghi intermedi | fatto 9 |
| **calcolare per vie diverse** | flussi paralleli sullo stesso luogo aperto, ricombinati | fatto 6 |
| **pensare a lungo** | U → ↻ → (qualunque riga sopra) | fatto 9, P6 |
| **spiegarsi** | *un altro flusso*, che produce un resoconto | fatto 6 |

Tre osservazioni che la tabella rende visibili.

**Il riferimento e il richiamo sono lo stesso circuito.** In entrambi un luogo
aperto esprime un bisogno e un luogo pieno lo serve. Cambia solo dove sta la
sorgente: nella memoria (arrivata per arricchimento) o nel discorso (rimasta
dove fu detta). La distinzione fra «sapere» e «ricordare ciò che si è detto»
non è una distinzione di meccanismo.

**Il ragionamento non è un'operazione: è la proprietà P5 usata due volte.**
Dedurre a più passi è richiamare, lasciare l'esito *in un luogo*, e richiamare
ancora a partire da quel luogo. Non serve un «motore di inferenza» accanto al
resto: serve che l'esito intermedio sia un luogo come gli altri.

**La spiegazione non è la traccia.** Il resoconto che un sistema dà del
proprio procedere è prodotto da un flusso distinto da quello che ha proceduto,
e può non corrispondergli (fatto 6). Una teoria della cognizione per flussi
deve tenere separati *ciò che è accaduto nel campo* e *ciò che se ne dice* —
ed è un vantaggio netto del substrato simbolico poterli far coincidere.

### 5.1 La lacuna, definita

Con queste definizioni la **lacuna** — l'oggetto che il corpus dei piani nomina
in sette modi diversi — ha una definizione sola: **un luogo aperto il cui
bisogno non è stato servito.** E le sue specie non vanno enumerate: si
derivano da *quale operazione è mancata*.

| che cosa è mancato | specie | nome già in uso nel corpus |
|---|---|---|
| il luogo aperto non si è formato | non si è capito che cosa mancasse | muro cieco, *surface* |
| l'arricchimento non ha portato niente | la memoria non ha la cosa | *knowledge* |
| l'arricchimento c'era, nessun instradamento l'ha portato | c'era e non ci si è arrivati | *reach*, «strada rotta» |
| un'offerta sbagliata ha vinto | è mancata un'inibizione | *wrong_suspect*, misclaim, turno rubato |
| la profondità è finita prima | serviva un rientro | *incomplete*, budget |

Cinque specie, perché cinque sono i modi in cui un flusso può non arrivare. Una
tassonomia che ne ha di più sta distinguendo casi; una che ne ha di meno sta
confondendo operazioni.

---

## 6. Il ragionamento, in tre regimi

Dalla teoria segue che «ragionare» nomina tre regimi diversi dello stesso
campo, distinti da *dove sta l'intermedio*.

1. **In profondità** — l'intermedio sta in un luogo del campo e non viene mai
   detto (*Texas*). Rapido, limitato dalla profondità, invisibile.
2. **In lunghezza** — l'intermedio viene letto in uscita e rientra. Illimitato
   in linea di principio, lento, visibile. È il pensiero articolato.
3. **In memoria** — l'intermedio non viene più calcolato: un percorso che
   ricorreva è diventato un arricchimento. È ciò che chiamiamo *sapere*
   qualcosa che una volta si doveva dedurre.

Il passaggio dal secondo al primo e dal primo al terzo è **la costruzione**
(§7). Un sistema che ha solo il terzo è un dizionario; uno che ha solo il
secondo è una procedura; la cognizione è la possibilità di passare fra i tre.

---

## 7. La costruzione dei circuiti

Qui la teoria deve rispondere alla domanda che la discesa del gradiente rende
superflua in un LLM e che in un substrato simbolico è la domanda: **come nasce
un circuito, se nessuno lo scrive?**

### 7.1 Che cosa fa il gradiente, detto senza gradiente

Tre cose, e solo tre.

- *Assegna il merito lungo il percorso.* Quando l'uscita è sbagliata, ogni
  operazione che vi ha contribuito viene corretta in proporzione al suo
  contributo. Il segnale è all'uscita; la correzione è distribuita sul flusso.
- *Subisce la strozzatura.* Corregge dentro una capacità fissa: ciò che
  migliora un caso senza servire agli altri viene eroso dagli altri.
- *Parte dall'attesa.* Il segnale è lo scarto fra previsto e arrivato, su ogni
  luogo, sempre, senza che nessuno ponga una domanda.

### 7.2 I corrispondenti in un substrato simbolico

Nessuno dei tre richiede numeri. Richiedono struttura.

**Merito lungo il percorso → il flusso dev'essere un oggetto.** Per correggere
*dove* un percorso ha ceduto, il percorso deve esistere come cosa ispezionabile:
quali arricchimenti, quali instradamenti, verso quale luogo aperto. In un
sistema a scorciatoie non c'è percorso e quindi non c'è luogo della
correzione: si può solo sostituire la scorciatoia. È la ragione *strutturale*
per cui un sistema così non si corregge da solo.

**Strozzatura → un'algebra chiusa.** Si ammettono solo tre forme di conoscenza
operante (§7.3), e nient'altro può prendere parte a un flusso.

**Attesa → luoghi aperti posti in anticipo.** Prima di ricevere, il sistema
apre un luogo per ciò che si aspetta. È ciò che trasforma ogni ingresso in un
confronto, e ogni confronto in un possibile scarto.

### 7.3 Le tre forme di conoscenza ammesse

Se il mezzo è quello del §3, la conoscenza che vi può *operare* ha solo tre
forme:

1. **attributi** — ciò che un arricchimento porta in un luogo: che cosa è
   associato a che cosa;
2. **licenze di instradamento** — quale bisogno è servito da quale offerta:
   che un ruolo mancante di una certa specie può essere riempito da un luogo di
   una certa specie;
3. **contrasti** — che cosa, se presente, toglie sostegno a che cos'altro.

Una regola che dice «a un ingresso di questa forma si risponde così» non è
nessuna delle tre: è una scorciatoia. Può stare in una base di conoscenza ed
essere insegnata parlando, e resta una scorciatoia. **«La conoscenza sta nella
KB e non nel codice» è condizione necessaria e non sufficiente**: la domanda
che decide non è *dove* sta la conoscenza ma *di quale delle tre forme è*.

### 7.4 Il meccanismo di nascita

Congettura centrale della teoria. Un circuito nasce in quattro tempi, e
nessuno dei quattro è scrivere un circuito.

1. **Arresto.** Un luogo aperto resta non servito (§5.1). L'arresto ha una
   specie, e la specie dice quale forma di conoscenza manca.
2. **Composizione in lunghezza.** Ciò che non si è composto in profondità si
   compone per rientro: un passo detto, riletto, un altro passo. È lento ed è
   esplicito; è il regime 2 del §6. Può essere guidato da un interlocutore —
   una lezione è questo — o trovato per ricerca fra le composizioni delle
   operazioni che già esistono.
3. **Riconoscimento del ricorrente.** La stessa composizione serve una seconda
   volta, su luoghi diversi della stessa specie. È qui che un percorso diventa
   candidato a circuito: non perché ha funzionato, ma perché ha funzionato *su
   un fattore* e non su un punto.
4. **Consolidamento.** La composizione ricorrente viene resa disponibile in
   profondità: ciò che si faceva in tre rientri si fa in un passaggio. Il
   regime 2 diventa regime 1, e — quando il percorso è interamente
   determinato — regime 3.

Questo schema ha antenati dichiarati: l'*impasse* e il *chunking* delle
architetture cognitive classiche, l'assimilazione e l'accomodamento del
costruttivismo. La differenza che la teoria dei flussi introduce è **l'unità**:
ciò che si consolida non è una regola su uno stato intero (una produzione, che
è una scorciatoia con un altro nome) ma **una composizione di operazioni su
specie di luoghi**. È questo che fa sì che il consolidato copra un fattore.

### 7.5 L'ordine di costruzione

Dalla teoria discende un ordine, e non è l'ordine delle abilità. È l'ordine in
cui le proprietà del mezzo si presuppongono.

| stadio | che cosa deve esistere | perché viene prima del successivo |
|---|---|---|
| I | **campo e luoghi**: ciò che si elabora sta in un mezzo unico, attaccato a occorrenze | senza luoghi non c'è «di che cosa» |
| II | **arricchimento anticipato**: la memoria entra nel campo perché un luogo c'è | senza offerte nel campo non c'è niente da instradare |
| III | **luoghi aperti e instradamento**: i bisogni sono oggetti, e li servono le licenze | senza luoghi aperti non c'è arresto, quindi non c'è nascita |
| IV | **convivenza e contrasto**: le alternative restano, l'uscita decide | senza convivenza ogni operazione dev'essere giusta da sola |
| V | **rientro**: l'uscita è un luogo | senza rientro non c'è composizione in lunghezza |
| VI | **attesa**: luoghi aperti posti prima del dato | senza attesa non c'è segnale interno |
| VII | **consolidamento**: il ricorrente scende in profondità | è la costruzione vera; presuppone tutti i precedenti |

> **Correzione (stesso giorno), da
> [`2026-11-15-autoproblemi-e-grammatica.md`](2026-11-15-autoproblemi-e-grammatica.md)
> §8.** L'attesa non è lo stadio VI: è una proprietà del luogo aperto, e va
> **insieme allo stadio III**. Nel caso della grammatica è l'attesa a dare la
> specie a una parola ignota, cioè a rendere possibile la prima lettura. Lo
> stesso documento aggiunge un principio, **P9 — residuo informativo** (*ogni
> flusso che non arriva lascia nel campo la forma di ciò che gli è mancato*), e
> mostra che P1–P6 sono le condizioni sotto cui un autoproblema è risolvibile
> per approssimazione.

Gli stadi I–V costruiscono un mezzo in cui i circuiti *possono esistere*. Gli
stadi VI–VII sono ciò che li fa *nascere*. Un sistema arrivato allo stadio V
senza VI e VII è un sistema che ragiona bene con i circuiti che qualcuno gli
ha dato; è il punto più alto raggiungibile per costruzione manuale.

---

## 8. Ciò che il substrato simbolico non ha, e ciò che ha

Una teoria onesta deve dire dove la trasposizione dal modello continuo al
simbolico **non è gratuita**.

**Non ha la somiglianza.** È il problema più profondo. In un LLM i luoghi
contengono direzioni in uno spazio continuo: un ingresso mai visto ma *vicino*
a uno visto fluisce per lo stesso circuito senza che nessuno lo abbia previsto.
Un atomo simbolico non ha vicini. La generalizzazione che lì è geometrica qui
deve passare da **struttura esplicita**: specie, ruoli, gerarchie. Ne segue un
vincolo forte: *un'operazione definita su un'istanza non generalizza mai;
un'operazione deve essere definita su una specie di luogo, e la specie
dev'essere una cosa che il sistema può attribuire da sé a un luogo nuovo.* Se
l'attribuzione della specie richiede a sua volta una scorciatoia, il problema
è solo spostato. Non ho una soluzione generale; è il punto in cui la teoria è
più esposta.

**Non ha il grado, se non lo costruisce.** «Più o meno sostenuto» (§3.4) in un
LLM è una grandezza. Qui deve essere una struttura: *da quante e quali vie
indipendenti* una cosa è arrivata in un luogo, e che cosa la contrasta. È
fattibile — un sostegno è una derivazione, un contrasto è un difensore — ma
va detto che è una scelta di rappresentazione, non una conseguenza.

**Non ha la strozzatura, se non la pone.** §1.3.

**Ha la permanenza immediata.** Ciò che un LLM impara dal contesto svanisce col
contesto; il consolidamento vero gli costa un addestramento. Un substrato
simbolico può consolidare in un atto solo, e ritirare con un altro.

**Ha l'ispezione.** Il flusso può essere un oggetto leggibile (§7.2), e la
spiegazione può coincidere con la traccia (§5).

**Ha l'esattezza dove serve.** Un instradamento può essere certo, non solo
probabile.

Il bilancio non dice che il simbolico possa raggiungere lo stesso regime. Dice
**dove** dovrebbe pagare (la somiglianza) e **con che cosa** potrebbe ripagare
(permanenza, ispezione, ritiro). Se la somiglianza non ha un surrogato
strutturale adeguato, la teoria predice un sistema corretto, spiegabile e
rigido — e quella previsione va tenuta in vista.

---

## 9. parrot0 letto nella teoria

Non un elenco di lavori: una lettura, per mostrare che la teoria *dice
qualcosa* su un sistema reale.

**Ciò che parrot0 possiede e che la teoria riconosce.**

| nella teoria | in parrot0 |
|---|---|
| luogo | i nodi della rappresentazione dell'ingresso, sotto lo scope del turno |
| campo che si estende sul discorso | «la sessione è il prompt»: i turni conservati |
| instradamento esatto | l'unificazione: un goal con variabili è un bisogno, un fatto è un'offerta |
| sostegno | i sostegni di lettura, le derivazioni, gli strati |
| rientro | rileggere una frase ridetta; il seguito del turno |
| consolidamento | le viste congelate |
| un luogo aperto che sopravvive | la questione sul tabellone |

**Le tre discordanze di forma.** Ognuna viola un principio, e ognuna spiega una
famiglia intera di sintomi che i piani trattano separatamente.

1. *Contro P1 e P3 — la rivendicazione.* Ottanta facoltà ricevono il turno
   intero e una risponde. Non scrivono in un campo ciò che hanno capito:
   prendono o lasciano. Il «turno rubato», l'arbitrato, le cessioni, le
   precedenze sono tutti conseguenze di **una decisione presa all'ingresso
   invece che all'uscita**. Nessuna politica di precedenza li chiude, perché
   il difetto non è l'ordine: è che si decide prima di aver composto.
2. *Contro P2 — l'unità.* L'unità di competenza è la forma di turno (una
   superficie intera → un atto) o la facoltà. Entrambe sono scorciatoie in
   senso tecnico (§1.1). Portarle dal codice alla base di conoscenza le rende
   insegnabili, ed è un guadagno reale; non le rende composizioni.
3. *Contro lo stadio II e P8 — la sola domanda.* La memoria entra nel campo
   solo quando una forma di domanda la chiama. Niente si arricchisce perché un
   luogo c'è; niente viene atteso. Per questo ogni fatto ha bisogno della sua
   «maniglia», e un fatto senza forma che lo raggiunga è muto.

**Un esempio che mi riguarda.** In questa stessa sessione ho costruito la
ripresa di una domanda («and of Italy?»). Nella teoria è *un instradamento da
un luogo del turno precedente verso un luogo aperto del turno corrente* — lo
stesso circuito del richiamo (§5). Io l'ho scritta come una forma di turno che
riscrive una stringa e la fa rileggere. Funziona, ed è una scorciatoia: non
condivide niente con la coreferenza, con il pronome, con la domanda piena, che
sono lo stesso circuito. È un caso pulito della proposizione 1.1: avevo un
comportamento da ottenere, e ho ottenuto la via più corta a quel comportamento.

---

## 10. Problemi aperti

In ordine di quanto mettono a rischio la teoria.

1. **La somiglianza** (§8). Senza un surrogato strutturale, P2 produce circuiti
   che generalizzano solo lungo le specie dichiarate.
2. **L'esplosione dell'arricchimento.** Arricchire per anticipo ogni luogo con
   tutto ciò che vi è associato non è sostenibile in un substrato che non ha
   larghezza fissa. Serve un criterio di *quanto* arricchire — un'economia
   dell'attenzione — e non l'ho.
3. **L'origine delle licenze di instradamento.** Chi stabilisce che questo
   bisogno è servito da quell'offerta? In un LLM è appreso. Qui il §7.4 dice
   *quando* una licenza nasce, non *come si trova* la prima volta senza
   insegnante.
4. **La lingua in uscita.** La teoria tratta la generazione come lettura di un
   luogo aperto e rientro. Per un LLM il luogo aperto è «la prossima parola» e
   la distribuzione su di essa è il cuore del sistema. Un substrato simbolico
   non ha quella distribuzione; che cosa la sostituisca è aperto.
5. **Se la strozzatura posta per costruzione equivalga a quella subìta.** Un
   vincolo che qualcuno ha scelto può essere aggirato da chi l'ha scelto. È
   una debolezza reale di P7.

**Che cosa mostrerebbe che la teoria è sbagliata** — detto in termini di
concetti, non di misure: se una competenza osservata nei modelli risultasse
*non* scrivibile come composizione delle due operazioni; se si trovasse che i
percorsi composti nei modelli sono marginali rispetto alle scorciatoie; se un
mezzo costruito secondo P1–P6 producesse ancora, per ogni competenza nuova, la
necessità di una regola nuova.

---

## 11. Fonti

- Elhage et al., *A Mathematical Framework for Transformer Circuits*, 2021 —
  il canale residuo come mezzo unico; lettura e scrittura; le due operazioni.
  [transformer-circuits.pub/2021/framework](https://transformer-circuits.pub/2021/framework/)
- Geva, Bastings, Filippova, Globerson, *Dissecting Recall of Factual
  Associations in Auto-Regressive Language Models*, EMNLP 2023 —
  arricchimento del soggetto, propagazione della relazione, estrazione
  dell'attributo. [arxiv.org/abs/2304.14767](https://arxiv.org/pdf/2304.14767)
- Anthropic, *On the Biology of a Large Language Model*, 2025 — ragionamento a
  due passi e scorciatoia, pianificazione, vie parallele nell'addizione,
  fattori indipendenti dalla lingua, default di declino e sua inibizione; i
  limiti dichiarati del metodo. Letta in parte (la prima metà della pagina).
  [transformer-circuits.pub/2025/attribution-graphs/biology.html](https://transformer-circuits.pub/2025/attribution-graphs/biology.html)
- Olsson et al., *In-context Learning and Induction Heads*, 2022; Todd et al.,
  *Function Vectors in Large Language Models*, 2023 — citati a memoria per il
  fatto 10, non riverificati.
- Dal progetto: `PRINCIPLES.md` (la scommessa asintotica, §1.4);
  `docs/autocorrezione.md` (l'arresto, l'inferenza che dice dove si è
  fermata); `kb/core/gap-kinds.p0` (le specie di lacuna del §5.1);
  `docs/plans/turn-arbitration.md` (i sintomi della prima discordanza);
  `docs/plans/quadro-preliminare-kb-viva.md` (estendibilità d'ingresso contro
  chiusura sotto composizione: la stessa distinzione fra scorciatoia e
  composizione, vista dal lato della conoscenza).
