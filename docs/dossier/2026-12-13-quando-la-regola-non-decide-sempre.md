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
> sono regole di condotta proposte.

La direzione della biblioteca ha anticipato il cambio di turno sette
volte su nove, nelle stesse condizioni. Le due eccezioni sono state
confrontate come chiede il capitolo 30. Non hanno niente in comune che
manchi alle altre sette.

Finora la serie aveva due risposte a un'eccezione. C'è una causa
nascosta, da cercare nel campo. Oppure un sostegno era sbagliato. Ce
n'è una terza, che abbiamo sempre rimandato. La regola, per quanto ne
sappiamo, a volte va in un modo e a volte nell'altro.

**Come si distingue una causa che non si è trovata da una che non
c'è, e che cosa si fa nel secondo caso?**

## 1. Non si distingue, e non serve

Una serie finita di esiti variabili è sempre compatibile con una
causa nascosta. Basta una caratteristica che valga nei casi giusti. Il
numero progressivo del verbale, per esempio. Il capitolo 26 lo usava
come scorciatoia da smascherare.

La domanda «c'è una causa?» non ha dunque risposta dai dati. Va
sostituita con una che ce l'ha.

> **Fra le distinzioni disponibili, ce n'è una che conviene tenere?**

«Disponibili» vuol dire presenti nei campi conservati e passate per i
tre filtri del capitolo 30, §4. Esistevano prima dell'esito, erano
accessibili a chi ha deciso, ricorrono. «Conviene» è il criterio di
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
misura lunghezze. Sono lo stesso.

**Proposizione.** Sia n = x + c. Se la lunghezza risparmiata da una
distinzione che separa perfettamente eccezioni e conformi supera il
costo di nominarla, cioè se

    log₂ m < n · H(x/n),

allora il numero atteso di candidate estranee che separano altrettanto
bene per caso è minore di uno, qualunque sia la frequenza p con cui le
voci compaiono.

*Dimostrazione.* Il numero atteso è minore di uno quando
log₂ m < x · log₂(1/p) + c · log₂(1/(1 − p)). Il membro di destra è n
volte la lunghezza media con cui un codice costruito per la frequenza
p descrive una sorgente di frequenza x/n. Quella lunghezza non è mai
inferiore a H(x/n), ed è uguale solo quando p = x/n. Dunque la
condizione sulla lunghezza implica quella sul conteggio. □

Ho controllato la proposizione per x da 1 a 14, c da 0 a 14, sei
valori di m fino a un milione e novantanove valori di p. Su 79.101
combinazioni che soddisfano l'ipotesi, nessuna viola la conclusione.

La proposizione dice che il criterio di economia è prudente. Chi tiene
una distinzione solo quando accorcia è protetto dalle coincidenze
senza dover conoscere p. Dà anche un numero pratico. Quanti casi
servono, in parti uguali di eccezioni e conformi, per credere a una
separazione perfetta.

| Candidate guardate | Eccezioni e conformi necessari |
|---:|---:|
| 100 | 4 + 4 |
| 1.000 | 5 + 5 |
| 10.000 | 7 + 7 |
| 1.000.000 | 10 + 10 |

Una dozzina di casi basta anche cercando fra diecimila cose. Con meno
di quattro per parte non basta nemmeno fra cento. Per chi si affida
alle sole conferme è un pavimento, e non dipende da quanto è bravo chi
impara. Il §7 dice come lo si abbassa.

Il risultato ha una conseguenza per l'intera serie. Il debito del
capitolo 28, il campo del 30 e la variabilità di questo capitolo
obbediscono a un criterio solo, quello che il quinto testo aveva posto
come unico criterio di permanenza. Si tiene ciò che accorcia. Il caso
deterministico è quello in cui la distinzione giusta accorcia fino a
zero.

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

**Resta un debito, di specie nuova.** Il debito del capitolo 28 era
una differenza mai vista da sola. Questo è un insieme di eccezioni
senza genitore prudente. Si paga allo stesso modo, con un episodio in
più. Ogni nuova eccezione viene intersecata con le precedenti. Il
giorno in cui l'intersezione smette di essere vuota, la variabilità
diventa una regola.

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
distinzione fra le due accorcia. Tre su tre, fra molte candidate, non
accorcia. Sette su nove contro quaranta su ottanta, forse.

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

**Capitolo 31.** La tabella della colpa riceve una riga. Un caso
contrario dentro il genitore prudente, senza distinzione che convenga,
non ha un colpevole. Cercarlo comunque è un errore con un nome. Si
finisce per trovare il numero del verbale.

**Capitolo 32.** Il sogno riceve un lavoro. Ricontrollare, quando i
campi si allargano o la lettura migliora, se una variabilità
registrata ha trovato la sua distinzione.

## 7. Che cosa resta aperto

**I casi non sono indipendenti.** Nove giornate della stessa settimana
valgono meno di nove. Le coordinate del capitolo 31 dicono quando
sospettarlo. Non dicono di quanto ridurre il conto.

**Pochi casi.** La tabella del §3 mette un pavimento. Sotto quattro
casi per parte nessuna distinzione si può tenere per le sue sole
conferme. Le persone imparano spesso da meno. Lo fanno perché arrivano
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
