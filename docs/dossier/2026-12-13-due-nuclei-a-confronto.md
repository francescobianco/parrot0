# 39. Due nuclei a confronto

> **Statuto.** Trentanovesimo testo della serie. Fa il confronto che
> il [capitolo 38](2026-12-13-che-cosa-non-si-impara.md), §8.1,
> dichiarava di non aver fatto. Le otto voci del nucleo messe accanto a
> ciò che l'architettura di un trasformatore fissa. Ciò che dico dei
> trasformatori è conoscenza generale, riportata a memoria e non
> riverificata in questa sessione. Dove un'affermazione va oltre
> l'architettura e riguarda che cosa un modello addestrato fa
> davvero, lo segnalo. Riprende e in un punto corregge i testi
> [primo](2026-11-15-teoria-dei-flussi.md), §8,
> [sesto](2026-11-15-formato-unico.md), §6, e
> [settimo](2026-11-15-illeggibilita-dei-pesi.md), §5.

Il settimo testo lasciava un'assunzione dichiarata. In un LLM anche le
operazioni sono apprese, a che cosa guardare e da dove portare. La
teoria assume che un nucleo fisso che legge condizioni scritte come
dati possa fare lo stesso lavoro.

Il capitolo 38 ha detto che cosa c'è nel nostro nucleo. Si può ora
guardare l'assunzione da vicino.

**Che cosa è fisso in un trasformatore, e che cosa nel nostro nucleo
non ha un corrispondente là, o viceversa?**

## 1. Che cosa fissa l'architettura

Tolti i pesi, di un trasformatore resta poco, e conviene dirlo con
precisione.

- Una sequenza di posizioni, ciascuna con un vettore di dimensione
  fissa.
- Un'operazione che, per ogni posizione, sceglie da quali altre
  posizioni prendere e che cosa portarne. Il criterio di scelta e la
  trasformazione sono pesi.
- Un'operazione che trasforma il vettore di una posizione senza
  guardare le altre. Anche questa è fatta di pesi.
- La somma. Ogni operazione aggiunge il proprio risultato a ciò che
  c'era.
- Un numero fisso di ripetizioni di questo ciclo.
- In uscita, una distribuzione sul segno successivo. Il segno scelto
  torna in ingresso come una posizione in più.

Fuori dal passaggio c'è un secondo meccanismo fisso. La correzione dei
pesi secondo l'errore di previsione, che opera durante l'addestramento
e non dopo.

La prima cosa che si vede è questa.

> **Anche in un trasformatore le specie di operazione sono fisse e
> poche. Ciò che si impara è a quali condizioni si applicano e che
> cosa trasportano.**

È la divisione del
[sedicesimo testo](2026-11-15-schemi-di-formazione.md), §3.1. La mossa
non si impara, la condizione e la misura sì. L'assunzione del settimo
testo è dunque meno ardita di come era formulata. «In un LLM le
operazioni sono apprese» va letto così. Sono apprese le condizioni di
un repertorio fisso di operazioni. È ciò che chiediamo al terzo piano.

La differenza vera sta altrove, e il §3 la cerca.

## 2. Voce per voce

| | Nel nucleo del capitolo 38 | In un trasformatore |
|---:|---|---|
| 1 | **Il formato.** Luoghi, riempitivi, sostegni, chiuso sotto legare e sovrapporre | Vettori. Chiuso sotto la somma per costruzione. Il legare non è dato dall'architettura. Se c'è, è appreso e approssimato. Il campo e i pesi hanno due formati diversi (sesto testo) |
| 2 | **Le due operazioni** di formazione | Dentro il passaggio non c'è formazione duratura. La fa la correzione dei pesi, da fuori |
| 3 | **L'economia** | L'errore di previsione, durante l'addestramento. Nessun criterio esplicito dentro il passaggio |
| 4 | **Il rientro** | Fra uno strato e il successivo è gratuito. Oltre la profondità fissa passa solo dal testo prodotto, che rientra come ingresso |
| 5 | **La registrazione** di origine, dipendenze, formazione | Assente per ciò che sta nei pesi. Per ciò che sta nel contesto, il testo d'origine è presente e si può guardare |
| 6 | **Il luogo aperto** che resta con una forma | Nessun oggetto dedicato. Ciò che manca resta, al più, implicito nei vettori, e si conserva oltre il passaggio solo se viene scritto |
| 7 | **La risorsa e il residuo** | Il calcolo per segno è fisso, quindi termina sempre. Quanto generare lo sceglie il modello entro un tetto esterno. Non lascia una traccia leggibile di ciò che non ha guardato |
| 8 | **Il ritiro come strato** | Nel contesto una correzione scritta può essere seguita. Nei pesi un ritiro non è affidabile e non porta con sé le conseguenze, anche con le tecniche che modificano i pesi direttamente |

