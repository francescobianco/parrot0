# 30. Da dove vengono le caratteristiche

> **Statuto.** Trentesimo testo della serie. Affronta il punto che i
> capitoli [28](2026-12-13-quale-esperienza-cercare.md) e
> [29](2026-12-13-giro-intero.md) hanno lasciato più scoperto. I §§2–4
> danno una costruzione e due stime. Il controllo del §5 è una
> simulazione del modello, con ipotesi di indipendenza dichiarate.
> Il §7 dice che cosa la costruzione non raggiunge.

Il debito del capitolo 28 si calcola sulle caratteristiche con cui i
casi sono descritti. Per la biblioteca avevamo scritto due colonne,
l'orario e la squadra. Il gruppo di lettura del giovedì non era in
nessuna colonna. Finché non c'è, nessun debito lo nomina e nessuna
richiesta alla memoria lo cerca.

È il limite che la serie chiama
[dimensione non proposta](2026-11-15-altezza-dei-gradini.md). Lo
abbiamo incontrato al primo piano, poi al secondo, e ogni volta le
risposte erano due. Il conflitto dice dove rileggere. L'interlocutore
propone la dimensione.

**Chi ha scritto le colonne della tabella?**

## 1. Una caratteristica è qualcosa che era presente

Nel [formato unico](2026-11-15-formato-unico.md) una caratteristica di
un episodio è uno schema che l'episodio soddisfa. Non c'è un elenco
di caratteristiche da qualche parte. C'è l'episodio, e ci sono gli
schemi che gli si applicano.

Questo sposta la domanda. Una dimensione può mancare in due modi
diversi.

1. **Non è stata conservata.** La frase sul gruppo di lettura è stata
   letta e scartata, oppure nessuno l'ha mai detta.
2. **È stata conservata ma non è stata messa accanto.** Sta in
   memoria, e niente la collega alla giornata del cambio di turno.

Il secondo caso è molto più frequente di quanto il nome «dimensione
non proposta» faccia pensare. La frase c'era. Il capitolo 26, §8, la
ritrovava rileggendo due verbali.

Chiamiamo **campo di un episodio** tutto ciò che la lettura ha
collocato nella stessa situazione. Chi c'era, quando, dove, le frasi
vicine, chi lo ha riferito, da quale fonte. Il campo è finito. È molto
più largo delle due colonne.

> **Proporre una dimensione, nel secondo caso, vuol dire scegliere fra
> cose che erano presenti. Il problema è di selezione, non di
> invenzione.**

## 2. Il genitore prudente va calcolato sul campo

Nel capitolo 28 il genitore prudente era ciò che i sostegni avevano in
comune *nelle colonne*. Calcoliamolo invece sui campi interi.

La regola era formata da due giornate. Nel campo di quella con il
cambio anticipato c'erano l'orario esteso e la squadra. C'erano anche
il giorno della settimana, la responsabile in servizio, il tempo,
l'assenza del gruppo di lettura. Tutto ciò che era presente in ogni
sostegno entra nel genitore prudente. Tutto ciò che compare oggi e non
era in nessun sostegno è una novità del caso presente.

Il debito diventa enorme. Con un solo sostegno contiene l'intero campo
di quell'episodio. È giusto così. Da un caso solo non si sa quale
delle cose presenti contasse. Il
[diciassettesimo testo](2026-11-15-schemi-di-formazione.md) diceva che
l'audacia si guadagna.

Il debito si restringe in fretta, per la prima fonte d'ordine del
capitolo 28. Ciò che varia fra i sostegni è assolto. Supponiamo che
una voce qualsiasi del campo, estranea alla regola, sia presente in un
episodio con frequenza p, indipendentemente dalle altre e dall'esito.
Dopo k sostegni resta costante per caso con probabilità p^k.

| Sostegni | Costanti casuali attese su 1000 voci, p = 0,5 |
|---:|---:|
| 1 | 500 |
| 2 | 250 |
| 4 | 62,5 |
| 8 | 3,9 |
| 12 | 0,24 |

