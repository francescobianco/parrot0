# 67. Lo stato fermo

> **Statuto.** Un principio, tre condizioni e un criterio. Nessun conto
> e nessuna prova sul motore. Il principio è nato in un dialogo con F.
> del 13 e 14 dicembre 2026. L'immagine del §II, la frase «per processo
> e non per gradiente» e la correzione del §V sono sue. Tre mie
> affermazioni di quel dialogo sono ritirate al §VII.
>
> **Che cosa viene da prima.** Che una lettura si assesti sotto molti
> vincoli insieme è del
> [tredicesimo testo](2026-11-15-inferenza-macroscopica.md), che lo
> chiamava rilassamento. Il luogo aperto che resta con una forma è del
> capitolo 29 e una voce del nucleo
> ([capitolo 38](2026-12-13-che-cosa-non-si-impara.md)). Le tre
> differenze vere fra i due nuclei sono del
> [capitolo 40, §3](2026-12-13-due-nuclei-a-confronto.md). Il punto
> fisso minimo di un insieme di occasioni è del
> [capitolo 64, §V](2026-12-13-scegliere-come-imparare.md). Sostegno ed
> esclusione sono del
> [capitolo 60](2026-12-13-quando-basta-una-parte.md).
>
> **Che cosa aggiunge.** Dice che cosa è una risposta, in un modo che
> vale per i due sistemi. Toglie dalla lista delle differenze la scelta
> per peso. Dà un criterio che si legge su un turno senza un termine di
> paragone.
>
> **Perché questo capitolo e non quello annunciato.** Il capitolo 66
> chiedeva della grana delle classi. I capitoli dal 64 al 66 spiegano
> come una regola potrebbe formarsi. Nessuno dice perché oggi parrot0
> non legge una frase che un LLM legge. Questa è la domanda della
> missione, e qui si torna a lei.

## I. La domanda

Perché un LLM sa fare una cosa e parrot0 no? Tre forme della domanda,
una per ciascuna differenza del capitolo 40.

1. Legge una frase costruita in un modo mai visto.
2. Usa subito, in dieci variazioni, una regola ricevuta in una riga.
3. Tiene insieme venti vincoli deboli in una risposta.

La risposta facile è che l'LLM è approssimato e parrot0 è esatto.
È sbagliata, e il prossimo paragrafo dice perché.

## II. Il liquido e il filo

L'uscita di un LLM non è sfumata. È puntuale. Una parola o un'altra,
mai una via di mezzo. Dentro c'è qualcosa di continuo. Fuori esce filo
di ferro con una forma esatta.

La continuità sta dunque nel calcolo e non nel risultato. E il
risultato non è un gradiente sull'ingresso. È il termine di un
processo. Ciò che esce ha due proprietà.

- **È stabile.** Rimesso dentro, non cambia.
- **È chiuso sull'ingresso.** Rende conto di ogni suo pezzo.

## III. Il principio

> **La risposta è lo stato fermo dell'ingresso sotto la conoscenza.
> Quello stato include ciò che è rimasto aperto e ciò che è rimasto
> doppio.**

Detto più piano. Ogni pezzo dell'ingresso agisce su ogni altro
attraverso ciò che il sistema sa. Quando nessun pezzo ha più niente da
cambiare negli altri, ciò che c'è è la risposta.

Per parrot0 non è una novità di sostanza. Un insieme di regole senza
negazione, applicato a un insieme di fatti, ha un solo stato fermo
minimo, e l'inferenza lo calcola. Il capitolo 64 lo usava per un altro
scopo. Il principio dice che **quello** è la risposta, e non la prima
derivazione che riesce.

Il liquido e la ricerca sono due modi di arrivarci. L'LLM ci arriva in
un numero fisso di passi, tutto insieme. parrot0 ci arriva un luogo
alla volta.

### Dove il principio promette più di quanto può

Tre limiti, da subito.

