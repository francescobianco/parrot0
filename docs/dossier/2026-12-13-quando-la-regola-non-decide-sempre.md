# 36. Quando la regola non decide sempre

> **Statuto.** Trentaseiesimo testo della serie. Affronta un'ipotesi
> che regge tutti i capitoli dal
> [ventiseiesimo](2026-12-13-mondi-alternativi.md) in poi, cioè che i
> meccanismi siano deterministici. Il
> [capitolo 31](2026-12-13-correggere-il-modo-di-imparare.md), §7, la
> lasciava aperta. Il §3 contiene una proposizione con dimostrazione e
> un controllo numerico. Lega la stima del
> [capitolo 30](2026-12-13-origine-delle-caratteristiche.md) al
> criterio di economia del
> [quinto testo](2026-11-15-chiusura-sotto-astrazione.md). I §§4–5
> sono regole di condotta proposte. Seconda stesura, dopo una
> revisione indipendente che ha trovato errori nei conti del §3 e del
> §5. Le correzioni sono nel §7.1. Non descrive il comportamento
> attuale di parrot0.

La direzione della biblioteca ha anticipato il cambio di turno sette
volte su nove, nelle stesse condizioni. Le due eccezioni sono state
confrontate come chiede il capitolo 30. Non hanno niente in comune che
manchi alle altre sette.

I capitoli recenti davano due risposte a un'eccezione. C'è una causa
nascosta, da cercare nel campo. Oppure un sostegno era sbagliato. Il
capitolo 26, §8, ne nominava già una terza, che la scelta sia lasciata
a chi è in servizio e che convenga tenere aperti più esiti. L'abbiamo
sempre rimandata. La regola, per quanto ne sappiamo, a volte va in un
modo e a volte nell'altro.

**Come si distingue una causa che non si è trovata da una che non
c'è, e che cosa si fa nel secondo caso?**

## 1. Non si distingue, e non serve

Una serie finita di esiti variabili è sempre compatibile con una
causa nascosta. Basta una caratteristica che valga nei casi giusti.
Non il numero del verbale, che vale per un caso solo e il capitolo 30
ha già scartato. Una combinazione di voci, o un rapporto fra due, che
nessuno ha ancora costruito.

La domanda «c'è una causa?» non ha dunque risposta dai dati. Va
sostituita con una che ce l'ha.

> **Fra le distinzioni disponibili, ce n'è una che conviene tenere?**

«Disponibili» vuol dire presenti nei campi conservati e passate per i
tre filtri del capitolo 30, §4. Esistevano prima dell'esito, erano
accessibili a chi ha deciso, ricorrono. La sostituzione è una scelta,
e i filtri sono nostri. Uno dei tre chiede conoscenza del dominio. «Conviene» è il criterio di
economia. Una distinzione si tiene se accorcia la descrizione di ciò
che si è visto.

Con questa sostituzione la variabilità smette di essere una proprietà
del mondo su cui pronunciarsi. **È ciò che resta dopo aver tenuto
tutte le distinzioni che convengono.** Dipende da quanto è largo il
campo e da quanto si sa leggere. Può diminuire domani senza che il
mondo cambi. Il [ventiduesimo testo](2026-12-13-giudizio-graduato.md)
osservava la stessa cosa per le preferenze fra forme. Una conoscenza
nuova cambia i conteggi di ieri.

## 2. Quanto costa una distinzione

Per decidere se una distinzione accorcia servono due lunghezze.

**Senza la distinzione.** Per dire quali di n casi hanno avuto un
esito e quali l'altro, quando k l'hanno avuto, servono circa
n · H(k/n) bit, dove H è l'incertezza di una moneta con quella
frequenza. Nove casi con sette esiti di un tipo ne chiedono circa
sette.

**Con la distinzione.** I casi si dividono in gruppi e ciascuno si
descrive con la propria frequenza. In più bisogna dire quale
distinzione si sta usando. Se è stata scelta fra m candidate, dirlo
costa circa log₂ m bit. E ogni frequenza in più ha un piccolo costo
che cresce col logaritmo dei casi.

Due esempi con ottanta casi, quaranta per ciascun esito, e una
distinzione scelta fra mille candidate.

