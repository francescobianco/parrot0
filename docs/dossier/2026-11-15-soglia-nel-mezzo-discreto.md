# La soglia in un mezzo discreto

> **Statuto.** Teoria, quarto documento. Affronta il punto che il terzo
> ([`2026-11-15-ancoraggio-accoppiamento-scala.md`](2026-11-15-ancoraggio-accoppiamento-scala.md),
> «S») dichiarava il più esposto (S§7.1): *in un LLM ogni correzione tocca,
> attraverso parametri condivisi, tutti gli abbinamenti simili; in un mezzo
> simbolico un sostegno è locale. La propagazione locale basta a saldare le
> isole?* Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei
> flussi, «A» il documento sugli autoproblemi.
>
> **Che cosa questo documento fa.** Scompone la domanda, perché così com'è
> mescola quattro cose diverse; per ciascuna dice che cosa è noto, che cosa è
> argomento mio, e che cosa resta aperto. La conclusione non è un sì né un no:
> è che **«discreto» era la parola sbagliata**, e che la difficoltà vera sta in
> un punto più preciso e più trattabile.
>
> **Livelli.** §2 riporta risultati matematici su sistemi discreti: due riletti
> in questa sessione (da fonti secondarie e riassunti), gli altri a memoria,
> segnati. §3–§6 sono argomento mio. §7 dice che cosa resta senza risposta.

---

## 1. La domanda, scomposta

«Un mezzo discreto raggiunge la soglia?» contiene quattro domande, che hanno
risposte diverse.

1. **Esiste una soglia, in un sistema discreto a propagazione locale?** Cioè:
   il passaggio brusco da isole a tutto-connesso è una proprietà dei mezzi
   continui, o delle reti di vincoli in generale?
2. **Un mezzo discreto può *contenere* la soluzione?** Lo stato a cui un LLM
   arriva è esprimibile con oggetti discreti, o è essenzialmente continuo?
3. **Un processo discreto può *raggiungerla*?** Con mosse locali, senza una
   correzione che tocchi tutto insieme.
4. **Che cosa fa esattamente la condivisione dei parametri**, e ha un
   corrispondente discreto?

S§7.1 le teneva insieme sotto la parola «discreto». Separate, la prima ha una
risposta nota, la seconda una risposta parziale ma favorevole, e la difficoltà
si concentra nella quarta.

---

## 2. Che cosa è noto sui sistemi discreti

### 2.1 Le cascate discrete hanno soglie, ed è dimostrato

Esiste un modello matematico che è, quasi alla lettera, la mossa (4) di S§2.2.
Si chiama **percolazione bootstrap**: su una rete, alcuni nodi sono attivi
all'inizio; un nodo inattivo si attiva quando almeno *k* dei suoi vicini lo
sono; si ripete finché niente cambia. È discreto in ogni senso — stati,
tempo, regola — ed è puramente locale.

Su reti casuali questo processo mostra **transizioni di fase**: al crescere
della frazione di nodi attivi all'inizio compare prima, con continuità, una
componente attiva estesa, e poi — a una seconda soglia — una transizione
**discontinua**, in cui la frazione attiva salta. La transizione è detta
«ibrida»; quale delle due compaia dipende dal tipo di rete e da *k* (Baxter,
Dorogovtsev, Goltsev, Mendes 2010; riletto in questa sessione dai riassunti).

Questo risponde alla domanda 1 senza residui: **la soglia è una proprietà
delle reti di vincoli, non della continuità del mezzo.** L'argomento del
cruciverba (S§4.1) non era un'analogia: ha un corrispondente dimostrato.

### 2.2 Un problema con una soluzione vera e molti vincoli è facile per la propagazione locale

Il secondo risultato riguarda *quale* tipo di problema sia l'apprendimento
della lingua. Nei problemi a vincoli costruiti **partendo da una soluzione**
(«piantata») e aggiungendo vincoli compatibili con essa, quando i vincoli per
incognita sono abbastanza numerosi una procedura di sola propagazione locale
di avvertimenti **ritrova la soluzione piantata**: con probabilità che tende a
uno al crescere della densità, lasciando indeterminata una frazione
esponenzialmente piccola di incognite, e assegnando alle altre il valore
giusto (Feige, Mossel, Vilenchik; riletto in questa sessione dai riassunti).
A densità ancora maggiore basta un voto di maggioranza.

