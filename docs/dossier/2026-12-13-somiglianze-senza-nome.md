# 45. Le somiglianze che nessuno ha nominato

> **Statuto.** Quarantacinquesimo testo della serie. Affronta il sesto
> problema dell'elenco del
> [capitolo 41](2026-12-13-la-teoria-in-una-pagina.md), §5, che il
> [primo testo](2026-11-15-teoria-dei-flussi.md), §8, chiamava il
> punto in cui la teoria è più esposta. Riprende
> l'[ottavo](2026-11-15-ipotesi-scomoda.md), §3, il
> [quattordicesimo](2026-11-15-circuito-dinamico.md) e il
> [capitolo 36](2026-12-13-quando-la-regola-non-decide-sempre.md). Il
> §4 contiene una simulazione su un modello costruito da me, favorevole
> in modi che dichiaro. Non descrive il comportamento attuale di
> parrot0.

Un vettore mai visto ma vicino a uno visto segue lo stesso percorso.
Un simbolo non ha vicini. Il
[capitolo 39](2026-12-13-due-nuclei-a-confronto.md), §3.2, ripeteva
il limite con le parole di oggi. Una classe esiste solo dopo che
qualcosa l'ha formata. Un sistema fatto di classi è cieco alle
somiglianze che non ha ancora nominato.

L'ottavo testo aveva la risposta di principio. Due cose sono simili
quando hanno antenati comuni nell'ordine degli schemi. E notava una
risorsa. L'ordine è determinato da ciò che si è visto. Gran parte
della costruzione è calcolo.

Se l'ordine è determinato, gli antenati che nessuno ha formato ci sono
lo stesso, in potenza.

**Che cosa costa trovarne uno quando serve, e che cosa si ottiene?**

## 1. Un antenato fatto al momento

Arriva un caso e nessuno schema formato lo prende. È un arresto. Il
quattordicesimo testo dava il ripiego. Cadere sull'antenato più
vicino. Ma gli antenati formati sono pochi, all'inizio.

Ci sono però gli episodi conservati. Per ciascuno, ciò che ha in
comune con il caso presente è una generalizzazione dei due. È un
antenato. Nessuno lo aveva formato, perché nessuno aveva messo quei
due accanto.

> **Per un caso che nessuno schema prende, ogni episodio conservato
> offre un antenato. Il più utile è quello che condivide di più.**

Resta da dire che cosa vuol dire «di più», e quanto costa trovarlo.

## 2. Quanto vale ciò che due casi hanno in comune

Contare le voci comuni non basta. Che due giornate siano entrambe un
giorno feriale conta poco. Che in entrambe ci fosse lo stesso gruppo
di lettura conta molto.

Il capitolo 36 ha la moneta. Una voce che compare con frequenza p
costa log₂(1/p) bit a dirla. Ciò che due casi condividono vale la
somma dei bit delle voci comuni. Una voce rara pesa molto. Una comune
quasi niente.

Lo stesso capitolo dà la soglia. Scegliere un episodio fra n costa
log₂ n bit. Un episodio vicino va creduto simile quando ciò che
condivide con il caso supera quel costo con un margine. Simile, non
predittivo. La soglia dice che la somiglianza non è un caso. Non dice
che le voci comuni siano quelle da cui l'esito dipende. L'esito di un
episodio è un caso solo, e per il capitolo 36 non basta a tenere una
distinzione. Altrimenti fra tanti
episodi uno che somiglia per caso si trova sempre. È il termine
log₂ m del capitolo 36, con gli episodi al posto delle distinzioni.

La somiglianza così definita è una grandezza graduata, e viene
interamente da conti su una struttura discreta. Non è una seconda
struttura. È una lettura degli episodi con i loro campi, e passa il
controllo del capitolo 41, §2, alla condizione solita. Le frequenze
si devono poter rifare dai registri.

## 3. Quanto costa

Confrontare il caso con ogni episodio conservato costerebbe quanto la
memoria. Il [capitolo 32](2026-12-13-cercare-in-una-conoscenza-che-cresce.md)
lo vieta.

Non serve. Ogni voce del caso ha un indirizzo, e a quell'indirizzo
stanno gli episodi che la contengono. Si parte dalle voci più rare del
caso, che hanno i cassetti più piccoli e i bit più alti. È il modo di
cercare del capitolo 32, §1. Ci si può fermare quando la somma dei bit
delle voci non ancora aperte è sotto la soglia. Da lì in poi nessun
episodio nuovo può superarla. I cassetti non aperti sono una ricerca
interrotta, e lasciano il loro residuo.

