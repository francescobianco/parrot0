# Esatto e graduato

> **Statuto.** Teoria, dodicesimo documento. Affronta quella che l'undicesimo
> ([`2026-11-15-altezza-dei-gradini.md`](2026-11-15-altezza-dei-gradini.md),
> «G») chiamava l'obiezione più seria a se stesso (G§7): *il profilo previsto
> — comprensione esatta forte, graduata debole — presuppone che le due siano
> separabili. Ma leggere correttamente una frase ambigua può richiedere di
> sapere che cosa è plausibile; in quel caso il profilo non è «esatto e poco
> graduato», è «fragile ovunque la frase è ambigua».* Nessun codice, nessuna
> misura, nessun piano. «T» è la teoria dei flussi, «A» gli autoproblemi, «N»
> la dinamica discreta, «P» il paesaggio.
>
> **Che cosa questo documento fa.** Prende l'obiezione sul serio — è fondata —
> e la scompone. Trova che *separabili* vuol dire tre cose; che su due la
> risposta è no; e che la terza, quella che decideva il profilo di G, ha una
> risposta che G non aveva visto: **il giudizio graduato che serve a leggere
> non sta nella casella irraggiungibile.** Ne esce un profilo corretto, e più
> severo di quello di G su un punto diverso.
>
> **Livelli.** §2 riporta un risultato riletto in questa sessione e altri a
> memoria, segnati. Il resto è argomento.

---

## 1. L'obiezione, in tre domande

«Esatto e graduato sono separabili?» contiene tre domande.

1. **Sono due cose distinte?** Cioè: nei sistemi che comprendono, la lettura
   per struttura e il giudizio di plausibilità sono un meccanismo o due?
2. **Una può fare a meno dell'altra?** Un lettore solo esatto, o solo
   graduato, legge bene?
3. **Il graduato che serve all'esatto è quello che un sistema articolato non
   sa acquisire?** G§3 distingueva le tendenze lungo dimensioni che il
   reticolo ha (raggiungibili) da quelle lungo dimensioni che nessuno propone
   (non raggiungibili). In quale delle due sta ciò che serve a leggere?

G§7 le fondeva. Solo la terza decide il profilo.

---

## 2. Che cosa si sa

### 2.1 L'ambiguità è la regola

*A memoria.* Una grammatica abbastanza larga da coprire frasi vere assegna a
una frase di media lunghezza molte letture — spesso centinaia. A che cosa si
attacca un complemento, fin dove arriva una coordinazione, quale dei due nomi
riprende un pronome: quasi ogni frase lunga ha più di un punto così. Non è un
caso limite: è lo stato normale.

### 2.2 Nelle persone le vie sono due, e si separano

Ascoltando frasi attive, le persone le capiscono quasi sempre, plausibili o
no. Con le passive sbagliano in **circa una frase su cinque**, e sbagliano di
più sulle passive *implausibili*: «il cane è stato morso dall'uomo» viene
letto come se a mordere fosse il cane. L'interpretazione che ne è stata data:
una strategia che inferisce in fretta il significato dall'ordine delle parole
e dalla plausibilità dei ruoli **può sovrastare l'analisi sintattica
completa**; le rappresentazioni che ne risultano sono «abbastanza buone», non
esatte (Ferreira 2003; riletto in questa sessione). Una replica ha confermato
i dati e ne ha tratto l'evidenza di un elaboratore che procede lungo **due vie
differenziate**, una morfosintattica e una semantica (Christianson et al.
2010).

*A memoria, non riverificato:* chi ha perso la capacità di elaborare la
sintassi capisce ancora le frasi in cui i ruoli sono decisi dalla plausibilità
e non quelle in cui potrebbero essere scambiati; e la plausibilità interviene
nella lettura *subito*, non dopo.

### 2.3 Nelle macchine, prima degli LLM