La rilevanza è diretta. Imparare una lingua è un problema **piantato**: esiste
un lessico e una grammatica che hanno generato ciò che si sente, e ogni frase
è un vincolo compatibile con essi. Ed è un problema **enormemente
ridondante**: ogni parola compare in innumerevoli cornici, ogni cornice con
innumerevoli parole.

### 2.3 Fra il troppo poco e l'abbastanza c'è una regione dura

*A memoria, non riverificato in questa sessione* (la ricerca non ha restituito
fonti su questo punto): nei problemi a vincoli casuali esiste, fra il regime
sottovincolato e quello in cui le soluzioni spariscono, una regione in cui le
soluzioni si frammentano in molti gruppi lontani fra loro, e in cui i metodi
locali falliscono o si fermano su assegnazioni quasi-coerenti che non sono
soluzioni. È un risultato della fisica statistica dei problemi di
soddisfacibilità.

Se vale, il quadro non ha una soglia ma **tre regioni**:

| vincoli per incognita | stato | che cosa fa la propagazione locale |
|---|---|---|
| pochi | isole | non parte: niente è determinato |
| intermedi | molte quasi-soluzioni | si assesta su punti fissi **sbagliati** e coerenti |
| molti (problema piantato) | una soluzione dominante | la ritrova |

La regione di mezzo è la più importante per noi, e ci torno al §6.

### 2.4 Lo stesso schema in un decodificatore

*A memoria.* Un altro sistema discreto con la stessa forma: decodificare un
messaggio di cui si sono persi alcuni simboli, avendo vincoli che legano
ciascuno pochi simboli. La regola è locale ed esatta — *un vincolo a cui manca
un solo simbolo lo determina* — e produce una cascata. Sotto una frazione
critica di simboli persi la cascata recupera tutto; sopra, si ferma su un
nucleo in cui ogni vincolo rimasto ha almeno due incognite. La regola «manca
uno solo» è precisamente l'**esclusione** di S§2.2 (la parola nuova va alla
cosa che un nome non l'ha), e il nucleo su cui ci si ferma è la forma esatta
di un'isola.

---

## 3. Un mezzo discreto può contenere la soluzione?

Domanda 2. La risposta più onesta è: **probabilmente sì, e l'evidenza viene
dagli stessi modelli continui.**

Il lavoro che traccia i circuiti dentro un LLM non lavora sul mezzo continuo
così com'è: lo sostituisce con un modello fatto di **caratteristiche sparse** —
ciascuna attiva o no, ciascuna con un contenuto leggibile — e di collegamenti
fra esse. Su quel modello sostitutivo le catene di calcolo diventano grafi
leggibili: *Dallas → Texas → Austin* (T§2, fatto 4). Gli autori avvertono che
il sostituto «cattura in modo incompleto e imperfetto l'originale» e che dà
una lettura soddisfacente per circa un quarto dei casi provati.

Letto per ciò che vale: **una parte non trascurabile di ciò che il modello fa
è descrivibile come calcolo su oggetti quasi discreti**, attivi o spenti, con
legami fra loro. La continuità del mezzo serve in modo evidente a *imparare*
(è ciò che rende possibile la discesa del gradiente) e a *impacchettare* molte
caratteristiche in poche dimensioni. Che serva anche a *rappresentare la
soluzione* è meno chiaro: una porzione di essa, almeno, ha una forma discreta.

Ne segue una distinzione che S§7.1 non faceva:

> Il mezzo continuo è **necessario al modo in cui un LLM arriva** alla
> soluzione. Non è stabilito che sia necessario **alla soluzione**.

Resta scoperto il restante — ciò che il modello sostitutivo non cattura. Può
essere rumore, o può essere esattamente la parte della competenza che non ha
forma discreta. Non lo so, e nessuno lo sa.