**Le regole con negazione.** Con «non si deriva che» lo stato fermo può
non essere unico o non esserci. Le clausole di parrot0 usano la
negazione per fallimento ovunque. Il principio vale dove le regole sono
stratificate, e altrove è un'aspirazione.

**L'LLM non itera fino a fermarsi.** Fa un numero fisso di strati per
segno. La stabilità si vede lungo la generazione, e in modo
approssimato. Il principio descrive ciò che fa quando funziona.

**Chiuso sull'ingresso non vuol dire vero.** Un'allucinazione è uno
stato fermo, coerente con la domanda e con niente altro. Il principio
non distingue. Lo fa il sostegno, che parrot0 porta su ogni pezzo e
l'LLM no.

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
sorteggio è sul prossimo segno. Sulla lettura, un LLM che funziona
ricava che le letture sono due e lo dice. «Se intendi questo, allora.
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
essere tre. È un'assenza, nel senso del capitolo 32, §2. Vale finché la
ricerca è stata completa, e va detta con quel limite.

## VI. Che cosa resta della scelta per peso

Il capitolo 40, §3.3, e il profilo del capitolo 37 prevedevano uno
svantaggio dove la lettura giusta emerge da molti indizi nessuno dei
quali decide. Il principio lo riduce senza toglierlo.

Dove ci sono molti vincoli, le letture che non chiudono con il resto
cadono. È esclusione, e parrot0 la possiede. Venti vincoli deboli fanno
il lavoro di uno forte se ciascuno esclude qualcosa. Non serve sommarli.
Serve che agiscano tutti.

Resta un caso. Indizi che non escludono niente e rendono soltanto una
lettura più attesa di un'altra. Lì l'LLM ha una frequenza e parrot0 ha
l'ordine che l'esperienza dà ai candidati (capitolo 32, §3.1). Quanto
sia grande questo caso non lo so. Era l'intera differenza, nella mia
prima risposta. Ora è un residuo, di misura ignota.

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

La terza domanda è la stabilità. Una risposta che parrot0 non sa
rileggere è filo che non ha prodotto lui.

Ciò che so delle clausole, da letture precedenti e senza averle
ricontrollate per questo capitolo. In
[contact.p0](../../kb/core/contact.p0) il residuo di un turno esiste
come oggetto, ed è il materiale della prima domanda. Vale per una
famiglia di costruzioni. La cessione del turno fra le facoltà è
conoscenza, e decide chi risponde. `kb_derivation` espone le prove, e
[conditional-plans.p0](../../kb/core/conditional-plans.p0) tiene due
letture finché una sola è compatibile. Sono eccezioni. La regola del
turno, per quanto ne so, è che una facoltà risponde e le altre tacciono.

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
5. **L'LLM descritto qui è quello che funziona.** Quando prende una
   lettura in silenzio, o chiude su niente, il principio non lo
   descrive.

## Dove si è ridotta l'incertezza

- La differenza fra i due sistemi non è fra sfumato ed esatto. Tutti e
  due producono cose esatte.
- Una risposta è uno stato fermo. Per parrot0 è ciò che l'inferenza già
  calcola, se la si lascia finire.
- Due condizioni si possono leggere su un turno. Nessun pezzo resta
  fuori. Ciò che è doppio si sa doppio.
- La parola ignota e l'ambiguità non chiedono un meccanismo nuovo.
  Chiedono il luogo aperto e le derivazioni come fatti, che il nucleo ha.
- Resta il costo, e un residuo di scelta per attesa di cui non conosco
  la misura.

La prossima domanda è una lettura. **Lungo il percorso di un turno, dove
esce un pezzo dell'ingresso senza diventare un luogo aperto, e dove una
seconda lettura smette di essere calcolata?** È una domanda sulle
clausole, e ha una risposta che si può controllare.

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
  Leggere una frase è trovare ciò che, con la conoscenza, la rende
  conto per intero.
- de Kleer, *An Assumption-based TMS*, 1986, già citato nel capitolo
  64. Tenere insieme più contesti invece di sceglierne uno.