Quattro righe meritano un commento.

**Riga 4.** Il ragionamento scritto passo per passo, che i modelli di
frontiera usano, è rientro attraverso il proprio testo. È la stessa
struttura del [capitolo 35](2026-12-13-quando-la-risposta-e-lontana.md).
Passi di lunghezza limitata, il cui prodotto torna come ingresso. Là
si diceva che un problema lontano si raggiunge così. Qui si vede che
l'altro sistema fa lo stesso, con un formato del rientro diverso. Il
suo è la lingua. Il nostro è il formato unico.

**Riga 7.** Un calcolo che termina sempre e non lascia residuo non può
distinguere le tre assenze del
[capitolo 32](2026-12-13-cercare-in-una-conoscenza-che-cresce.md), §2.
Non c'è, non l'ho trovato, non ho cercato. È una spiegazione
plausibile di un difetto noto, la risposta inventata detta con la
stessa sicurezza di una risposta vera. La offro come ipotesi. È
un'affermazione su ciò che un modello addestrato fa, e non segue dalla
sola architettura. Un modello può avere imparato a rappresentare in
qualche misura la propria incertezza.

**Righe 5 e 8.** Il sesto testo, §6, nominava due differenze. Che un
modello non può leggere ciò che sa, e la permanenza immediata. La
registrazione e il ritiro sono ciò che le rende usabili. Il legame
l'ho fatto io.

## 3. Dove sta la differenza vera

Se le operazioni sono fisse in entrambi e le condizioni apprese in
entrambi, che cosa separa i due sistemi? Tre cose.

### 3.1 Quanto è stato appreso

Un modello di frontiera ha imparato le proprie condizioni da una
quantità di testo che nessuno può scrivere a mano e che nessuna
conversazione può sostituire. Nei termini del capitolo 38 il suo seme
è vuoto e il suo appreso è enorme.

Il nostro sistema giovane è l'opposto. Il seme è quasi tutto.

Ne segue che nessun elenco di capacità, da solo, decide il confronto.
Decide il ritmo a cui il seme viene sostituito da appreso, cioè quanto
si ricava da ogni testo letto. Il
[capitolo 34](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md) dice
che cosa si può ricavare. Non dice quanto in fretta.

Si può scrivere la grandezza che conta, senza conoscerne il valore.

> Testi da leggere = schemi necessari ÷ (schemi formati per testo ×
> frazione che regge alla revisione)

I tre termini sono tutti ignoti. Il primo dipende da quanto gli schemi
si riusano, ed è la scommessa dell'[undicesimo testo](2026-11-15-altezza-dei-gradini.md)
sull'altezza. Il secondo e il terzo si misurano appena il giro del
capitolo 29 gira su testi veri. **È la prima misura da fare quando la
fase di studio finisce**, perché decide se il resto ha una scala
praticabile.

Un vantaggio c'è, ed è quello che giustifica il tentativo. Un sistema
che scrive in modo discreto forma da un caso. È la permanenza
immediata del primo testo, §8. Se in più registra le formazioni, sa di
quale caso avrebbe bisogno per pagare il debito. Il capitolo 28 è su
questo. Un modello addestrato per correzione dei pesi ha di solito
bisogno di più ripetizioni, anche se alcune sequenze le trattiene dopo
pochissime esposizioni. Dentro il
contesto impara in fretta, ma ciò che impara svanisce.

### 3.2 La somiglianza

Il primo testo lo chiamava il problema più profondo. Un vettore mai
visto ma vicino a uno visto segue lo stesso percorso. Un simbolo non
ha vicini.

Che cosa ha messo la serie al posto della vicinanza? L'[ottavo
testo](2026-11-15-ipotesi-scomoda.md), §3, ha già dato la risposta di
principio. Due cose sono simili quando hanno antenati comuni
nell'ordine degli schemi, e ciò che si impara da un caso passa a ciò
che condivide con esso degli antenati. Somiglianza, grado, pertinenza
e propagazione sono domande rivolte a un solo ordine. Quel testo
poneva una condizione, l'unicità della struttura. Nessuna seconda
struttura deve rispondere per conto proprio a una di quelle domande.

La serie ha tre modi di interrogare quell'ordine, alcuni dai testi 16
e 22. Nessuno è una grandezza continua.