*A memoria per i numeri; riletta in questa sessione solo l'esistenza dei
lavori e la loro tesi.* Per vent'anni si è creduto che scegliere la lettura
giusta richiedesse statistiche **sulle singole parole** — quale verbo sta con
quale complemento. Poi si è mostrato che una grammatica *senza* quelle
statistiche, ma con le categorie rese più fini, arrivava a prestazioni «di
molto superiori a quanto si era dimostrato fino ad allora» (Klein e Manning
2003). E che le categorie più fini potevano essere **trovate
automaticamente**: spezzando ogni categoria in due, riassegnando il merito, e
rifondendo le divisioni che non servivano (Petrov et al. 2006). I sistemi così
ottenuti erano fra i migliori del loro tempo.

Va notato che cosa sia quel procedimento, nei termini di questa serie:
raffinamento nel reticolo, crescita abbondante, selezione per merito,
potatura. È N§6 e P§6.1, realizzato e funzionante, su un problema che è
esattamente *scegliere la lettura per plausibilità*.

### 2.4 Negli LLM, lo specchio

*A memoria.* I modelli continui sbagliano in un modo riconoscibile quando
struttura e plausibilità tirano in direzioni opposte: seguono ciò che è
tipico. È lo stesso errore delle persone sulle passive implausibili.

---

## 3. Le prime due domande

**Sono due cose distinte? Sì.** Nelle persone si separano (§2.2): una può
restare quando l'altra cede, e l'una può sovrastare l'altra. Non sono due nomi
di un processo.

**Una può fare a meno dell'altra? No — in nessun verso.** Un lettore solo
esatto si trova davanti centinaia di letture e non sa quale tenere (§2.1). Un
lettore solo graduato legge ciò che è tipico al posto di ciò che è stato detto
(§2.2, §2.4). Ciascuno da solo è scadente, e in modi opposti.

Fin qui l'obiezione di G§7 ha ragione: il profilo «esatto forte, graduato
debole» non descrive un buon lettore. Descrive metà di uno.

Ma c'è una simmetria che va registrata prima di proseguire, perché cambia il
quadro della serie. Un LLM è l'altra metà: una via graduata eccellente e una
via esatta inaffidabile. **I due profili sono speculari, e i loro errori sono
speculari.** La cosa che nelle persone funziona non è una delle due vie: è
che ci sono entrambe, e che la plausibilità *propone* mentre la struttura
*vincola*.

---

## 4. Tre modi in cui un lettore esatto convive con l'ambiguità

Prima della terza domanda va tolto un presupposto: che un'ambiguità vada
sempre **risolta**. Non è così, e la teoria lo diceva dall'inizio.

**Non decidere.** P3: *ogni operazione scrive ciò che può, e si decide solo
all'uscita.* Le letture concorrenti possono restare nel campo, tutte. Se ciò
che viene chiesto non dipende dal punto ambiguo, **non c'è niente da
risolvere**: la risposta è la stessa in ogni lettura. Una gran parte delle
ambiguità di una frase è irrilevante per ciò che se ne vuole fare.

**Dirlo.** Quando la risposta dipende dal punto ambiguo e niente lo decide, un
sistema che ha le letture davanti a sé può *sapere* di essere davanti a
un'ambiguità — e chiedere, o qualificare. Un sistema che non articola le
letture sceglie in silenzio. Qui l'articolazione dà qualcosa che il continuo
non ha: **l'ambiguità come oggetto**.

**Risolvere per preferenza.** Solo quando serve, e si può.

I primi due modi riducono di molto la portata dell'obiezione. Non la tolgono:
un interlocutore che chiede a ogni frase a che cosa si attacchi un complemento
non è un interlocutore, e nella lettura di un testo non c'è nessuno a cui
chiedere. Il terzo modo serve.

---

## 5. La terza domanda: da dove viene la preferenza

Qui sta il risultato del documento.

G§3.3 diceva che l'arresto non vede le tendenze — ogni caso lascia un residuo
minuscolo — e che la ricorrenza le vede solo lungo le dimensioni che sta già
contando. E metteva il vantaggio del continuo nella *scoperta di regolarità
lungo dimensioni che nessuno aveva proposto*.

Ma un'ambiguità non è un residuo minuscolo. È **un residuo netto, e con una
forma**: due letture, che differiscono in un punto preciso. A§5.6 lo aveva
già scritto nella tabella dei residui grammaticali, senza trarne la
conseguenza:

