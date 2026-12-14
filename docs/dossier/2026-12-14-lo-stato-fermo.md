# 67. Lo stato fermo

> **Statuto.** Un principio, tre condizioni e un criterio. Nessun conto
> e nessuna prova sul motore. Il principio è nato in un dialogo con F.
> del 13 e 14 dicembre 2026. L'immagine del §II, la frase «per processo
> e non per gradiente» e la correzione del §V sono sue. Tre mie
> affermazioni di quel dialogo sono ritirate al §VII. Seconda stesura,
> dopo una revisione indipendente. Le correzioni sono in fondo.
>
> **Che cosa viene da prima.** Il principio non è nuovo nella serie.
> [Ancoraggio, accoppiamento, scala](2026-11-15-ancoraggio-accoppiamento-scala.md)
> diceva già che la comprensione è un rilassamento sotto vincoli e un
> punto fisso. [Autoproblemi e grammatica](2026-11-15-autoproblemi-e-grammatica.md)
> diceva che leggere una frase è lasciare che il campo si assesti, e al
> §2.5 e al §6 che i punti fissi non sono unici e che ce n'è uno
> coerente e sbagliato. Il luogo aperto che resta con una forma è del
> capitolo 29 e una voce del nucleo
> ([capitolo 38](2026-12-13-che-cosa-non-si-impara.md)). Le tre
> differenze vere fra i due nuclei sono del
> [capitolo 39, §3](2026-12-13-due-nuclei-a-confronto.md). Il punto
> fisso minimo di un insieme di occasioni è del
> [capitolo 64, §V](2026-12-13-scegliere-come-imparare.md). Sostegno ed
> esclusione sono del
> [capitolo 60](2026-12-13-quando-basta-una-parte.md).
>
> **Che cosa aggiunge.** Che lo stato fermo include ciò che è rimasto
> aperto e ciò che è rimasto doppio. Tre condizioni perché i due
> sistemi coincidano. Un criterio che si legge su un turno senza un
> termine di paragone. Riduce il posto della scelta per peso fra le
> differenze, senza toglierla.
>
> **Perché questo capitolo e non quello annunciato.** Il capitolo 66
> chiedeva della grana delle classi. I capitoli dal 64 al 66 spiegano
> come una regola potrebbe formarsi. Nessuno dice perché oggi parrot0
> non legge una frase che un LLM legge. Questa è la domanda della
> missione, e qui si torna a lei.

## I. La domanda

Perché un LLM sa fare una cosa e parrot0 no? Tre forme della domanda,
vicine alle tre differenze del capitolo 39.

1. Legge una frase costruita in un modo mai visto.
2. Usa subito, in dieci variazioni, una regola ricevuta in una riga.
3. Tiene insieme venti vincoli deboli in una risposta.

La risposta facile è che l'LLM è approssimato e parrot0 è esatto.
È sbagliata, e il prossimo paragrafo dice perché.

## II. Il liquido e il filo

L'uscita di un LLM non è sfumata. È puntuale. Una parola o un'altra,
mai una via di mezzo. Dentro c'è qualcosa di continuo. Fuori esce filo
di ferro con una forma esatta.

La continuità sta dunque nel calcolo e non nel risultato. Ogni segno è
esatto perché viene estratto da una distribuzione graduata, e una volta
estratto rientra come ingresso. La risposta intera non è un gradiente
sull'ingresso. È il termine di un processo. Quando l'LLM funziona, ciò
che esce ha due proprietà.

- **È stabile.** Ciò che il sistema ne ricava, applicando ancora ciò
  che sa, è già lì.
- **È chiuso sull'ingresso.** Rende conto di ogni suo pezzo.

Questa è una descrizione dell'LLM quando funziona. Quando prende una
lettura in silenzio, o chiude su niente, non lo descrive. Lo dico qui
perché tutto il confronto che segue ne dipende.

## III. Il principio

> **La risposta è lo stato fermo dell'ingresso sotto la conoscenza.
> Quello stato include ciò che è rimasto aperto e ciò che è rimasto
> doppio.**

Detto più piano. Ogni pezzo dell'ingresso agisce su ogni altro
attraverso ciò che il sistema sa. Quando nessun pezzo ha più niente da
cambiare negli altri, ciò che c'è è la risposta.

Per parrot0 la definizione esiste. Un insieme di regole senza
negazione, applicato a un insieme di fatti, ha un solo stato fermo
**minimo**. Ne ha anche altri, più grandi. Il capitolo 64 usava il
minimo per un altro scopo.