| | Lunghezza in bit |
|---|---:|
| Senza distinguere | 83,2 |
| Divisi in 30 casi con 27 esiti positivi e 50 con 13 | 70,6 |
| Divisi in 40 casi con 22 esiti positivi e 40 con 18 | 94,7 |

La prima divisione si tiene. La seconda no. Separa i casi quasi a
metà e costa più di quanto rende.

Il termine log₂ m è la parte che conta. **Più candidate si sono
guardate, più una deve rendere per essere creduta.** Chi cerca fra
mille caratteristiche ne trova sempre qualcuna che separa bene per
caso. Il prezzo di averla dovuta nominare fra mille è la correzione.

## 3. La stima del capitolo 30 è un caso di questo criterio

Il capitolo 30 trattava il caso senza variabilità. Un impedimento
presente in tutte le x eccezioni e assente da tutti i c casi conformi.
Stimava quante candidate estranee sopravvivono per caso.
m · p^x · (1 − p)^c, se ogni voce compare con frequenza p.

Sembravano due argomenti diversi. Uno contava coincidenze, l'altro
misura lunghezze. Sono legati da una disuguaglianza.

**Proposizione.** Sia n = x + c, e si considerino le candidate del
capitolo 30, §3, presenti in ogni eccezione e assenti da ogni
conforme. Se

    log₂ m < n · H(x/n),

allora il numero atteso di candidate estranee che separano per caso è
minore di uno, qualunque sia la frequenza p con cui le voci compaiono.

Il membro di destra è il risparmio di una separazione perfetta
trascurando il costo delle frequenze. Con il conto completo del §2
l'implicazione non vale sempre. Il revisore ha trovato 73 eccezioni
sulla griglia del controllo. Per esempio tre eccezioni, un conforme,
dieci candidate e p = 0,81.

*Dimostrazione.* Il numero atteso è minore di uno quando
log₂ m < x · log₂(1/p) + c · log₂(1/(1 − p)). Il membro di destra è n
volte la lunghezza media con cui un codice costruito per la frequenza
p descrive una sorgente di frequenza x/n. Quella lunghezza non è mai
inferiore a H(x/n), ed è uguale solo quando p = x/n. Dunque la
condizione sulla lunghezza implica quella sul conteggio. □

Ho controllato la proposizione per x da 1 a 14, c da 0 a 14, m pari
a 2, 10, cento, mille, diecimila e un milione, e novantanove valori di
p. Su 79.101 combinazioni che soddisfano l'ipotesi, nessuna viola la
conclusione. Il revisore ha riprodotto il conto.

**Due limiti, che la prima stesura taceva.**

Il primo. Il capitolo 30 corretto ammette fra le candidate anche le
assenze. Una voce assente da ogni eccezione e presente in ogni
conforme separa altrettanto bene. Contando i due versi le candidate
raddoppiano, e l'ipotesi giusta è log₂(2m) < n · H(x/n). Con quattro
eccezioni, quattro conformi e duecento candidate, l'ipotesi della
proposizione è soddisfatta e le rivali attese sono 1,56.

Il secondo. «Meno di una rivale attesa» è poca protezione. Il numero
atteso di rivali, a p = ½ e contando i due versi, è 2m · 2^(−n). Per
scendere a una su cento servono circa sette casi in più.

Con queste correzioni il numero pratico è questo. Quanti casi servono,
in parti uguali di eccezioni e conformi, perché le rivali attese siano
meno di una.

| Candidate guardate | Eccezioni e conformi | Rivali attese |
|---:|---:|---:|
| 100 | 4 + 4 | 0,78 |
| 1.000 | 6 + 6 | 0,49 |
| 10.000 | 8 + 8 | 0,31 |
| 1.000.000 | 11 + 11 | 0,48 |

Una dozzina di casi basta fra mille cose, non fra diecimila. La
tabella assume parti uguali, che è il caso più favorevole. La storia
con cui il capitolo si apre, due eccezioni e sette conformi, vale meno
di sette bit. Non potrebbe sostenere nessuna distinzione scelta fra
più di una sessantina di candidate. Per chi si affida alle sole
conferme è un pavimento, e non dipende da quanto è bravo chi impara.
Il §7 dice come lo si abbassa.

