# L'inferenza macroscopica

> **Statuto.** Teoria, tredicesimo documento. Apre una linea nuova rispetto ai
> dodici precedenti, su una domanda posta da F. (15 novembre 2026):
>
> *«Un LLM deriva, fa induzione, inferenza, opera passaggi logici. Ma quello è
> un comportamento chiuso, operato in quanti di razionalità. La questione del
> continuo fa emergere una coagulazione di attivazioni, o comunque di
> cooperazione, che sul livello aggregato opera inferenza. Capiamo benissimo
> che non è un circuito, ma il comportamento finale può essere descritto come
> un circuito. Quindi la questione è: se quello che emerge esiste ed è
> descrivibile come circuito, perché la macchina che lo sintetizza deve per
> forza essere continua?»*
>
> Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei flussi, «A»
> gli autoproblemi, «N» la dinamica discreta, «P» il paesaggio, «G» l'altezza
> dei gradini, «E» esatto e graduato, «I» l'illeggibilità dei pesi.
>
> **Che cosa questo documento fa.** Separa tre cose che la domanda tiene
> insieme — *eseguire* l'inferenza, *descriverla*, *sintetizzarla* — e chiede
> per ciascuna se il continuo sia necessario. Arriva a una risposta in una
> riga, e a un concetto che i dodici documenti avevano sfiorato senza
> nominarlo: la differenza fra una struttura che **nuclea** e una che viene
> **proposta**.
>
> **Livelli.** §2 riporta due risultati riletti in questa sessione e altri a
> memoria. Il resto è argomento mio.

---

## 1. Tre domande in una

La domanda di F. contiene una premessa e una conclusione messa in dubbio.

*Premessa.* In un LLM l'inferenza è un fenomeno **macroscopico**: non c'è un
pezzo che sia «la regola». C'è una cooperazione di moltissimi contributi che,
al livello aggregato, si comporta come se la regola ci fosse — e si comporta
così in modo netto, a passi distinti.

*Dubbio.* Se ciò che emerge si lascia descrivere come un circuito, perché
servirebbe una macchina continua per averlo?

Per rispondere bisogna tenere distinte tre attività, perché «la macchina che
lo sintetizza» può voler dire cose diverse:

1. **eseguire** l'inferenza emersa;
2. **descriverla** come circuito;
3. **sintetizzarla** — farla nascere dove non c'era.

La risposta è diversa per ciascuna.

---

## 2. Che cosa si sa

### 2.1 L'inferenza a passi esiste, ed è intrecciata con altro

Si è già visto (T§2) che dentro un modello un ragionamento a due passi
materializza l'intermedio — *Dallas*, poi *Texas*, poi *Austin* — e che
sostituendo l'intermedio cambia la conclusione. È un passo logico netto. Ma
nello stesso caso il percorso a due passi **convive** con un percorso
scorciatoia; nell'addizione due vie parallele vengono ricombinate; e la
spiegazione che il modello dà di ciò che ha fatto non corrisponde a ciò che
ha fatto.

*A memoria, non riverificato* (la ricerca non ha restituito la fonte): nei
compiti di ragionamento logico i modelli mostrano gli stessi effetti di
contenuto delle persone — sono più accurati quando la conclusione è credibile
e meno quando è logicamente valida ma implausibile.

L'inferenza macroscopica è dunque **a forma di logica, non logica pura**: i
quanti ci sono, e hanno un alone.

### 2.2 Il circuito si forma per gradi, e compare di colpo

Lo studio più utile per questa domanda riguarda reti piccole addestrate su
un'operazione aritmetica, in cui la capacità di generalizzare compare
*all'improvviso*, molto dopo che la rete ha imparato a memoria gli esempi. Gli
autori hanno ricostruito per intero l'algoritmo che la rete finisce per usare
e hanno trovato che l'addestramento attraversa **tre fasi continue**:
memorizzazione, formazione del circuito, pulizia. La comparsa improvvisa non è
un salto: nasce dall'**amplificazione graduale** di meccanismi strutturati già
presenti nei pesi, seguita dalla rimozione delle componenti che memorizzavano
(Nanda et al. 2023; riletto in questa sessione).

Due cose vanno trattenute. Il circuito finale è **descrivibile esattamente**
— è un algoritmo, con una formula. E per un lungo tratto, prima di
manifestarsi, **esiste in una forma che non è ancora un circuito**: una
tendenza debole, mescolata a un altro meccanismo che fa lo stesso lavoro in
un altro modo.

### 2.3 Quando un livello macroscopico è «chiuso»