Il motore però non lo calcola. Cerca le prove di **un** obiettivo, in
profondità, con tagli sui cicli e un bilancio. Trova una derivazione, e
non l'insieme di ciò che è derivabile. Il principio dice che la
risposta è lo stato minimo, e non la prima derivazione che riesce. La
distanza fra le due cose è il lavoro da fare.

«Minimo» ha un senso preciso. Lo stato minimo contiene soltanto ciò che
ha una derivazione. Uno stato fermo più grande contiene cose coerenti
con il resto e sostenute da niente. **Il sostegno è la minimalità.**

Il liquido e la ricerca sono due modi di arrivarci. L'LLM ci arriva in
un numero fisso di passi, tutto insieme. parrot0 ci arriva un luogo
alla volta.

### Dove il principio promette più di quanto può

Tre limiti, da subito.

**Le regole con negazione.** Con «non si deriva che» lo stato fermo
minimo può non essere unico o non esserci. Le clausole di parrot0 usano
la negazione per fallimento quasi ovunque, e niente nei documenti del
progetto garantisce che siano stratificate. Il limite tocca questo
stesso capitolo. Il residuo di un turno è ciò che **non** è stato
letto, e «le letture sono due» è un conto. Le due condizioni del §IV
chiedono dunque due strati. Sotto, le letture. Sopra, i fatti sulle
letture.

**L'LLM non itera fino a fermarsi.** Fa un numero fisso di strati per
segno. La stabilità si vede lungo la generazione, e in modo
approssimato.

**Chiuso sull'ingresso non vuol dire vero.** Un'allucinazione è uno
stato fermo non minimo. È coerente con la domanda e sostenuta da
niente. Autoproblemi e grammatica lo chiamava il punto fisso sbagliato.
Il principio, senza «minimo», non distingue. parrot0 porta il sostegno
su ogni pezzo e può distinguere. L'LLM no.

## IV. Tre condizioni

Se la risposta è uno stato fermo, i due sistemi sono uguali quando tre
cose valgono.

**1. Lo stato fermo esiste sempre.** Ogni pezzo dell'ingresso è letto, o
è un luogo aperto con i vincoli che il resto gli impone. Nessun pezzo
resta fuori.

**2. Lo stato fermo contiene le proprie alternative.** Se due letture
reggono, il fatto che siano due è derivato e sta nella risposta.

**3. Lo stato fermo costa poco.**

Le prime due sono condizioni sulla conoscenza e sull'inferenza. La
terza è sul calcolo. Questo capitolo tratta le prime due.

### Una parola che nessuno conosce

«Il gorpo ha morso il postino.»

Un LLM non sa che cos'è un gorpo. Legge il resto. È un nome, è animato,
morde, e la frase regge. Sul significato della parola è fermo quanto
parrot0. O glielo si dice, o lo chiede, o lo inventa.

Che cosa serve a parrot0 per fare lo stesso? La forma «X ha morso Y».
Con quella, «gorpo» occupa un posto, e il posto riceve dal resto i suoi
vincoli. È un luogo aperto con una forma. Non serve altro.

Se la catena di addestramento ha portato parrot0 a quella forma, su
questa frase i due sistemi fanno la stessa cosa. Avevo proposto il
fallimento locale come una differenza a sé. Non lo è. È la prima
condizione, e la voce del nucleo esisteva già.

Ne segue anche ciò che F. sostiene della KB viva. Un sistema che sa
dire «ho capito tutto tranne questo» può guidare chi gli parla verso
il pezzo che manca. La domanda giusta è il luogo aperto, detto ad alta
voce. Senza la prima condizione la guida non può cominciare, perché
non c'è un «tutto il resto» da cui chiedere.

## V. Il doppio è un fatto

Quando due letture reggono entrambe, che cosa fa un LLM?

Avevo risposto che tira a sorte secondo la frequenza. È falso. Il
sorteggio è sul prossimo segno. Un segno estratto può anche impegnare
una lettura, ed è così che a volte ne prende una in silenzio. Ma un LLM
che funziona ricava che le letture sono due e lo dice. «Se intendi questo, allora.
Se intendi quello, allora.»

La dualità è dunque essa stessa uno stato fermo. «Su questo ingresso
reggono due letture» è stabile e chiuso sull'ingresso quanto una
lettura sola. Lo stato fermo non sceglie fra le letture. Le contiene,
con la relazione fra loro.