Il costo è la somma dei cassetti aperti. Dipende da ciò che il turno
porta.

## 4. Un conto

Ho costruito un mondo piccolo. Duecento specie di situazioni, di
frequenza disuguale. Ogni specie ha sei voci proprie, ciascuna
presente sette volte su dieci, e un esito. Ogni episodio porta in più
dieci voci estranee prese da un vocabolario di tremila, con frequenze
disuguali. Dopo un certo numero di episodi si presenta un caso nuovo e
si chiede l'esito.

Tre modi di rispondere.

- **Regole formate.** Una voce diventa regola dopo tre episodi sempre
  con lo stesso esito. Si risponde se almeno una regola si applica.
- **Vicino in bit.** Si risponde con l'esito dell'episodio che
  condivide più bit, se supera log₂ n più tre.
- **Vicino per conteggio.** Si risponde con l'esito dell'episodio che
  condivide più voci, se sono almeno due.

| Episodi | Regole formate | | Vicino in bit | | Vicino per conteggio | |
|---:|---:|---:|---:|---:|---:|---:|
| | risponde | giusto | risponde | giusto | risponde | giusto |
| 30 | 36% | 82% | 56% | 89% | 98% | 73% |
| 100 | 55% | 89% | 77% | 91% | 100% | 80% |
| 300 | 74% | 91% | 90% | 93% | 100% | 87% |
| 1.000 | 89% | 97% | 98% | 97% | 100% | 92% |
| 3.000 | 97% | 99% | 100% | 99% | 100% | 97% |

Che cosa si legge.

**Il vicino in bit risponde prima.** Con trenta episodi risponde in
venti punti in più dei casi rispetto alle regole formate, senza
sbagliare di più.

Una revisione ha mostrato che il confronto, così, è deciso dalla
costruzione. Le regole chiedono tre episodi e il vicino uno. Con una
regola formata da un episodio solo, a trenta episodi si risponde nel
93% dei casi con il 73% di giusti. Il «prima» è dunque il fattore r
del [capitolo 40](2026-12-13-quanto-bisogna-leggere.md), formare da un
caso, e non una proprietà della somiglianza. Ciò che il peso in bit dà
davvero è precisione a parità di copertura. 56% di risposte con l'89%
di giuste, contro 63% e 76% per una regola da due episodi.

Altre tre cose non dichiarate. L'esito nel mondo simulato è uno fra
due, e chi tira a caso fa 50%. A trenta episodi un quinto delle
risposte del vicino viene da un episodio di un'altra specie, e il
margine di tre bit non basta a escluderle. Con sette bit risponde nel
37% dei casi e sbaglia una volta su cento. E le voci proprie non sono
esclusive. Un quinto è condiviso da più specie.

**Il vantaggio si chiude.** A tremila episodi i due modi coincidono.
Le classi, alla fine, vengono formate. L'antenato al momento serve
nel frattempo.

**Contare le voci senza pesarle non basta.** Risponde sempre e sbaglia
più spesso. Trova sempre qualcuno che somiglia.

Il mondo è favorevole in tre modi. Le voci proprie di una specie non
compaiono mai come rumore. Ogni specie ha un esito solo. E le voci
sono già le stesse da un episodio all'altro, cioè il vocabolario è
dato. Il [capitolo 30](2026-12-13-origine-delle-caratteristiche.md)
corretto dice che quest'ultima è la parte difficile. Il conto mostra
la forma del guadagno. Non la sua grandezza su testo vero.

## 5. I vicini di una parola

Il caso più citato di somiglianza è fra parole. «Gatto» e «felino»
sono vicini in uno spazio di vettori senza che nessuno l'abbia detto.

Nella struttura della serie una parola ha un profilo. L'insieme dei
posti che ha occupato. Due parole che hanno occupato gli stessi posti
hanno qualcosa in comune, e il
[sedicesimo testo](2026-11-15-schemi-di-formazione.md) ne fa una
mossa, la classe. Formare la classe richiede una decisione. Prima di
quella decisione, la sovrapposizione dei profili è già lì, e si misura
con la stessa moneta. Un posto raro condiviso vale molto.

Una parola ha dunque dei vicini appena è stata letta in un posto in
cui ne è stata letta un'altra. Non sono vicini per costruzione del
mezzo. Sono vicini per conto. E a differenza dei vicini di un vettore
dicono perché. Sono stati entrambi soggetto di «fa le fusa».

Il costo qui è peggiore. Il profilo di una parola frequente è grande.
Vale la stessa regola del §3. Partire dai posti rari.