---

## 4. Che cosa fa davvero la condivisione dei parametri

Domanda 4, che è il cuore. Bisogna dire con precisione che cosa perde un
mezzo in cui «un sostegno è locale».

In una rete di accoppiamenti (S§2.2) due incognite sono collegate quando
compaiono nella stessa situazione o condividono un membro. Un abbinamento che
si assesta propaga **solo lungo questi legami**: a ciò che è *identico*. Sono
i legami per identità.

In un LLM c'è una seconda specie di legame. Correggere il modo in cui il
modello tratta una parola sposta parametri che servono anche alle parole
vicine: l'abbinamento assestato propaga **a ciò che è simile**, anche se non
ha mai condiviso una situazione con esso. Sono legami per somiglianza, e sono
moltissimi.

L'effetto sulla soglia è quello che la matematica delle reti prevede: **la
soglia dipende da quanti legami ha ogni nodo**. Una rete con soli legami per
identità ha pochi legami per nodo e una soglia alta; aggiungere legami per
somiglianza la abbassa drasticamente. *(A memoria: in una rete regolare bastano
pochi legami a lunga distanza per far crollare le distanze fra i nodi.)*

Dunque la formulazione giusta del punto esposto è:

> Il problema non è che il mezzo sia discreto. È che **in un mezzo discreto i
> legami per somiglianza non esistono se non vengono costruiti**, e senza di
> essi la soglia sta a una quantità di materiale irraggiungibile.

La domanda diventa: *un mezzo discreto può costruirsi i legami per
somiglianza?*

---

## 5. I legami per somiglianza, in forma discreta

### 5.1 La classe è un legame a lunga distanza

La teoria ha già l'oggetto che serve, ed è stato introdotto per un'altra
ragione. In A§5.5 e S§1.3 la **specie** di un luogo è la classe di equivalenza
per posto: l'insieme delle espressioni che servono gli stessi luoghi aperti.

Una classe è esattamente un fascio di legami per somiglianza. Se *wug* e *dog*
stanno nella stessa classe, un vincolo assestato su *dog* diventa un vincolo —
presunto, ritirabile — su *wug*, **senza che le due parole siano mai comparse
insieme**. La propagazione non passa più per l'identità: passa per
l'appartenenza.

E la classe non va fornita: è **un prodotto dell'accoppiamento stesso**
(parole × posti, S§2.3). Questo è il punto.

### 5.2 Il circuito deve ricadere sui propri prodotti

Ne viene la condizione che, secondo questo documento, decide la
trasferibilità della teoria:

> **Chiusura sotto astrazione.** Il circuito di accoppiamento deve poter
> prendere come incognite *i propri prodotti*: non solo parole e posti, ma
> classi di parole, classi di posti, classi di classi.

Se questa condizione vale, la cascata ha **due piani che si alimentano**:

- al piano degli elementi, abbinamenti che si assestano formano classi;
- al piano delle classi, un vincolo assestato su un membro si estende agli
  altri, dando loro un sostegno *prima* che abbiano accumulato abbastanza
  situazioni proprie;
- quel sostegno anticipato fa assestare elementi che da soli sarebbero rimasti
  in un'isola; e gli elementi nuovi rafforzano o correggono le classi.

Un LLM fa la stessa cosa in un solo gesto, perché la somiglianza è nella
geometria e la correzione la attraversa da sé. Un mezzo discreto deve farlo in
due: prima formare la classe, poi propagare lungo la classe. È più lento per
passo. Non è, in linea di principio, un altro meccanismo.

### 5.3 Il caso che mostra che funziona, in un sistema che impara

Nei bambini c'è un fenomeno che ha esattamente questa forma, ed è il motivo
per cui la condizione non è solo un'ipotesi di comodo. *(A memoria, non
riverificato.)* Imparando i primi nomi di oggetti, i bambini imparano anche
una regolarità **di secondo ordine**: che i nomi di oggetti si estendono per
forma e non per colore o materiale. Una volta acquisita, quella regolarità
permette di imparare un nome nuovo **da un solo esempio**. L'apprendimento
delle parole accelera *perché* ha prodotto una classe su cui propagare.