Una dozzina di sostegni diversi fra loro riduce mille candidate a
meno di una. La condizione è nella parola «diversi». Dodici episodi
dello stesso giovedì non riducono niente. È la Proposizione 2 del
capitolo 28 vista dal lato delle caratteristiche.

Ne segue il primo risultato del capitolo.

> **Se i campi sono conservati, la dimensione che nessuno ha messo in
> colonna è già nel debito.** Il limite della dimensione non proposta
> era, per questa parte, un effetto del calcolare le generalizzazioni
> su un vocabolario scelto prima.

## 3. Le eccezioni hanno un genitore prudente

Passiamo al caso in cui qualcosa è andato storto. La regola prevedeva
il cambio anticipato e in tre giornate non c'è stato. Le colonne note
erano identiche a quelle delle giornate conformi.

Le eccezioni sono un insieme di episodi. Agli insiemi di episodi la
formazione sa fare una cosa sola, cercare ciò che hanno in comune.

> **Le candidate sono ciò che sta nel campo di tutte le eccezioni e
> nel campo di nessun caso conforme.**

È un'intersezione meno un'unione. Non richiede ricerca. Il
[nono testo](2026-11-15-ipotesi-scomoda.md) osservava che gran parte
della costruzione è calcolo. Questo ne è un esempio.

Supponiamo che la regola vera sia quella nota più un impedimento, e
che l'impedimento sia nel campo ogni volta che agisce.

**Proposizione 1.** L'impedimento vero è sempre fra le candidate,
qualunque sia il numero degli episodi.

*Dimostrazione.* È presente in ogni eccezione, perché l'ha prodotta.
È assente da ogni caso conforme, perché lo avrebbe impedito. □

**Proposizione 2.** Con le ipotesi di indipendenza del §2, una voce
estranea resta fra le candidate, dopo x eccezioni e c casi conformi,
con probabilità p^x · (1 − p)^c.

*Dimostrazione.* Deve essere presente per caso in tutte le eccezioni
e assente per caso da tutti i conformi. □

Le due proposizioni insieme dicono che la costruzione non perde mai
la risposta giusta e scarta le sbagliate a velocità esponenziale.

**Un identificatore non sopravvive a due eccezioni.** Il numero
progressivo del verbale è presente in un solo episodio. Con due
eccezioni non può stare nell'intersezione. Il capitolo 26 chiedeva
come smascherare la scorciatoia che rende ogni riga unica. Qui cade da
sola, per la stessa ragione per cui una sola eccezione non basta a
nominare la propria causa.

**Con una sola eccezione serve un gemello.** Se l'eccezione è una,
tutto il suo campo è candidato. Resta la via del capitolo 28. Cercare
in memoria il caso conforme più simile e guardare in che cosa
differisce. Se differisce in una cosa, quella è la candidata.

## 4. Tre filtri prima di credere a una candidata

Le candidate superstiti non sono ancora cause. Tre controlli le
ordinano, e nessuno richiede di conoscere il dominio.

**Esisteva prima dell'esito.** Una voce nata dopo la decisione non può
averla determinata. È il criterio del capitolo 26 per gli
identificatori assegnati a posteriori.

**Era accessibile a chi ha deciso.** Se il cambio lo decide la
responsabile, conta ciò che la responsabile poteva sapere. Per un
meccanismo senza agenti vale la vicinanza. È la
[prospettiva altrui](2026-12-13-prospettiva-altrui.md) usata come
filtro causale. Una cosa che chi decide non poteva vedere agisce,
al più, attraverso qualcosa che poteva vedere.

**Ricorre.** Una caratteristica che vale in un episodio solo è un
nome. Per essere una caratteristica deve assumere lo stesso valore
altrove, e lì prevedere. È la richiesta di trasferimento del
[contratto della lezione](2026-11-15-apprendimento-come-lettura.md).

La candidata che supera i tre filtri non entra come fatto. Entra come
specificazione della regola, con un proprio debito. E qui la
costruzione si richiude sul capitolo 28.

### 4.1 Le candidate inseparabili sono un debito già formato

Il giovedì, il gruppo di lettura e il mercato in piazza possono
comparire sempre insieme. L'intersezione li restituisce tutti e tre.
Nessun conteggio li separa, perché non sono indipendenti.