La parola che F. usa — *comportamento chiuso* — ha un significato tecnico
preciso. Un quadro recente definisce quando un processo macroscopico può
essere trattato come *software*, cioè indipendentemente da ciò che lo
realizza, distinguendo tre forme di autosufficienza: informazionale, causale,
computazionale. In sostanza: un livello è chiuso quando, per prevedere e per
intervenire sulle sue variabili aggregate, **bastano le variabili
aggregate** — i dettagli sottostanti non aggiungono niente (Rosas et al. 2024;
riletto in questa sessione). Fra gli esempi studiati c'è il richiamo di una
memoria in una rete associativa: la proiezione dell'attività sui ricordi
immagazzinati è un livello chiuso.

*A memoria:* la tesi classica per cui uno stesso livello di descrizione può
essere realizzato da substrati diversi; il dibattito degli anni ottanta fra
chi sosteneva che il livello simbolico sia una descrizione approssimata,
emergente, di una dinamica che simbolica non è, e chi sosteneva che la
sistematicità del pensiero richieda una struttura simbolica vera; la sintesi
di organismi affidabili da componenti inaffidabili.

---

## 3. Eseguire: il continuo non serve

La prima risposta è la più netta.

Se un comportamento è descrivibile come un circuito — se esiste una
descrizione a un livello aggregato che ne predice gli esiti — allora quel
circuito **può essere realizzato da qualunque cosa** lo realizzi. È ciò che
«descrivibile a un livello» significa. Un calcolatore digitale è fatto di
componenti continue, e la logica che vi gira non lo sa.

Per l'esecuzione, dunque: se l'inferenza macroscopica è chiusa nel senso del
§2.3, **una macchina discreta la può eseguire**, e la può eseguire meglio —
senza l'alone del §2.1.

La condizione è il *se*. Ci torno al §5.

---

## 4. Sintetizzare: che cosa fa, esattamente, il continuo

La domanda vera di F. è sulla sintesi. Qui il §2.2 è decisivo, e dice una cosa
che i documenti precedenti avevano approssimato.

N e P ragionavano così: nel continuo una distinzione nasce minima e cresce
per gradi; nel discreto deve superare una soglia per esistere (P§5.2). Il
rimedio era tenere i candidati «a credito» (P§5.3).

Il §2.2 mostra che la differenza è **più profonda di una soglia**. Durante la
formazione, ciò che c'è nei pesi *non è un circuito piccolo*. Non è il
circuito finale al dieci per cento. È qualcosa che **non ha la forma di un
circuito**: una disposizione debole, distribuita, sovrapposta a un meccanismo
diverso che sta facendo lo stesso lavoro. Diventa descrivibile come circuito
solo alla fine, quando l'amplificazione l'ha reso dominante e la pulizia ha
tolto il resto.

Questo dà un nome a ciò che il continuo fa, e che finora la serie aveva
chiamato in modi diversi senza vedere che era una cosa sola:

> **Nucleazione.** In un mezzo continuo una struttura può cominciare a
> esistere **senza che nessuno l'abbia proposta**: come una fluttuazione che,
> rendendo un poco, viene amplificata. Nel momento in cui comincia non è
> ancora una struttura; non ha parti che si possano nominare; non è
> un'ipotesi che qualcuno abbia formulato.

È la «coagulazione» di cui parla F. Ed è la stessa cosa che G§3.3 chiamava
«scoperta di regolarità lungo dimensioni che nessuno aveva proposto», che
I§6 chiamava «imparare senza rappresentare che cosa si sta imparando», che
P§5.2 chiamava «nascere minimo e crescere per gradi».

L'immagine giusta è quella di un cristallo. Un reticolo cristallino è una
struttura discreta — ha una cella, si descrive con pochi numeri — ed emerge da
un mezzo continuo. Lo si potrebbe costruire atomo per atomo, da fuori:
servirebbe **conoscere già la struttura**. La natura lo fa crescere da un
nucleo, per rilassamento: non serve conoscerla, perché la struttura è il
punto a cui il rilassamento porta.

Di qui la risposta alla domanda di F., in una riga:

> **Il continuo non è necessario perché il circuito esista, né perché giri.
> È — per quanto se ne sa — ciò che permette di trovarlo senza conoscerlo
> prima.**

Una macchina discreta che volesse *sintetizzare* lo stesso circuito non
avrebbe la nucleazione. Avrebbe la **proposta**: qualcuno o qualcosa formula
la struttura come ipotesi, intera e nominabile, e poi la si mette alla prova.