Il risultato lega due cose, non tre. La stima del capitolo 30 e il
criterio di economia, che nel quinto testo è il secondo dei due
criteri di permanenza, dopo la frequenza. Il caso deterministico è
quello in cui la distinzione giusta accorcia fino a zero. Che anche il
debito del capitolo 28, cioè il disaccordo fra regole compatibili,
discenda dall'economia non l'ho mostrato. Il
[capitolo 42](2026-12-13-da-dove-viene-la-mossa.md), §4, dà solo un
legame. L'economia sceglie quale compatibile è in uso.

## 4. Che cosa autorizza un conteggio

Quando nessuna distinzione conviene, resta il conteggio. Sette su
nove. Che cosa se ne può fare?

**Non autorizza a credere nell'esito più frequente.** «Anticiperanno
il cambio» detto come un fatto sarebbe un uso a credito senza debito
dichiarato.

**Autorizza a dirlo com'è.** Il capitolo 29, §5.1, chiedeva che ogni
stato si potesse dire. Lo stato qui ha tre parti, e vanno dette tutte.

> Di solito sì. È successo sette volte su nove, e nelle due volte in
> cui non è successo non ho trovato che cosa ci fosse di diverso.

La terza parte distingue questa risposta da una percentuale. Dice che
la ricerca di una causa è stata fatta e con quale esito. Se non fosse
stata fatta, la frase onesta sarebbe un'altra.

**Autorizza a scegliere, se c'è una posta.** Il
[venticinquesimo testo](2026-12-13-variazioni-legittime.md) e il
ventiduesimo mostrano quanto si può decidere senza conoscere i pesi
esatti. Chi deve solo ritirare un libro e può aspettare dieci minuti
si regola sul caso sfavorevole. Chi perde il treno se trova il banco
chiuso ha bisogno di sapere di più, e il conteggio gli dice che non lo
può sapere da qui. Il titolo a chiedere, in quel caso, c'è.

**Resta un debito, di specie nuova.** Il debito del capitolo 28 sono
i casi su cui le regole compatibili si dividono. Questo è un insieme
di eccezioni per cui l'insieme delle candidate è vuoto.

Nella prima stesura dicevo che si paga con un'eccezione in più, e che
un giorno l'intersezione smette di essere vuota. È impossibile.
Aggiungere un insieme a un'intersezione può solo restringerla. Un
episodio nuovo aggiorna il conto e basta. Le candidate tornano a
esserci per tre vie. I campi si allargano o vengono riletti meglio.
Le eccezioni vengono divise in gruppi, come nel capitolo 30, §7.
Qualcuno costruisce un rapporto fra due voci. E una causa che agisce
solo qualche volta non si trova per intersezione. Si trova contando,
come il capitolo 31, §4, fa per le cautele.

## 5. In quale casella contare

Sette su nove vale per le giornate con orario esteso e squadra
presente. Per tutte le giornate con orario esteso il conto potrebbe
essere quaranta su ottanta. Per le giornate di questa responsabile,
tre su tre. Lo stesso caso sta in molte caselle, e ciascuna dà un
numero diverso.

È un problema antico e non ha una soluzione generale. Gli oggetti
della serie danno una condotta.

**Le caselle formano un reticolo.** Sono gli schemi che il caso
soddisfa, dal più specifico al più generale. Era la struttura del
quinto testo.

**Si scende finché la distinzione conviene.** Una casella più stretta
si preferisce a quella che la contiene se il §2 dice che la
distinzione fra le due accorcia. Nella prima stesura giudicavo a
occhio i due esempi, e sbagliavo. Fatti i conti, separare le nove
giornate con sette anticipi dalle ottanta risparmia meno di un bit.
Separare le tre su tre ne risparmia poco più di due. Nessuna delle due
distinzioni conviene se è stata scelta fra più di quattro candidate.
In questa storia si resta dunque nella casella larga, quaranta su
ottanta, e «sette su nove» non è ancora un numero da riferire.

È una conclusione scomoda, e la tengo. Il capitolo si apriva con
sette su nove come se fosse un dato. Per il suo stesso criterio lo
diventa solo se qualcosa riduce le candidate. Per esempio una ragione,
nota da prima, per cui la squadra dovrebbe contare.

**Dove i casi sono pochi si risale.** È lo stesso ripiego
sull'antenato del [capitolo 33](2026-12-13-dire-quando-molte-risposte-sono-giuste.md),
§4.