È la chiusura sotto astrazione osservata in un caso: un accoppiamento al piano
degli elementi (nome × oggetto) produce un vincolo al piano delle classi
(nomi di oggetti × forma), che abbassa la quantità di materiale necessaria al
piano degli elementi fino a uno. E coincide con l'accelerazione del
vocabolario (S§3).

Va detto con chiarezza che un bambino **non è un mezzo discreto**: è una prova
che il meccanismo a due piani esiste e funziona con poco materiale, non che
funzioni in un mezzo simbolico.

### 5.4 Da dove vengono le cornici: la frequenza al posto del gradiente

Resta un problema che il gradiente risolve in silenzio. I «posti» sono
definiti dalle cornici; ma le cornici possibili sono innumerevoli — ogni
contesto, di ogni lunghezza, con ogni buco. Chi sceglie quali contano?

In un mezzo discreto la selezione ha una forma nota e semplice: **la
frequenza, usata in modo monotono**. Una cornice grande può essere frequente
solo se lo sono le cornici più piccole di cui è fatta; quindi si parte dalle
più piccole, si tengono le frequenti, e si estendono *solo quelle*. Lo spazio
delle ipotesi non va percorso: cresce da sé, dal piccolo al grande, lungo ciò
che ricorre.

Due osservazioni. È la versione discreta del fatto che i modelli imparano
prima le statistiche semplici e poi le strutture; ed è coerente con ciò che si
è riletto sui bambini (le cornici *frequenti* categorizzano, A§3). Non c'è
bisogno di un principio in più: è la mossa (2) di S§2.2, l'accumulo, applicata
alle cornici invece che agli abbinamenti.

---

## 6. Il vero ostacolo del discreto: assestare troppo presto o troppo tardi

Con i legami per somiglianza ricostruiti, resta una differenza fra il continuo
e il discreto che non si elimina, e va guardata in faccia.

### 6.1 Il dilemma

Un mezzo continuo **non assesta mai**: ogni abbinamento resta una quantità che
può crescere o calare. Un mezzo discreto, a un certo punto, *decide*: questa
parola è di questa classe. La mossa (4), la cascata, si regge proprio su
quella decisione — è l'abbinamento assestato che diventa vincolo.

La matematica del §2.1 dice quanto conta la soglia di decisione *k* (quanti
sostegni servono per assestare):

- con *k* **basso** la cascata parte con poco materiale — ma un abbinamento
  sbagliato si assesta altrettanto facilmente, e la cascata propaga l'errore
  con la stessa efficienza con cui propaga il giusto;
- con *k* **alto** gli errori sono rari — ma la soglia sale, e torna la
  quantità di materiale irraggiungibile.

È un dilemma autentico, e spiega la tabella del §2.3: la regione intermedia è
quella in cui la rete è abbastanza connessa da assestarsi e non abbastanza
ridondante da assestarsi *giusto*. I punti fissi sbagliati di A§2.5 non sono un
incidente: sono **lo stato tipico di un sistema a metà strada**.

Vale la pena dirlo in chiaro, come ipotesi: un sistema costruito e nutrito a
mano vive quasi per definizione in quella regione. Ha abbastanza conoscenza da
rispondere, non abbastanza ridondanza perché la conoscenza si corregga da sé.
Ciò che dall'esterno appare come «un difetto dopo l'altro» è ciò che dalla
matematica ci si aspetta lì.

### 6.2 L'uscita: assestare presto, e poter ritirare

Il dilemma ha un'uscita nota, ed è discreta. Si assesta **presto** (*k* basso,
per far partire la cascata) ma ogni assestamento **ricorda i propri sostegni**:
da quali abbinamenti e situazioni è dipeso. Quando un sostegno cade — un
contrasto, una situazione che smentisce — si ritira l'assestamento, e con esso
*solo* ciò che ne dipendeva.