> *due letture ugualmente sostenute → manca un contrasto → insegna una
> preferenza.*

La conseguenza è questa. Quando un lettore esatto si trova davanti due letture
che differiscono per dove si attacca un complemento, **le due letture gli
dicono esattamente che cosa contare**: per quella specie di parola reggente,
quella preposizione, quella specie di complemento — quale attaccamento è
risultato vero **nei casi in cui non c'era ambiguità**.

> **L'ambiguità propone la propria dimensione.** La preferenza che la
> risolverebbe corre lungo una dimensione che le due letture concorrenti
> nominano da sé. E i casi non ambigui della stessa forma sono la risposta.

Dunque il giudizio graduato che serve a leggere **non è nella quarta casella**
di G. Non corre lungo una dimensione che nessuno ha proposto: corre lungo una
dimensione che la lettura esatta propone ogni volta che si trova davanti a un
bivio. Sta nella terza casella — tendenze lungo dimensioni che il reticolo ha
— e ci sta perché è la via esatta a mettercele.

Il §2.3 è la prova che questo non è un argomento a tavolino: la plausibilità
necessaria a scegliere le letture è stata catturata, in un sistema discreto,
**raffinando le categorie** — cioè facendone gradini alti e larghi invece di
tendenze basse.

### 5.1 È un altro cerchio, e ha il suo seme

La relazione fra le due vie ha la forma che A descriveva. Per scegliere la
lettura servono le preferenze; per accumulare le preferenze servono letture
già scelte. È un autoproblema, accoppiato agli altri due.

Ha un seme (A§2.2, C1): **i casi che non sono ambigui**. Esistono, e sono
tanti: sono soprattutto le frasi corte. Una frase di quattro parole ha quasi
sempre una lettura sola. Dalle frasi corte si ricavano le prime preferenze;
con quelle si leggono frasi un poco più lunghe; e così via. È la terza volta
che la serie arriva alla stessa condizione per tre strade diverse — le
«situazioni piccole» abbassano la soglia (D§7.2), scelgono il bacino
(N§6.2), e qui **forniscono la verità senza che nessuno la dica**.

E ha il suo pericolo, lo stesso di sempre (A§2.5): una preferenza sbagliata
sceglie letture sbagliate, che la confermano. La difesa è quella di P§6.1 —
la preferenza non sostituisce le letture scartate, le contrasta — più una che
questo caso offre in proprio: le letture concorrenti **restano scritte**. Una
preferenza che si rivela sbagliata non richiede di rileggere tutto: richiede
di riaprire i bivi che aveva chiuso, e si sa quali sono.

---

## 6. Che cosa resta nella quarta casella

Se il graduato che serve a leggere sta nella terza casella, che cosa resta
nella quarta — nelle tendenze lungo dimensioni che nessun bivio propone?

Resta ciò che **non decide fra letture**. Fra due modi di *dire* la stessa
cosa, quale è naturale. Che cosa, pur potendosi dire, è meglio non dire. Che
cosa ci si aspetta che segua, quando molte cose potrebbero seguire e nessuna è
sbagliata. Il registro, il tono, la misura.

Non sono giudizi su che cosa una frase *significa*. Sono giudizi su **che
cosa dire**.

Questo sposta il confine di G in modo netto:

> Lo svantaggio di un sistema articolato non sta nel **capire**. Sta nel
> **parlare**.

È coerente con un problema che la serie aveva lasciato aperto fin dal primo
documento e non aveva più toccato (T§10.4): *la lingua in uscita.* Lì si
notava che per un LLM il luogo aperto è «la prossima parola», che la
distribuzione su di essa è il cuore del sistema, e che un substrato simbolico
non ha niente che la sostituisca. Ora si vede che quella distribuzione **è**
la quarta casella: è il giudizio graduato su che cosa è naturale che venga
dopo, lungo tutte le dimensioni insieme.

### 6.1 Il profilo, corretto

G§5 prevedeva: *comprensione esatta forte, graduata debole*. Va sostituito.

Un sistema che impara con la dinamica di N, e in cui la via esatta fornisce
alla via graduata le dimensioni lungo cui contare:

- **legge** con entrambe le vie, e la seconda cresce dalla prima;
- **sa** quando è davanti a un'ambiguità che non sa risolvere, e può dirlo;
- **ragiona** su ciò che ha letto, in modo esatto e tracciabile;
- **parla** in modo corretto e rigido: dice ciò che è vero nel modo in cui sa
  dirlo, non nel modo in cui lo direbbe chi ha sentito parlare molto.

Un buon lettore, un ragionatore affidabile, un parlante legnoso.

### 6.2 Perché questo è più severo, non meno

Sembra un profilo migliore di quello di G. Per l'obiettivo dichiarato del
progetto — un **interlocutore** paragonabile a un LLM — è più severo.

Perché conversare non è leggere. Una parte grande di ciò che rende qualcuno
un buon interlocutore sta esattamente in ciò che non decide fra letture: che
cosa rispondere quando la domanda è aperta, quanto dire, come dirlo, quando
cambiare argomento, che cosa lasciare implicito. E una parte di ciò che
l'altro *intende* — l'ironia, la cortesia, ciò che viene taciuto — si capisce
solo sapendo che cosa sarebbe stato naturale dire al suo posto: lì la quarta
casella rientra anche nel capire.

I primi difetti osservati in questa sessione, prima che il lavoro si spostasse
sulla teoria, erano di questa specie: una storia che è uno schema con un buco,
una seconda storia identica alla prima. Non erano errori di comprensione.
Erano la quarta casella.

---

## 7. Che cosa ne segue

**Le due strade di O§7.2 non sono alternative.** O distingueva: trovare una
dinamica discreta (prima strada), oppure accettare la dinamica degli LLM e
usare la forma articolata per ciò che a un LLM manca (seconda). Il §3 e il §6
dicono che cosa manca a ciascuno, ed è complementare:

| | via esatta, articolata | via graduata, non articolata |
|---|---|---|
| sa | che cosa è stato detto, che cosa ne segue, che cosa non sa | che cosa è tipico, che cosa è naturale dire |
| sbaglia | fermandosi, o chiedendo troppo | affermando ciò che è plausibile e falso |
| impara | da un caso, e ritira | da moltissimi casi, e non ritira |
| spiega | con la traccia | con un racconto |

È la tabella di due sistemi fatti per stare insieme, come nelle persone
(§2.2). Non lo dico come proposta — non è il compito di questo documento — ma
come conclusione della teoria: **le condizioni sotto cui un sistema articolato
è svantaggiato sono esattamente quelle in cui un sistema non articolato è
forte, e viceversa.**

**La via esatta fa da insegnante alla via graduata.** Il §5 lo mostra in un
caso: i bivi della prima sono le domande della seconda. È una relazione più
generale di quella fra arresto e lezione, e la serie non l'aveva vista: non
solo *ciò che si ferma propone ciò che manca*, ma *ciò che si biforca propone
lungo che cosa contare*.

**L'ambiguità è una risorsa, non un difetto.** Un sistema che cancella le
letture concorrenti per tenerne una butta via la sua fonte di dimensioni. La
conseguenza per la teoria è un vincolo sul campo che P3 implicava e non
enunciava: **le alternative scartate restano**, come contrasti, perché sono
ciò da cui la via graduata impara.

---

## 8. Dove questo può essere sbagliato

**I casi non ambigui possono non bastare.** Il §5.1 poggia sul fatto che ci
siano abbastanza frasi con una lettura sola da cui ricavare le preferenze.
Per gli attaccamenti più comuni è ragionevole; per le scelte che dipendono da
conoscenza del mondo — a quale dei due nomi si riferisce un pronome quando
conta *che cosa sta in che cosa* — i casi espliciti sono rari, e servirebbe
astrarre su intere famiglie di predicati. È il punto in cui i sistemi a
conoscenza esplicita hanno storicamente fallito, e gli LLM no. La teoria dice
che la dimensione viene proposta; non dice che il materiale basti.

**La divisione fra capire e parlare può essere troppo netta.** Il §6.2 lo
ammette per l'ironia e il sottinteso. Può darsi che valga più largamente: che
capire *che cosa qualcuno vuole* — non che cosa ha detto — richieda sempre il
giudizio su ciò che sarebbe stato naturale dire. In quel caso la quarta
casella rientra nella comprensione dalla porta della pragmatica, e il profilo
del §6.1 è di nuovo ottimista.