---

## 5. Descrivere: fin dove arriva la chiusura

Resta il *se* del §3. Quanto dell'inferenza macroscopica è davvero chiusa?

**A livello del testo, la chiusura è forte.** Quando un modello ragiona
scrivendo, ogni passo scritto è un oggetto discreto, e un modello a cui si
desse solo quel testo potrebbe proseguire. Il testo è il livello a cui i
«quanti di razionalità» sono quanti in senso proprio. Va ricordato che non è
una chiusura completa dentro un singolo calcolo: le posizioni successive
leggono anche lo stato interno delle precedenti, non solo le parole, e il
bersaglio di una frase può essere scelto prima di essere detto (T§2, fatto 9).

**A livello delle caratteristiche interne, la chiusura è parziale.** I
circuiti tracciati sono leggibili per una parte dei casi; gli autori stessi
dicono che il modello sostitutivo cattura l'originale in modo incompleto, e
l'unità di descrizione non è canonica (I§2.1).

**L'alone non è chiuso.** Gli effetti di contenuto del §2.1, la convivenza con
la scorciatoia: lì il passaggio «logico» dipende da ciò che il livello
aggregato non contiene.

Ne viene una descrizione onesta di che cos'è il «circuito» di cui si parla. È
una **teoria efficace**: vale in un regime — i casi tipici, ben dentro ciò che
il modello ha visto — e si deteriora ai bordi. Come la termodinamica descrive
un gas senza nominare le molecole e smette di bastare vicino a una
transizione, il circuito descrive l'inferenza del modello dove l'inferenza è
netta, e non la descrive dove il modello sta interpolando fra casi.

Ciò che una macchina discreta eseguirebbe, eseguendo «il circuito», è dunque
**la teoria efficace, non il fenomeno**. Dove la teoria vale, la macchina
discreta è uguale o migliore. Dove non vale — ai bordi — il modello continuo
fa ancora *qualcosa*, graduato e non sempre giusto; la macchina discreta si
ferma. È il profilo di E, ritrovato per un'altra strada.

---

## 6. Perché nel continuo emerge qualcosa di discreto

C'è una domanda che sta sotto quella di F. e va detta: se il mezzo è continuo,
perché ciò che emerge ha i *quanti*? Perché non un ragionare sfumato?

Tre ragioni, e la prima è quella che conta.

**Perché il discreto sta nei dati.** Un modello impara dal testo, e il testo è
ragionamento umano scritto: parole distinte, proposizioni distinte, passi
distinti. La lingua è un sistema simbolico. Un procedimento che comprime il
testo trova la struttura discreta **perché c'è**. I quanti di razionalità non
li ha inventati il continuo: stavano nel corpus, e il continuo è stato il modo
di arrivarci.

**Perché il discreto è il codice efficiente.** Quando ci sono molte più cose
da rappresentare che dimensioni, la soluzione che spreca meno è farne poche
attive alla volta, nettamente. La nettezza è una conseguenza della
ristrettezza (T§1.3).

**Perché l'aggregato è netto.** Molti contributi deboli e inaffidabili, sommati
e fatti passare per una soglia, danno un esito affidabile: è il modo classico
di ottenere affidabilità da componenti inaffidabili. La nettezza del passo
macroscopico è **collettiva**, come la nettezza di una transizione di fase è
una proprietà del numero. Una macchina discreta ha la nettezza gratis — una
regola è netta — e non ha il collettivo che la produce: per questo non ha
nemmeno l'alone.

La prima ragione ha una conseguenza che riguarda il progetto alla radice. Se i
quanti stanno nei dati, allora **la struttura che si cerca è indipendente dal
modo in cui un modello l'ha trovata**. Un'altra strada per trovarla non è
esclusa da niente di ciò che si sa.

---

## 7. Nucleazione e proposta

La distinzione del §4 riordina la teoria dei dodici documenti, e conviene
dirlo esplicitamente.

Tutta la dinamica che N ha costruito è una **dinamica di proposta**. Ha tre
sorgenti, emerse una per volta: la *ricorrenza* (ciò che compare insieme viene
generalizzato), l'*arresto* (ciò che resta inspiegato indica lo schema che
manca), il *bivio* (due letture concorrenti indicano lungo che cosa contare,
E§5). E una quarta, esterna: l'*interlocutore*.

In tutte e quattro la struttura candidata **esiste come oggetto prima di
essere tenuta**: è uno schema, ha parti, si può nominare, e viene messa alla
prova. Non c'è mai un momento in cui una cosa che non è ancora uno schema sta
cominciando a esserlo.