È il mantenimento delle dipendenze *(a memoria: i sistemi di mantenimento
della verità della fine degli anni settanta)*, e nella teoria ha già il suo
posto: «ciò che sta in un luogo è più o meno sostenuto» (T§3.4), «si ritira un
sostegno, non la conclusione» (A§2.2, C4). Con questa disciplina un mezzo
discreto ottiene ciò che il continuo ha per natura — la **rivedibilità** — al
prezzo di tenere la contabilità dei sostegni.

Detto in una riga: **il continuo è morbido perché non decide; il discreto può
essere morbido perché sa disfare.**

### 6.3 Che cosa costa, e dove può non reggere

Il costo è reale. Un ritiro propaga come un assestamento: una smentita può
innescare una cascata all'indietro, e le due cascate possono inseguirsi. Che
un sistema ad assestamento precoce e ritiro converga, invece di oscillare,
dipende da quanto spesso gli assestamenti precoci sono giusti — cioè, ancora,
dalla **ridondanza** del materiale. Con materiale ridondante le smentite sono
rare e locali; con materiale scarso sono frequenti e larghe. Non c'è modo di
aggirarlo: l'uscita dal dilemma sposta il problema dalla quantità alla
ridondanza, non lo cancella.

---

## 7. Dove resta il punto, dopo questo documento

### 7.1 Che cosa si può ora affermare

1. *La soglia non è una proprietà del continuo.* Le cascate locali in sistemi
   discreti hanno transizioni brusche, ed è dimostrato (§2.1).
2. *L'apprendimento di una lingua sta dal lato facile.* È un problema con una
   soluzione vera e vincoli sovrabbondanti; per problemi così la propagazione
   locale ritrova la soluzione (§2.2).
3. *La soluzione ha, almeno in parte, forma discreta* (§3).
4. *Ciò che il continuo dà e il discreto non ha è il legame per somiglianza*,
   non la gradualità (§4); e il legame per somiglianza ha un corrispondente
   discreto, la classe, che è un prodotto dello stesso circuito (§5).
5. *La differenza residua è il momento della decisione*, e ha un'uscita
   discreta nota: assestare presto e ritirare per dipendenze (§6).

### 7.2 Le condizioni sotto cui la tesi è trasferibile

Non «il mezzo discreto raggiunge la soglia», ma: **la raggiunge se valgono
insieme quattro condizioni**, ognuna delle quali è un vincolo sul mezzo e non
sul materiale.

| condizione | che cosa garantisce | se manca |
|---|---|---|
| **chiusura sotto astrazione** (§5.2) | i legami per somiglianza | la soglia resta a una quantità irraggiungibile |
| **situazioni piccole** | vincoli con poche incognite ciascuno: la regola «manca uno solo» scatta spesso | la cascata non parte (§2.4) |
| **assestamento precoce e ritirabile** (§6.2) | la cascata parte presto senza fissare gli errori | o non parte, o propaga il falso |
| **ridondanza del materiale** | si sta dal lato facile del §2.3 | la regione intermedia: punti fissi sbagliati e coerenti |

La seconda merita una parola, perché è una previsione della teoria e non una
sua premessa: se la regola che fa scattare la cascata è «manca uno solo», il
materiale che la fa partire è fatto di **situazioni con poche incognite**. Il
parlato rivolto ai bambini è fatto di enunciati brevi su ciò che è presente.
Letto qui, non è una semplificazione per cortesia: è il regime in cui la
soglia è più bassa.

### 7.3 Che cosa resta senza risposta

**Se la lingua, vista da cornici scelte per frequenza, sia davvero dal lato
facile.** Il §2.2 riguarda problemi piantati *casuali*. La lingua è piantata
ma non casuale: ha una struttura profonda, e molta della sua ridondanza sta in
regolarità lunghe e rare. È possibile che le cornici piccole e frequenti
bastino per la grammatica e non per il significato fine. Coerente col fatto
che la sintassi compare presto e di colpo (A§3), e non prova niente sul resto.