| Ciò che la vicinanza dà | Il surrogato | Dove |
|---|---|---|
| Un caso nuovo trattato come quelli simili | La classe, formata generalizzando e tenuta con i suoi debiti | Sedicesimo, 28 |
| Sapere quanto fidarsi del trasferimento | Quanto variavano i casi da cui la classe è nata | 28, §3.1 |
| Un ordine fra candidati quasi equivalenti | Il conto degli usi riusciti, per casella | [Ventiduesimo](2026-12-13-giudizio-graduato.md), 36 |

Il surrogato ha un pregio e un limite.

Il pregio. Una classe sa da che cosa è nata. La vicinanza fra due
vettori non dice per quale ragione sono vicini, e una ragione
sbagliata non si può ritirare da sola.

Il limite. Una classe esiste solo dopo che qualcosa l'ha formata. La
vicinanza c'è subito, per ogni coppia, anche per quelle a cui nessuno
ha pensato. Un sistema fatto di classi è cieco alle somiglianze che
non ha ancora nominato. È la forma che prende qui la rigidità prevista
dal primo testo, e il
[capitolo 30](2026-12-13-origine-delle-caratteristiche.md) la riduce
solo per ciò che era presente negli episodi.

Non credo che la teoria, così com'è, chiuda questo punto. Lo tiene
aperto con un nome.

C'è poi una verifica che i capitoli recenti devono a quello antico.
Hanno introdotto registri, conti, robustezze, carichi. Se ciascuno
diventa una tabella a parte, l'ipotesi scomoda dell'ottavo testo
ritorna. Più oggetti che possono non accordarsi. Il
[capitolo 41](2026-12-13-la-teoria-in-una-pagina.md) fa il controllo,
grandezza per grandezza.

### 3.3 Molti vincoli insieme

In un passaggio di un trasformatore tutte le posizioni si aggiornano
insieme, più volte. Una lettura si assesta sotto molti vincoli deboli
contemporaneamente. Il [tredicesimo testo](2026-11-15-inferenza-macroscopica.md)
ne parlava come rilassamento.

Il giro del capitolo 29 lavora un luogo alla volta, in ordine di
costo. È più lento quando i vincoli sono molti e deboli. È più
controllabile, perché ogni riempimento ha una ragione che si può dire.

Il capitolo 37 prevedeva per questo un profilo. Vantaggio dove serve
tenere distinte le origini e ritirare. Svantaggio dove la lettura
giusta emerge da molti indizi nessuno dei quali decide. Il confronto
dei nuclei dà la ragione di quel profilo.

## 4. Il termine di paragone giusto

C'è un'osservazione che cambia con chi ci si confronta.

Un modello di frontiera usato come agente non lavora da solo. Intorno
gli viene costruito qualcosa. Uno spazio dove scrivere i passi
intermedi. Una memoria in file che sopravvive alla conversazione. La
ricerca di documenti con il rinvio alla fonte. Il registro delle
azioni compiute. Un elenco di cose da fare che resta aperto.

Mettiamo queste aggiunte accanto alle voci del capitolo 38.

| Aggiunta esterna al modello | Voce del nucleo che sostituisce |
|---|---|
| Lo spazio per i passi intermedi | 4, il rientro oltre la profondità fissa |
| Il rinvio alla fonte nei documenti recuperati | 5, la registrazione dell'origine |
| L'elenco delle cose da fare | 6, il luogo aperto |
| Il registro di ciò che è stato cercato e fatto | 7, il residuo |
| La memoria in file, che si può correggere | 8, il ritiro, e la permanenza |

> **Le voci 4–8 del nucleo del capitolo 38 somigliano a ciò che,
> intorno a un modello di frontiera, viene costruito da fuori.**

La corrispondenza è larga. Il rientro attraverso il testo prodotto è
già nell'architettura. Un registro delle azioni non è un residuo di
ciò che non si è guardato. Un file che si sovrascrive è il contrario
di un ritiro come strato. Le aggiunte esterne coprono lo stesso
bisogno e non soddisfano gli stessi obblighi.

Non l'avevo cercato. Tre di quelle voci erano venute dai capitoli 29–35,
ragionando su che cosa serve per chiudere un giro. La coincidenza è
un indizio che l'elenco non è arbitrario. Non è una prova. Chi
costruisce quelle aggiunte e chi ha scritto questi capitoli hanno
letto le stesse cose.

La differenza è nel modo. Là sono testo, che il modello deve leggere a
ogni turno e che può leggere male. Qui sarebbero struttura. Un'origine
registrata come dipendenza non si può leggere male. Si può non averla.

Ne segue che il termine di paragone corretto non è il modello nudo. È
il modello con ciò che gli si costruisce intorno. E il confronto più
istruttivo è sulle prove in cui quelle aggiunte testuali cedono.
Conversazioni lunghe in cui un'origine viene confusa. Correzioni che
non raggiungono una conclusione già tratta. Ricerche interrotte
riferite come complete. Il capitolo 37 ha queste famiglie. Qui ricevono
una ragione.