Questo chiede due cose all'inferenza.

**Che le letture si calcolino tutte.** Se la prima che riesce risponde,
la seconda non esiste e nessuno può accorgersi che erano due.

**Che le derivazioni siano fatti.** «Sono due» è una conclusione su ciò
che l'inferenza ha prodotto. Serve che il prodotto sia leggibile
dall'inferenza stessa.

C'è un prezzo. «Sono esattamente due» è una conclusione che una
conoscenza più ricca può smentire, perché domani le letture possono
essere tre. È un'assenza, nel senso del capitolo 32, §2. Se la ricerca
è stata completa è la prima specie, e vale per la conoscenza di oggi.
Se è stata tagliata è la seconda, e non autorizza a dire «due». Il
motore distingue già i due casi nelle prove, con `aggregate` e
`aggregate_incomplete`.

## VI. Che cosa resta della scelta per peso

Il capitolo 39, §3.3, prevedeva uno svantaggio dove la lettura giusta
emerge da molti indizi nessuno dei quali decide. Il principio sposta il
confine di quel caso. Non so di quanto.

Dove un indizio esclude qualcosa, anche poco, agisce come un vincolo.
Le letture che non chiudono con il resto cadono. È esclusione, e
parrot0 la possiede. Molti vincoli piccoli possono fare il lavoro di
uno grande, se agiscono tutti. Due cautele vengono dai capitoli 60 e
32. L'esclusione chiede di coprire tutte le vie, ed è il lato caro. E
far cadere le letture una coppia alla volta non garantisce che ciò che
resta sia coerente nell'insieme.

Dove un indizio non esclude niente e rende soltanto una lettura più
attesa, l'esclusione non ha presa. È questo il caso che il capitolo 39
chiamava debole. Lì l'LLM ha una frequenza e parrot0 ha l'ordine che
l'esperienza dà ai candidati (capitolo 32, §3.1).

Nel dialogo avevo detto che la scelta per peso era ridotta a un
residuo. Non l'ho mostrato. Può darsi che gli indizi che non escludono
siano la parte maggiore. Una teoria nota della lettura, quella di Hobbs
e colleghi, sceglie proprio la prova di costo minimo, e somma i costi.

Avevo anche obiettato che una KB ricca soffoca. Più forme, più letture
per frase. Con il principio l'obiezione cambia posto. Più letture non
sono un problema per la seconda condizione, che le vuole tutte. Sono un
problema per la terza. Resta un'obiezione, sul costo.

## VII. Tre affermazioni ritirate

| Che cosa avevo detto | Perché cade |
|---|---|
| L'LLM è approssimato ovunque | È continuo il calcolo. L'uscita è esatta |
| Il fallimento locale è una differenza a sé | È la prima condizione, e viene dalla forma più il luogo aperto |
| Fra due letture l'LLM tira a sorte | Ricava la dualità. Il sorteggio è sul segno |

## VIII. Il criterio

Le prime due condizioni si leggono su un turno di parrot0, senza un LLM
accanto.

1. **Ogni parola dell'ingresso è stata letta, o è diventata un luogo
   aperto che il sistema sa nominare?**
2. **Se un'altra lettura reggeva, la risposta lo sa?**
3. **La risposta, rimessa dentro, viene letta come ciò che voleva
   dire?**

La terza domanda non è la stabilità del §II. Quella riguarda i fatti
derivati. Questa è un giro di andata e ritorno fra dire e leggere. È
una proprietà diversa, e più facile da controllare. La tengo perché una
risposta che parrot0 non sa rileggere non è stata prodotta dalla stessa
conoscenza con cui legge.

Ciò che so delle clausole, da letture precedenti e senza averle
ricontrollate per questo capitolo. In
[contact.p0](../../kb/core/contact.p0) il residuo di un turno esiste
come oggetto, ed è il materiale della prima domanda. Vale per una
famiglia di costruzioni. La cessione del turno fra le facoltà è
conoscenza, e decide chi risponde. `kb_derivation` espone le prove, e
[conditional-plans.p0](../../kb/core/conditional-plans.p0) tiene due
letture finché una sola è compatibile. Il revisore ha confermato questi
punti e ne ha trovati altri della stessa specie, `turn_contact_ambiguous`
nel contatto, `turn_language_ambiguous` negli arresti,
`pending_disambiguation` nelle questioni. Sono eccezioni, una per
costruzione. La regola del turno è che una facoltà risponde e le altre
tacciono, e [MANTRA.md](../../MANTRA.md) lo dice della facoltà che
vince perché è arrivata prima.