**Si dice quale casella.** «Con la squadra presente, sette su nove.»
Chi ascolta può sapere qualcosa che cambia la casella giusta.

La seconda regola ha un merito che va notato. Usa lo stesso criterio
che decide se tenere una caratteristica nuova. La scelta della
casella e la scoperta di una causa sono una decisione sola.

## 6. Che cosa cambia nei capitoli precedenti

**Capitolo 28.** Le tre proposizioni valgono per regole che decidono
sempre. Con la variabilità, un caso contrario dentro il genitore
prudente non smentisce ogni alternativa. Sposta un conteggio. La
Proposizione 2 cambia segno in un punto. Le conferme simili ai
sostegni non valgono più zero. Restringono la stima della frequenza
in quella casella. Continuano a non dire niente delle altre caselle.

**Capitolo 31.** La prima riga della tabella della colpa nomina già
la regola che non decide sempre. Qui riceve il suo criterio. Un caso
contrario senza distinzione che convenga non ha un colpevole. Cercarlo
comunque è un errore con un nome. Si finisce per trovare una
combinazione di voci costruita apposta.

**Capitolo 32.** Il sogno riceve un lavoro. Ricontrollare, quando i
campi si allargano o la lettura migliora, se una variabilità
registrata ha trovato la sua distinzione.

## 7. Che cosa resta aperto

**I casi non sono indipendenti.** Nove giornate della stessa settimana
valgono meno di nove. Le coordinate del capitolo 31 dicono quando
sospettarlo. Non dicono di quanto ridurre il conto.

**Pochi casi.** La tabella del §3 mette un pavimento. Fra cento
candidate o più, sotto quattro casi per parte nessuna distinzione si
può tenere per le sue sole conferme. Fra dieci ne bastano tre. Le persone imparano spesso da meno. Lo fanno perché arrivano
con poche candidate, non mille. Tutto ciò che riduce m, i tre filtri,
la specie attesa, ciò che un interlocutore indica, sposta il
pavimento. Una frase del maestro vale come ridurre m a uno.

**La posta.** Il §4 rimanda al valore relativo degli esiti per chi
deve decidere. Il [ventunesimo testo](2026-12-13-origine-del-compito.md)
lo lasciava indeterminato. Lo resta.

**Il giudizio graduato vero e proprio.** Questo capitolo tratta le
frequenze come ciò che resta quando la struttura è esaurita. Un
modello linguistico fa il contrario. Parte da frequenze su tutto e la
struttura vi emerge. Che i due percorsi arrivino allo stesso punto è
la scommessa dell'intera serie, e questo capitolo non la decide. Dice
soltanto che dal lato articolato il passaggio fra struttura e
frequenza è continuo, perché lo governa un criterio solo.

### 7.1 Che cosa è cambiato rispetto alla prima stesura

- La proposizione del §3 era enunciata come se valesse con il conto
  completo del §2. Vale trascurando il costo delle frequenze.
- Non si contavano le assenze fra le candidate. Contandole la tabella
  dei casi necessari sale.
- «Una dozzina di casi basta fra diecimila» contraddiceva la tabella.
- Si diceva che il criterio protegge dalle coincidenze. Tiene le
  rivali attese sotto una, che è poco.
- Si diceva che il debito, il campo e la variabilità obbediscono a un
  criterio solo. Il legame è dimostrato fra due dei tre.
- Si diceva che una nuova eccezione può far smettere un'intersezione
  di essere vuota.
- I due esempi del §5 erano giudicati al contrario di come dà il
  conto.

## 8. Precedenti e debiti

- Rissanen, *Modeling by Shortest Data Description*, Automatica,
  1978. Il criterio della descrizione più corta, con il costo dei
  parametri.
- Reichenbach, *The Theory of Probability*, 1949. Il problema della
  classe di riferimento. Lo stesso caso appartiene a molte classi con
  frequenze diverse.
- Quinlan e Rivest, *Inferring Decision Trees Using the Minimum
  Description Length Principle*, Information and Computation, 1989.
  Decidere se dividere una casella confrontando le lunghezze. Il §5 è
  la stessa decisione su un reticolo.
- Suppes, *A Probabilistic Theory of Causality*, 1970. Una causa come
  ciò che cambia una frequenza e non viene annullata da una
  distinzione ulteriore. Il §1 ne adotta la conseguenza pratica.