## 5. Che cosa ne segue

**L'assunzione del settimo testo si divide in due.** La parte «le
operazioni sono fisse, le condizioni si imparano» vale per entrambi i
sistemi. Non era quella in dubbio. La parte rischiosa del settimo
testo era, ed è, un'altra. Che le condizioni si possano imparare in numero sufficiente
leggendo, senza la correzione dei pesi e senza la vicinanza. È il
§3.1 più il §3.2.

**La teoria fa una previsione sul proprio fallimento.** Se fallisce,
fallisce in uno di due modi riconoscibili. Il ritmo del §3.1 è troppo
basso, e il sistema resta seme. Oppure il ritmo è buono e il sistema
resta rigido, perché le classi formate non coprono le somiglianze che
servono. Sono misurabili separatamente.

**La teoria dice anche dove non ha senso inseguire.** Sulla quantità
di conoscenza generale un sistema che legge un testo alla volta non
raggiunge un modello addestrato su una biblioteca. Può raggiungerlo, e
superarlo, su ciò che in una conversazione o in un lavoro si impara
strada facendo e deve restare. Il confronto del capitolo 37 andrebbe
pesato così.

**Resta aperta la via mista.** L'ottavo testo, §7.2, e il capitolo 35,
§7, la nominano. Il
[dodicesimo testo](2026-11-15-esatto-e-graduato.md) trattava l'esatto
e il graduato come due regimi dello stesso sistema. Niente in questo
confronto vieta che un ordine graduato fra candidati venga da una
misura di vicinanza appresa altrove, purché decida solo l'ordine. Il
capitolo 32, §3.1, dà la condizione. Un ordine può ritardare e non
deve escludere. Non la sviluppo. I principi del progetto escludono di
appoggiarsi a un'intelligenza esterna, e la questione è se una misura
di vicinanza lo sia.

## 6. Dove questo capitolo può essere sbagliato

- La descrizione del §1 è dell'architettura di base. I sistemi di
  frontiera hanno varianti che non conosco in dettaglio, e alcune
  potrebbero toccare le righe 4 e 7.
- La riga 7 e il suo commento attribuiscono un difetto a una causa.
  Altre cause sono possibili, e la più ovvia è che l'addestramento
  premia una risposta fluente.
- La tabella del §4 fa corrispondere cinque aggiunte a cinque voci.
  Ho scelto io quali aggiunte elencare.
- Una revisione indipendente ha corretto più punti. Che un modello
  «non possa» distinguere le tre assenze era troppo. Ci sono indizi
  di segnali interni per ciò che conosce e non conosce. Che il suo
  seme sia vuoto è falso con la definizione del capitolo 38. Il
  vocabolario dei segni, le istruzioni di sistema e i dati curati sono
  seme. La riga 1 non ha una voce per i contesti, che il capitolo 38,
  §4, ha messo nel formato. Un trasformatore non ha una separazione di
  mondi nella struttura. La divisione fra operazioni fisse e
  condizioni apprese non è quella del sedicesimo testo, §3.1, che
  riguarda le mosse di formazione. La mossa di formazione fissa di un
  trasformatore è la correzione dei pesi.
- La formula del §3.1 suppone una resa costante per testo. Il
  capitolo 40 mostra che cala.
- «Impara da un caso ciò che gli basta un caso per imparare» era una
  proprietà del modello del capitolo 28, dentro una classe fissata di
  regole. Non è una misura.

## 7. Precedenti e debiti

Citati a memoria.

- Vaswani e altri, *Attention Is All You Need*, 2017. L'architettura
  descritta al §1.
- Elhage e altri, *A Mathematical Framework for Transformer Circuits*,
  2021. La lettura di un trasformatore come operazioni che leggono e
  scrivono su un canale comune per somma. Il primo testo della serie
  ne dipende.
- Smolensky, *Tensor Product Variable Binding*, Artificial
  Intelligence, 1990, già nel sesto testo. Il legare come operazione
  che un mezzo vettoriale deve procurarsi.
- Lewis e altri, *Retrieval-Augmented Generation*, 2020. Il recupero
  di documenti come aggiunta esterna al modello.
- Wei e altri, *Chain-of-Thought Prompting*, 2022. Il ragionamento
  scritto come rientro attraverso il proprio testo.
- Lake, Ullman, Tenenbaum e Gershman, *Building Machines That Learn
  and Think Like People*, Behavioral and Brain Sciences, 2017.
  L'apprendimento da pochi casi come differenza fra le persone e i
  sistemi addestrati per correzione.