## 6. Come si usa senza che diventi una scorciatoia

Un vicino trovato così è una proposta. Tre regole dei capitoli
precedenti dicono che farne.

**Ordina, non esclude.** È la regola del capitolo 32, §3.1. Il vicino
dice da dove cominciare. La soglia però è un filtro, e come ogni
filtro va registrata come perdita. Gli episodi sotto soglia restano
candidati non guardati.

**È un uso a credito dichiarato.** Rispondere con l'esito di un
episodio simile è usare un antenato formato da due casi. Il debito è,
come minimo, ciò che l'episodio conservato aveva e il caso presente
non ha. La risposta lo deve dire.
«In un caso simile è andata così. Somigliava per questo e per
questo.»

**Se serve più volte, si forma.** Un antenato fatto al momento che
torna utile è candidato a diventare uno schema, con la registrazione
del [capitolo 42](2026-12-13-da-dove-viene-la-mossa.md). È la
ricorrenza, vista dal lato dell'uso.

## 7. Che cosa resta fuori

**Ciò che la lettura non ha collocato.** Due cose possono somigliarsi
per come suonano, per come sono fatte, per ciò che fanno provare. Se
nessuna lettura ha messo quelle cose in un campo, non ci sono voci da
confrontare. Un mezzo continuo addestrato su tutto le ha comunque.

**La somiglianza di struttura.** Il §2 confronta insiemi di voci. Due
situazioni possono non condividere nessuna voce e avere la stessa
figura. Un debito e un prestito, una fuga e un ritiro. È l'analogia,
e confrontare figure costa molto più che intersecare insiemi. La
serie ha la mossa e non ha un modo economico di trovarle i candidati.

**Il vocabolario.** Tutto dipende dal riconoscere la stessa voce in
due episodi. È il limite del capitolo 30, e qui pesa di più, perché
una somiglianza mancata per due nomi diversi della stessa cosa non
lascia traccia.

**Molti indizi deboli insieme.** Il capitolo 39, §3.3. La soglia del
§2 chiede che i bit condivisi superino il costo della scelta. Dieci
voci comuni ciascuna poco informativa possono dire qualcosa insieme e
non superarla mai. È la casella larga e bassa
dell'[undicesimo testo](2026-11-15-altezza-dei-gradini.md), ancora
lì.

Il punto più esposto del primo testo è dunque ridotto e non chiuso. La
somiglianza fra cose che la lettura ha collocato si può avere, per
conto, senza un secondo mezzo. Quella fra cose che nessuna lettura ha
collocato no.

## 8. Che cosa cambia nei capitoli precedenti

- **Capitolo 39, §3.2.** «Un sistema fatto di classi è cieco alle
  somiglianze che non ha ancora nominato» va ristretto. È cieco a
  quelle fra cose di cui non ha conservato episodi confrontabili.
- **Capitolo 40.** La copertura contava solo gli schemi formati. Con
  l'antenato al momento, un uso può essere coperto da un episodio
  solo. La curva parte più alta. Di quanto, su testo vero, è da
  misurare.
- **Capitolo 41, §3.** La riga «le somiglianze che servono vengono
  nominate in tempo» si divide. Per ciò che è stato collocato non
  serve che siano nominate. Per il resto resta aperta.
- **Capitolo 38.** Conservare gli episodi con il loro campo, voce 5,
  riceve una terza ragione, dopo il debito e la revisione.

## 9. Precedenti e debiti

Citati a memoria.

- Harris, *Distributional Structure*, Word, 1954. Le parole che
  occupano gli stessi posti hanno qualcosa in comune. È il §5.
- Spärck Jones, *A Statistical Interpretation of Term Specificity*,
  Journal of Documentation, 1972. Pesare un termine per la sua rarità.
  È il §2, e l'indice per voce del §3 viene dalla stessa tradizione.
- Kolodner, *Case-Based Reasoning*, 1993, e Aha, Kibler e Albert,
  *Instance-Based Learning Algorithms*, Machine Learning, 1991.
  Rispondere con il caso conservato più vicino, senza aver formato una
  regola.
- Lin, *An Information-Theoretic Definition of Similarity*, 1998. La
  somiglianza come informazione contenuta in ciò che due cose hanno in
  comune.
- Plotkin, *A Note on Inductive Generalization*, 1970. La
  generalizzazione meno generale di due descrizioni, cioè l'antenato
  del §1.
- Gentner, *Structure-Mapping*, Cognitive Science, 1983. L'analogia
  come corrispondenza di figura e non di attributi. È ciò che il §7
  lascia fuori.