Il confronto fra le due maniere si può fare punto per punto.

| | nucleazione | proposta |
|---|---|---|
| da dove viene la struttura | da una fluttuazione che rende | da una sorgente che la formula |
| che cosa c'è all'inizio | qualcosa che non è ancora una struttura | una struttura intera, debole |
| che cosa serve | un mezzo in cui le parti non siano separate | un formato in cui le ipotesi si scrivano |
| che cosa trova | anche ciò che nessuno avrebbe formulato | solo ciò che una sorgente sa formulare |
| che cosa lascia | una disposizione senza sorgente | uno schema con la sua storia |
| come sbaglia | assestando ciò che è plausibile | non proponendo ciò che servirebbe |

L'ultima riga a sinistra è l'alone del §2.1; l'ultima a destra è la quarta
casella di G. **Sono lo stesso limite visto dalle due parti**: la nucleazione
trova ciò che non sa giustificare; la proposta giustifica solo ciò che sa
trovare.

Con questa distinzione il lungo inseguimento del «punto più esposto» riceve la
sua forma definitiva. Non era: *il discreto raggiunge la soglia?* Era:

> **Quanta della struttura della lingua può essere *proposta*, e quanta deve
> *nucleare*?**

G ed E hanno dato una risposta parziale: la grammatica, i fatti, i
riferimenti, e le preferenze che un bivio nomina, possono essere proposti. Ciò
che non decide fra letture — il tatto, la misura, la naturalezza del dire —
non ha una sorgente che lo proponga.

---

## 8. Una terza possibilità, che la domanda di F. apre

La domanda di F. contiene implicitamente una terza via, e va detta perché non
è nessuna delle due strade di O§7.2.

Se il continuo serve a **trovare** il circuito, e il circuito trovato è
descrivibile e chiuso (dove lo è), allora la sintesi e l'esecuzione possono
essere **affidate a macchine diverse**. La macchina continua nuclea; ciò che ha
nucleato, dove si lascia descrivere, viene **raccolto** in forma articolata; e
da lì in poi gira, si corregge e si ritira nella forma articolata.

Non è «un LLM più una base di conoscenza». È un rapporto preciso fra i due: la
macchina continua è la **sorgente di proposte** che al discreto manca — la
sola capace di proporre ciò che nessuno ha formulato — e la forma articolata è
ciò che alla macchina continua manca: una sorgente per ciò che sa (I§7), un
ritiro, una traccia.

Va registrato che questa è, quasi alla lettera, **la scommessa fondativa del
progetto**. `PRINCIPLES.md`: *l'addestramento ha scolpito nello spazio latente
dei modelli una struttura funzionale reale … parrot0 è il banco su cui quella
struttura, se esiste, è costretta a rendersi esplicita.* La tesi era che ciò
che un modello fa internamente fosse **descrivibile e riesprimibile**. Il
documento presente dice che cosa quella tesi presupponeva senza dirlo: che il
livello macroscopico sia **chiuso** (§2.3, §5). E dice dove il presupposto
regge e dove no: regge per i quanti; non regge per l'alone.

La scommessa era dunque giusta per metà, e si può dire quale metà. Ciò che un
modello fa **in modo netto** è riesprimibile. Ciò che fa **in modo graduato**
non è riesprimibile *come circuito* — perché non lo è.

C'è però una differenza decisiva rispetto a come la scommessa è stata giocata.
`PRINCIPLES.md` affidava la riespressione all'**introspezione** del modello: il
modello dice come ragiona, e i test dispongono. Ma la spiegazione di un
modello non è la sua traccia (T§2, fatto 6; §2.1): ciò che dice di fare non è
ciò che fa. L'introspezione produce il racconto, non il circuito. Ciò che
*descrive* il circuito viene da fuori — dall'osservazione di ciò che accade
dentro — e, per ammissione di chi lo fa, arriva oggi a una parte dei casi.

---

## 9. Dove questo può essere sbagliato

**La nucleazione può non essere essenziale.** Che la struttura passi per uno
stadio che non è ancora struttura è ciò che si osserva nell'addestramento per
gradiente. Può essere una proprietà di *quel* modo di cercare, non una
necessità: una dinamica di proposta abbastanza ricca potrebbe arrivare agli
stessi circuiti formulandoli. È la possibilità che i documenti N, P, G, E
tengono aperta, e questo documento non la chiude.