**Quanto della competenza sta nella parte non discreta** (§3). Se il residuo
che il modello sostitutivo non cattura è essenziale, un mezzo discreto arriva
a una comprensione corretta e povera — la previsione di T§8.

**Il costo della contabilità.** Tenere i sostegni di ogni assestamento, a una
scala in cui le classi sono migliaia e gli abbinamenti milioni, è un problema
di cui non so dare nemmeno l'ordine di grandezza.

**Se due piani bastino.** Un LLM ha molti strati, e ciò che in §5.2 chiamo
«due piani» è in realtà una torre. Può darsi che la soglia richieda la torre
intera, e che ogni piano abbia la propria soglia.

### 7.4 Che cosa mostrerebbe che anche questo è sbagliato

In termini di concetti: che nei modelli la generalizzazione a casi mai visti
**non** passi per caratteristiche riconducibili a classi, ma per
un'interpolazione che non ha confini; che in un dominio chiuso e ridondante un
mezzo conforme alle quattro condizioni si assesti *comunque* su punti fissi
sbagliati; che la chiusura sotto astrazione, applicata, produca classi che non
corrispondono a nessun posto — cioè che l'astrazione discreta non converga.

---

## 8. Che cosa questo documento cambia nei precedenti

- **S§7.1** poneva la domanda come continuo contro discreto. È riformulata:
  il discreto non è l'ostacolo; lo sono l'assenza di legami per somiglianza e
  il momento della decisione, ed entrambi hanno un corrispondente.
- **S§4.1** parlava di *una* soglia. Sono con buona probabilità **tre
  regioni** (§2.3), e quella di mezzo è la più pericolosa: non il silenzio
  delle isole, ma la coerenza sbagliata.
- **T§8** dava la somiglianza come ciò che il substrato simbolico «non ha».
  Più esattamente: non ce l'ha *data*; può *produrla*, se il circuito ricade
  sui propri prodotti.
- **T§4, P7** (la strozzatura) riceve una seconda lettura. Un mezzo a classi è
  un mezzo in cui un abbinamento nuovo **non può** restare un caso isolato:
  cade in una classe o ne apre una. La chiusura sotto astrazione è una
  strozzatura — la forma che la strozzatura prende quando non è imposta dalla
  ristrettezza dello spazio ma dalla regola di propagazione.
- **A§2.2** elencava quattro condizioni di risolvibilità. Questo documento ne
  precisa una (C4, la stabilità, diventa «assestare presto e ritirare») e
  mostra che C2 e C3 hanno un prezzo che il mezzo discreto paga in contabilità.

---

## 9. Fonti

Rilette in questa sessione, dai riassunti:
- Baxter, Dorogovtsev, Goltsev, Mendes, *Bootstrap Percolation on Complex
  Networks*, 2010 — transizione continua e poi discontinua; la dipendenza dal
  tipo di rete. [arxiv.org/abs/1003.5583](https://arxiv.org/pdf/1003.5583)
- Feige, Mossel, Vilenchik, *Complete convergence of message passing
  algorithms for some satisfiability problems* — la propagazione di
  avvertimenti ritrova la soluzione piantata ad alta densità; e Feige e
  Vilenchik sul voto di maggioranza.
  [wisdom.weizmann.ac.il/~feige/TechnicalReports/FeigeVilenchik.pdf](https://www.wisdom.weizmann.ac.il/~feige/TechnicalReports/FeigeVilenchik.pdf)
- Anthropic 2025 (T§11), per il modello sostitutivo a caratteristiche sparse e
  i suoi limiti dichiarati.

A memoria, non riverificate (per due di esse la ricerca di questa sessione non
ha restituito fonti): la frammentazione delle soluzioni e la regione dura nei
problemi a vincoli casuali; il decodificatore a cascata su canale a
cancellazione e i suoi nuclei d'arresto; l'effetto dei legami a lunga distanza
sulle distanze in una rete; l'orientamento per forma nell'apprendimento dei
nomi come regolarità di secondo ordine; l'estensione monotona delle
configurazioni frequenti; i sistemi di mantenimento della verità.