Abbiamo già un nome per questa situazione. Sono cose mai viste
separate. La richiesta è determinata. Un giovedì senza gruppo di
lettura, oppure un gruppo di lettura spostato al venerdì. Il capitolo
26 arrivava a quella domanda per intuizione. Ora esce dalla
costruzione.

Il giro delle caratteristiche ha dunque la stessa forma del giro
delle regole.

| Segnale | Operazione sulla descrizione | Che cosa produce |
|---|---|---|
| Due episodi uguali nelle colonne con esiti opposti | Specificare. Si aggiunge ciò che li distingue nel campo | Una colonna nuova |
| Eccezioni ripetute | Specificare con il loro genitore prudente | Una condizione in più, con il suo debito |
| Due colonne che non si separano mai e nessuna richiesta che le separi | Generalizzare. Si tengono come una cosa sola | Una colonna in meno |
| Una colonna che non ha mai cambiato una risposta | Lasciarla decadere | Una descrizione più corta |

Dividere e fondere le descrizioni sono le due operazioni del nucleo
applicate al vocabolario con cui si descrive. Il criterio che decide
è lo stesso, l'[economia](2026-11-15-chiusura-sotto-astrazione.md). Si
tiene la distinzione che accorcia la descrizione complessiva di ciò
che si è visto. Non serve un secondo meccanismo.

## 5. Controllo

Ho simulato la costruzione del §3. Ogni episodio ha un campo di m
voci, ciascuna presente con probabilità p. L'impedimento nascosto è
presente in tutte le eccezioni e in nessun conforme. Ogni episodio ha
inoltre un identificatore unico. Duemila prove per riga.

| Voci | p | Eccezioni | Conformi | Candidate spurie medie | Attese dalla Proposizione 2 | Impedimento perso |
|---:|---:|---:|---:|---:|---:|---:|
| 200 | 0,3 | 1 | 0 | 60,7 | 60,7 | 0 |
| 200 | 0,3 | 2 | 2 | 8,8 | 8,8 | 0 |
| 200 | 0,3 | 3 | 3 | 1,85 | 1,84 | 0 |
| 200 | 0,3 | 5 | 5 | 0,08 | 0,08 | 0 |
| 1000 | 0,5 | 1 | 1 | 251,3 | 250,8 | 0 |
| 1000 | 0,5 | 3 | 3 | 15,5 | 15,6 | 0 |
| 1000 | 0,5 | 5 | 5 | 0,97 | 0,98 | 0 |
| 1000 | 0,5 | 8 | 8 | 0,02 | 0,02 | 0 |

Nelle righe con una sola eccezione il conto atteso comprende
l'identificatore unico, che sopravvive. Dalle due eccezioni in su
scompare.

Ho poi aggiunto una voce che accompagna l'impedimento nove volte su
dieci e compare da sola una volta su venti. Con cinque eccezioni e
cinque conformi le candidate spurie medie salgono da 0,08 a 0,54. È
il caso del §4.1 in forma attenuata. Una compagna quasi fedele resiste
molto più a lungo di una voce qualsiasi.

La simulazione controlla le due proposizioni e la stima. L'ipotesi di
indipendenza è la sua parte debole. Nel mondo le voci di un campo sono
legate fra loro, e il numero di episodi necessari dipende da quanto.

## 6. Che cosa chiede alla memoria

La costruzione ha un costo solo, ed è la memoria profonda. I
requisiti del capitolo 28 si precisano.

**Si conserva il campo, non l'estratto.** Di una giornata resta ciò
che era presente, oltre a ciò che allora servì. La selezione avviene
al momento del confronto, quando si sa con che cosa confrontare.

**Il campo ha un confine, e il confine è una scelta.** Quanto lontano
nel tempo, quante frasi intorno, quali partecipanti indiretti. Un
campo più largo perde meno fattori e costa di più a ogni confronto.
La Proposizione 2 dice quanto. Ogni raddoppio delle voci si paga con
un episodio in più quando p vale un mezzo. È un prezzo basso. Il
prezzo vero è lo spazio, che cresce con il numero degli episodi.