**La chiusura può essere più debole di quanto qui si assume.** Se l'alone non
è un contorno ma è ciò che fa funzionare il nucleo — se il passo «netto»
regge solo perché intorno c'è il graduato che lo corregge — allora la teoria
efficace non è eseguibile da sola, e il §3 cade. È la stessa obiezione di
E§8, un piano più su.

**«I quanti stanno nei dati» può essere troppo.** Vale per il testo scritto da
persone che ragionano. Non dice se la struttura sia nel mondo o solo nel modo
in cui se ne è scritto.

**Il risultato del §2.2 viene da reti minuscole su un compito aritmetico.**
Che la formazione dei circuiti nei modelli grandi segua le stesse tre fasi è
un'estrapolazione. La comparsa improvvisa della struttura sintattica (A§3) è
coerente con essa; non la dimostra.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che esista
una dinamica discreta che arrivi a un circuito *senza che nessuna sua parte
sia mai stata un'ipotesi formulabile* — allora la nucleazione non è del
continuo; che i circuiti trovati nei modelli, eseguiti da soli, **non**
riproducano il comportamento nemmeno nei casi tipici — allora il livello non è
chiuso nemmeno al centro; che l'alone risulti descrivibile, a sua volta, come
un circuito più fine — allora non c'è una parte graduata irriducibile, c'è
solo una descrizione ancora incompleta.

L'ultima possibilità è quella che conta di più, ed è aperta: è ciò che chi
traccia i circuiti sta cercando di stabilire.

---

## 10. Che cosa questo documento cambia nei precedenti

- **La serie intera** riceve una distinzione che la riordina: **nucleazione**
  contro **proposta** (§4, §7). Ciò che G§3.3, I§6 e P§5.2 dicevano in tre
  modi è una cosa.
- **P§5.2–5.3** («nascere minimo», «candidati a credito»): la differenza non è
  una soglia. Un candidato a credito è una struttura intera con sostegno
  basso; ciò che nuclea non è ancora una struttura. Il rimedio di P attenua, e
  non equivale.
- **N§5 e E§7** (le sorgenti di mosse: ricorrenza, arresto, bivio,
  interlocutore): sono tutte sorgenti di **proposta**. La teoria non ha una
  sorgente di nucleazione, e il §8 dice quale potrebbe farne le veci.
- **O§7.2** (le due strade): ce n'è una terza, che non le sostituisce ma le
  mette in rapporto — sintesi ed esecuzione affidate a macchine diverse (§8).
- **I§7** («nessuna disposizione orfana»): acquista un secondo uso. Non solo
  per ciò che un sistema articolato consolida da sé, ma per ciò che viene
  raccolto da una macchina che ha nucleato.
- **G§5 ed E§6.1** (i profili): il limite del discreto e l'alone del continuo
  sono **lo stesso limite visto dalle due parti** (§7).
- **`PRINCIPLES.md`**, la scommessa fondativa: presupponeva la chiusura del
  livello macroscopico. Regge per ciò che è netto; e la via scelta per
  riesprimerlo — l'introspezione — produce il racconto, non il circuito (§8).
- **T§5** («la spiegazione non è la traccia»): è la ragione per cui la terza
  possibilità non può poggiare su ciò che il modello dice di sé.

---

## 11. Fonti

Rilette in questa sessione:
- Nanda, Chan, Lieberum, Smith, Steinhardt, *Progress measures for grokking via
  mechanistic interpretability*, ICLR 2023 — le tre fasi continue;
  l'amplificazione graduale; l'algoritmo ricostruito per intero.
  [arxiv.org/abs/2301.05217](https://arxiv.org/abs/2301.05217v3)
- Rosas et al., *Software in the natural world: A computational approach to
  hierarchical emergence*, 2024 — chiusura informazionale, causale,
  computazionale; il richiamo in una rete associativa come livello chiuso.
  [arxiv.org/abs/2402.09090](https://arxiv.org/pdf/2402.09090)
- Anthropic 2025 e Leask et al. 2025 (già citati in T e I).

A memoria, non riverificate (per le prime due la ricerca non ha restituito
fonti): gli effetti di contenuto nel ragionamento dei modelli; l'astrazione
causale come criterio di fedeltà di una descrizione ad alto livello; la
realizzabilità multipla; il dibattito sul livello subsimbolico e sulla
sistematicità; la sintesi di organismi affidabili da componenti inaffidabili;
la rottura di simmetria e la crescita dei cristalli come immagine.

Dal progetto: `PRINCIPLES.md` (la tesi, la scommessa, «l'introspezione
propone, i test dispongono», e la riserva onesta sull'equivalenza funzionale).