## IX. Dove questo capitolo può essere sbagliato

1. **La tesi che a KB ricca non ci sia differenza.** È di F., ed è una
   scommessa. Il principio la rende dicibile. Non la prova. Serve sapere
   quante battute costa una forma nuova, e quante frasi copre.
2. **La terza condizione.** L'ho lasciata fuori, e può essere quella che
   decide. Calcolare tutte le letture costa più che calcolarne una.
3. **La negazione.** Se lo stato fermo non è unico, «la» risposta non è
   definita. Può darsi che il principio valga solo per la lettura e non
   per la condotta.
4. **Il residuo del §VI.** Se gli indizi che non escludono niente sono
   la maggior parte, la scelta per peso torna a essere la differenza.
5. **La frase costruita in un modo mai visto.** Il gorpo è una parola
   ignota in una forma nota. La prima domanda del §I chiedeva di una
   forma ignota, e non ha avuto risposta. È la somiglianza, che il
   capitolo 39, §3.2, lasciava aperta. Resta aperta. Lo stesso vale per
   la seconda domanda, la regola usata in dieci variazioni.

## Dove si è ridotta l'incertezza

- La differenza fra i due sistemi non è fra sfumato ed esatto. Tutti e
  due producono cose esatte.
- Lo stato fermo è il criterio proposto per la risposta. Il
  [capitolo 68, §V](2026-12-14-due-nomi-una-risposta.md) corregge qui
  la sintesi alla luce del §III. La ricerca può finire al primo testo
  anche quando rimane una seconda richiesta.
- Due condizioni si possono leggere su un turno. Nessun pezzo resta
  fuori. Ciò che è doppio si sa doppio.
- La parola ignota e l'ambiguità non chiedono una voce nuova al nucleo.
  Chiedono il luogo aperto e le derivazioni come fatti. Nelle clausole
  ci sono, costruzione per costruzione, e non come regola del turno.
- Il sostegno è la minimalità dello stato fermo. È ciò che parrot0 ha e
  un LLM no.
- Restano il costo, la forma mai vista, e la scelta per attesa, di cui
  non conosco la misura.

La prossima domanda è una lettura. **Lungo il percorso di un turno, dove
esce un pezzo dell'ingresso senza diventare un luogo aperto, e dove una
seconda lettura smette di essere calcolata?** È una domanda sulle
clausole, e ha una risposta che si può controllare.

## Che cosa è cambiato rispetto alla prima stesura

- Il principio era presentato come nuovo. Due testi di novembre lo
  avevano già, con i suoi primi limiti.
- «L'inferenza lo calcola» era falso. Il motore cerca le prove di un
  obiettivo.
- Mancava «minimo», e con esso il legame fra sostegno e allucinazione.
- Le due condizioni usano negazione e conti. Il limite sulla negazione
  le riguarda.
- Il §VI dava per mostrato che la scelta per peso fosse un residuo. Non
  lo è.
- La stabilità e il giro di rilettura erano confusi.
- La prima e la seconda domanda del §I non hanno risposta, e non era
  detto.
- Il capitolo dei due nuclei è il 39.

## Precedenti e debiti

- van Emden e Kowalski, *The Semantics of Predicate Logic as a
  Programming Language*, Journal of the ACM, 1976. Il significato di un
  programma senza negazione è il suo minimo punto fisso.
- Waltz, *Understanding Line Drawings of Scenes with Shadows*, 1975. Le
  interpretazioni locali che non si accordano con i vicini cadono, e ciò
  che resta può essere più di una. Il §VI è questo.
- Hopfield, *Neural Networks and Physical Systems with Emergent
  Collective Computational Abilities*, 1982. Il calcolo come discesa
  verso uno stato stabile.
- Hobbs, Stickel, Appelt e Martin, *Interpretation as Abduction*, 1993.
  Leggere una frase è trovare ciò che, con la conoscenza, ne rende
  conto per intero. La lettura scelta è la prova di costo minimo, con i
  costi sommati. È una posizione contraria a quella del §VI.
- de Kleer, *An Assumption-based TMS*, 1986, già citato nel capitolo
  64. Tenere insieme più contesti invece di sceglierne uno.