**Decadono le voci, non gli episodi.** Una voce che non è mai entrata
in nessuna candidata dopo molti confronti si può dimenticare da quel
genere di episodi. È un'altra applicazione dell'economia, e ha un
rischio dichiarato. Ciò che si dimentica non si potrà più proporre.

## 7. Che cosa resta fuori

**Ciò che non è mai entrato in nessun campo.** Un fattore che nessuno
ha detto e che la lettura non ha incontrato. Qui restano il mondo e
l'interlocutore. La costruzione dà almeno il momento in cui chiedere.
Quando le eccezioni si ripetono e l'intersezione dei loro campi è
vuota.

**Le caratteristiche che sono relazioni.** «La riunione finisce dopo
l'ora del cambio» non è una voce del campo. È un rapporto fra due
voci. Le coppie crescono col quadrato, e con le relazioni note per
ciascuna coppia. La generalizzazione meno generale di descrizioni
strutturate esiste ed è calcolabile, ma può diventare molto grande. I
filtri del §4 la riducono. Non ho una stima di quanto.

**Le eccezioni con più di una causa.** Se tre giornate sono saltate
per il gruppo di lettura e due per uno sciopero, l'intersezione delle
cinque è vuota. È lo stesso segnale del primo punto, con un rimedio
diverso. Bisogna dividere le eccezioni in gruppi prima di
intersecarle, e i modi di dividerle sono molti. Un insieme di gruppi
piccolo che copra tutte le eccezioni è un problema difficile in
generale.

**Il confine dell'episodio.** Tutto il capitolo presuppone che si
sappia che cosa appartiene alla stessa situazione. È una forma del
vecchio problema della cornice. Non lo risolviamo. Lo aggiriamo
tenendo un campo largo e lasciando che i confronti scartino.

Il limite della dimensione non proposta si è dunque spostato un'altra
volta. Non riguarda più ciò che nessuno ha tabulato. Riguarda ciò che
nessuno ha conservato, e i rapporti fra le cose conservate.

## 8. Che cosa cambia nel giro

Nel [capitolo 29](2026-12-13-giro-intero.md) la prima scelta rimasta
all'autore era la descrizione dell'episodio alla stazione 1. Questo
capitolo la toglie in parte dalle nostre mani, a tre condizioni.

1. La stazione 9 registra l'episodio con il suo campo.
2. La stazione 10 calcola il genitore prudente sul campo.
3. La stazione 11 riceve, oltre ai sostegni che cadono, le eccezioni
   che si accumulano, e le tratta come un insieme di episodi da
   leggere.

Il contatto fra «Roma è in Italia» e «ne è la capitale» resta una
forma che abbiamo dato noi. Che due porzioni di un turno riprendano
gli stessi ruoli è una caratteristica relazionale. Sta nel secondo
punto del §7.

## 9. Precedenti e debiti

- Mill, *A System of Logic*, 1843. Il metodo congiunto di concordanza
  e differenza. Ciò che è comune ai casi in cui il fenomeno accade e
  assente da quelli in cui non accade. Il §3 ne è la forma calcolabile
  su campi conservati.
- Plotkin, *A Note on Inductive Generalization*, Machine
  Intelligence 5, 1970. La generalizzazione meno generale di
  descrizioni strutturate, e la sua crescita.
- McCarthy e Hayes, *Some Philosophical Problems from the Standpoint
  of Artificial Intelligence*, Machine Intelligence 4, 1969. Il
  problema della cornice. Il §7 dichiara di aggirarlo.
- Petrov, Barrett, Thibaux e Klein, *Learning Accurate, Compact, and
  Interpretable Tree Annotation*, 2006. Dividere le categorie,
  riassegnare il credito, rifondere quelle che non servono. È il
  precedente del §4.1 per il vocabolario di una grammatica.
- Valiant, *A Theory of the Learnable*, Communications of the ACM,
  1984. L'eliminazione delle voci incompatibili con gli esempi
  identifica una congiunzione con un numero di esempi che cresce
  lentamente con il numero delle voci. Le stime dei §§2–3 sono dello
  stesso tipo, sotto ipotesi più semplici.