**Il precedente del §2.3 riguarda un compito ristretto.** Raffinare le
categorie ha catturato la plausibilità necessaria a scegliere *l'albero* di
una frase di giornale. Non è detto che lo stesso procedimento catturi quella
necessaria a scegliere *il significato*.

**Che cosa mostrerebbe che è sbagliato**, in termini di concetti: che le
preferenze necessarie a disambiguare corrano, in larga parte, lungo dimensioni
che il bivio **non** nomina — che per scegliere fra due letture serva sapere
cose che nessuna delle due menziona; che le letture concorrenti, tenute
tutte, crescano più in fretta di quanto le preferenze riescano a potarle; che
il parlare naturale risulti, in fondo, ricavabile dal leggere molto — nel
qual caso la quarta casella non è una specie a sé, è la terza con più
materiale.

L'ultima possibilità sarebbe una buona notizia, ed è la sola di questa
sezione a esserlo.

---

## 9. Che cosa questo documento cambia nei precedenti

- **G§5** (il profilo «esatto forte, graduato debole»): sostituito dal §6.1 —
  buon lettore, ragionatore affidabile, parlante rigido. Lo svantaggio è nel
  parlare.
- **G§3.3** (l'arresto non vede le tendenze): corretto. L'arresto non vede le
  tendenze *che non producono un bivio*. Un'ambiguità è un residuo netto, e
  propone la propria dimensione (§5).
- **G§6** (serve una terza sorgente di dimensioni): la terza sorgente c'è, ed
  è la via esatta stessa. Alle due di N§5 — ricorrenza e arresto — si aggiunge
  **il bivio**.
- **A§5.6**, ultima riga della tabella («due letture ugualmente sostenute →
  una preferenza»): era il risultato di questo documento, già scritto e non
  sviluppato.
- **A§6** (un secondo autoproblema accoppiato al primo, l'ancoraggio): ce n'è
  un terzo, fra lettura esatta e preferenza, con seme nei casi non ambigui
  (§5.1).
- **T§4, P3** («decisione rinviata»): si aggiunge che le alternative scartate
  **restano**, come contrasti (§7).
- **T§10.4** («la lingua in uscita», problema aperto e mai ripreso): è la
  quarta casella di G. Il punto in cui la teoria è ora più scoperta è questo,
  non la comprensione (§6).
- **O§7.2** (le due strade): non sono alternative; i due profili sono
  speculari (§7).
- **Le «situazioni piccole»** (D§7.2, N§6.2): terza funzione — forniscono la
  verità senza che nessuno la dica (§5.1).

---

## 10. Fonti

Rilette in questa sessione:
- Ferreira 2003 sugli errori nelle passive, e la nozione di rappresentazioni
  «abbastanza buone»; Christianson et al. 2010, replica e lettura a due vie.
  [Christianson et al. 2010](https://ferreiralab.faculty.ucdavis.edu/wp-content/uploads/sites/222/2015/05/Christianson-et-al.-2010_PlausibilityStructuralPriming_JEPLMC.pdf)
- Klein e Manning, *Accurate Unlexicalized Parsing*, ACL 2003 — la tesi; i
  numeri non sono stati verificati.
  [aclanthology.org/P03-1054](https://aclanthology.org/P03-1054/)
- Petrov, Barrett, Thibaux, Klein, *Learning Accurate, Compact, and
  Interpretable Tree Annotation*, COLING-ACL 2006 — verificata l'esistenza, non
  i risultati.

A memoria, non riverificate (la ricerca non ha restituito fonti): il numero
di letture che una grammatica larga assegna a una frase; le dissociazioni
nell'afasia; l'intervento immediato della plausibilità nella lettura; le
statistiche di associazione ricavate dai casi non ambigui; gli errori dei
modelli continui quando struttura e plausibilità divergono; i casi di
riferimento che richiedono conoscenza del mondo; le rappresentazioni che
lasciano non decisa la portata.
