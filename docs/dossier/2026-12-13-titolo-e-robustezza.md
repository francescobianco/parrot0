# 44. Il titolo e la robustezza sono una grandezza sola

> **Statuto.** Quarantaquattresimo testo della serie. Affronta il
> quarto e il quinto problema dell'elenco del
> [capitolo 41](2026-12-13-la-teoria-in-una-pagina.md), §5. Quanto
> costa stabilire il titolo, e se registrare tutto è compatibile con
> un lavoro proporzionale al turno. Il §2 contiene una proposizione
> con dimostrazione, in un modello ristretto, e un controllo per
> enumerazione. Il §5 è un argomento sul costo, senza misure. Non
> descrive il comportamento attuale di parrot0.

Il [capitolo 29](2026-12-13-giro-intero.md), §5, definiva quando un
insieme di luoghi aperti non ha titolo. Concludeva che il controllo
esatto va fatto su tutte le combinazioni dei riempitivi, che crescono
in modo esponenziale, e che in generale il titolo va stimato.

Il [capitolo 31](2026-12-13-correggere-il-modo-di-imparare.md), §3,
definiva la robustezza di una conclusione. Il più piccolo numero di
origini da ritirare perché non le resti alcun sostegno.

Le due definizioni sono state scritte per scopi diversi e non sono mai
state messe accanto.

**Che rapporto c'è fra sapere se un dubbio conta e sapere quanto regge
una conclusione?**

## 1. Il modello

Restringo il problema al caso che i capitoli usano più spesso.

Una risposta candidata ha alcune derivazioni trovate. Ciascuna usa
soltanto regole e fatti positivi. Alcuni degli schemi che usa sono, per
il caso presente, usi a credito. Di ciascuno non si sa se lo schema
regge su questo caso oppure no. Chiamo qui **dubbio** questa incognita
a due esiti. Il capitolo 28 chiama debito l'insieme dei casi su cui le
compatibili si dividono. Un dubbio è un caso presente che cade in un
debito. Dove più sotto scrivo «debito» per brevità, intendo questo.

La risposta è **sostenuta** quando almeno una derivazione ha tutti i
propri debiti che reggono. Una derivazione è una congiunzione dei suoi
passi. Più derivazioni sono un'alternativa.

Di ogni derivazione serve dunque un solo dato. L'insieme dei debiti da
cui dipende.

## 2. Due nozioni di titolo, e che cosa sono

Il capitolo 29 dava una definizione, e mostrava che una scorciatoia
non la rispetta. La scorciatoia è però una nozione utile per conto
suo. Vanno separate.

**Titolo in senso largo.** Un insieme S ha titolo se esiste un modo di
fissare gli altri debiti per cui la risposta cambia al variare di S. È
la definizione del capitolo 29.

**Titolo in senso stretto.** Un insieme S ha titolo se la risposta
cambia al variare di S, tenendo gli altri debiti all'ipotesi corrente,
cioè che reggano.

**Proposizione.** Nel modello del §1, scartate le derivazioni i cui
debiti contengono tutti quelli di un'altra, che sono superflue,

1. S ha titolo in senso largo se e solo se contiene almeno un debito
   da cui dipende almeno una derivazione;
2. S ha titolo in senso stretto se e solo se contiene, per ciascuna
   derivazione, almeno un debito da cui essa dipende;
3. il più piccolo insieme con titolo in senso stretto ha tanti
   elementi quanta è la robustezza della risposta rispetto ai suoi
   debiti.

*Dimostrazione.* (1) Se S tocca la derivazione D per il debito s, si
mettano a «regge» gli altri debiti di D e a «non regge» tutti quelli
fuori da D. Ogni altra derivazione ha almeno un debito fuori da D,
perché nessuna è contenuta in un'altra, e dunque cade. Con s che regge
è sostenuta D. Con s che non regge nessuna lo è. Se S non tocca
nessuna derivazione, nessuna dipende da S. (2) Con gli altri debiti che reggono, la risposta è sostenuta
finché una derivazione resta intatta. Cade quando ogni derivazione ha
perso un debito, e i soli che possono non reggere sono quelli di S.
(3) È la definizione di robustezza, letta sui debiti. □

Ho confrontato i tre enunciati con l'enumerazione diretta. Fino a
cinque debiti e fino a tre derivazioni, 1.563 famiglie di derivazioni
e 45.735 insiemi. Concordano in tutti i casi. In 4.392 casi una coppia
ha titolo in senso stretto e nessuno dei suoi due membri lo ha da
solo. È il controesempio del capitolo 29, e ora si vede che cos'è. Due
derivazioni indipendenti, ciascuna con un debito suo.

Ne vengono quattro conseguenze.

**Il titolo in senso largo costa poco.** Basta scorrere le dipendenze
delle derivazioni trovate, dopo aver scartato le superflue, che costa
il quadrato del loro numero. Per esso basta un luogo alla volta,
purché letto sulle dipendenze e non all'ipotesi corrente. Il capitolo 29 diceva che il controllo esatto è
esponenziale. Lo è sulla tabella delle combinazioni. Non lo è quando
si hanno le derivazioni, perché sono loro a dire da che cosa la
risposta dipende.

**Il titolo in senso largo è però generoso.** Dà titolo a ogni debito
di ogni derivazione. Per una risposta con molte vie sono molti.

**Il titolo in senso stretto li ordina.** Un debito che da solo fa
cadere la risposta viene prima. Uno che la fa cadere solo insieme ad
altri due viene dopo. La grandezza è il più piccolo insieme con titolo
stretto che lo contiene e da cui non si può togliere niente senza
perdere il titolo. Chiamiamola **grado del titolo**. Grado uno, il
dubbio conta da solo. Grado tre, conta se altre due cose vanno storte
insieme. Senza la clausola «da cui non si può togliere niente» la
definizione è degenere. Ogni debito avrebbe per grado la robustezza, o
la robustezza più uno. Trovare il più piccolo di questi insiemi è un
problema di copertura, difficile in generale, come il capitolo 31, §3,
diceva della robustezza.

**Robustezza e titolo sono la stessa funzione su due insiemi di
base.** Il più piccolo insieme che colpisce ogni derivazione. Il
capitolo 31 la calcola sulle origini. Qui è calcolata sui dubbi. Le
due possono differire. Una derivazione senza dubbi può poggiare su
un'origine sola. La robustezza di una risposta rispetto ai suoi dubbi
è il grado più basso fra loro. Il capitolo 31 diceva che confermare e
rivedere guardano lo stesso numero. Ora sono tre. Anche decidere di
che cosa occuparsi.

## 3. Il verso dell'errore

Il capitolo 29 chiedeva che una stima del titolo sbagliasse nel verso
preferibile. Trattare come titolato ciò che non lo è costa lavoro. Il
contrario può costare una risposta sbagliata.

Il calcolo del §2 è esatto rispetto alle derivazioni trovate. L'errore
viene da quelle non trovate, e ha un verso.

- Una derivazione in più non abbassa mai la robustezza della
  risposta. A ricerca incompleta la robustezza è sottostimata. È il
  verso che costa lavoro e non risposte.
- Il titolo largo di un debito può cambiare nei due versi. Lo perde
  se una via più corta rende superflue tutte le derivazioni che lo
  contengono. Lo acquista se stava solo in una derivazione scartata
  come superflua e una via non trovata passa di lì.
- Il grado di un singolo debito può scendere, se la nuova via passa
  per quel debito. Con le vie {a,b}, {a,c}, {a,e}, il debito b ha
  grado tre. Una via non trovata {b,x} lo porta a due.

Dunque il verso buono vale per la risposta intera e non per i singoli
debiti. Un debito può sembrare meno urgente di quanto è. La prima
stesura diceva il contrario, e una revisione l'ha smentita per
enumerazione, con migliaia di controesempi.

C'è per un'altra via, e il §4 la nomina.

## 4. Dove il modello non arriva

**Le assenze.** Una derivazione che usa «non risulta che» non è
positiva. Un luogo che non compare fra le sue dipendenze può contare
lo stesso, se riempirlo farebbe risultare ciò che non risultava. Qui
l'errore ha il verso sbagliato. Un luogo può sembrare senza titolo e
averlo.

Il rimedio viene dagli oggetti che ci sono. L'assenza è una dipendenza
dichiarata, e dice che specie di cosa non è stata trovata. I luoghi
aperti che attendono quella specie sono quelli che possono riempirla.
Si trovano per indirizzo. Resta un rischio, quando la cosa assente
potrebbe venire da un luogo che attende altro.

**Le risposte rivali.** Il modello guarda se la risposta candidata
resta sostenuta. Non guarda se un'altra risposta diventa sostenuta. Per
una domanda che ammette un valore solo, un debito che non tocca la mia
risposta può sostenere la rivale. Vanno contate anche le derivazioni
delle rivali trovate.

**I riempitivi con molti valori.** Un debito ha due esiti. Un posto di
lettura o un richiamo ne ha molti. La proposizione vale ancora se si
chiede soltanto «la derivazione sopravvive con questo riempitivo?».
Non dice quale risposta esca al suo posto.

**Che il titolo dipenda dalla decisione.** Tutto questo stabilisce se
la risposta cambia. Il capitolo 28 chiedeva di più. Che cambi una
decisione. Due risposte diverse possono portare alla stessa azione.
Serve sapere che cosa l'altro deve fare, ed è il
[capitolo 43](2026-12-13-laltro-come-contesto.md).

## 5. Registrare tutto e lavorare in proporzione al turno

Il [capitolo 38](2026-12-13-che-cosa-non-si-impara.md) chiede che ogni
prodotto porti origine, dipendenze e formazione. Il
[capitolo 32](2026-12-13-cercare-in-una-conoscenza-che-cresce.md)
chiede che il lavoro di un turno dipenda da ciò che il turno apre. Il
capitolo 38 dichiarava di non aver mostrato che i due requisiti stiano
insieme.

Si divide in tre conti.

**Scrivere.** Ogni passo di una derivazione annota da che cosa
dipende. Annotare i passi immediati è un costo fisso per passo.
Portare le origini ultime, come si chiede più sotto, non lo è. Ogni
passo deve unire gli insiemi delle sue premesse, e con più derivazioni
alternative deve tenerne una famiglia, che può crescere molto. È il
costo noto dei sistemi che de Kleer descrive.

**Lo spazio.** Cresce con tutto ciò che il sistema ha fatto e letto.
Non è limitato dal turno, e non può esserlo. Il
[capitolo 40](2026-12-13-quanto-bisogna-leggere.md) dà la scala. Per
la lingua che incontra una persona, cinque milioni di frasi con il
loro campo. È molto per un quaderno e poco per una macchina. Il
vincolo non è lo spazio. È che niente di ciò che è conservato venga
percorso per intero durante un turno.

**Ritirare.** Qui sta il conflitto vero. Ritirare un'origine fa cadere
tutto ciò che ne dipendeva. Per uno schema del seme usato dappertutto
è una parte grande della conoscenza. Un lavoro proporzionale a ciò che
dipendeva dal ritirato non è proporzionale al turno.

Il conflitto si scioglie separando due momenti.

> **Il ritiro costa uno. La verifica la paga l'uso.**

Ritirare è aggiungere uno strato che dice «questa origine non vale
più». Niente altro viene toccato. Quando un prodotto sta per essere
usato, si guarda se le sue origini valgono ancora. Il costo è il
numero delle sue origini. Fa parte del lavoro del turno che lo usa, ma
non è limitato da ciò che il turno apre.

Due cose la verifica all'uso non raggiunge, e chiedono una
propagazione in avanti dal ritirato. Ciò che è già stato detto, che
non viene più «usato» e a cui una correzione è dovuta (capitolo 32,
§4, capitolo 43, §4). E la stazione 11, che si apre quando un sostegno
viene meno. Per queste il ritiro deve poter trovare ciò che ne
dipendeva fra le cose dette. Sono poche rispetto a tutto ciò che è
derivato, e hanno un indice loro.

Perché funzioni servono due cose.

- **Ogni prodotto porta le proprie origini ultime**, e non solo i
  passi immediati. Le fonti, le lezioni, le ipotesi di lettura da cui
  in fondo dipende. Altrimenti la verifica dovrebbe risalire la catena
  a ogni uso. È lo stesso dato che serve alla robustezza e, per il §2,
  al titolo.
- **Ogni forma conservata perché rifarla costa porta la data in cui è
  stata fatta.** Un conto, un ordine, una forma compilata. All'uso si
  guarda quali ritiri sono avvenuti dopo quella data. Correggere solo
  per quelli chiede di sapere quanti degli episodi contati dipendevano
  da ciascuno. O lo si è conservato per origine, o lo si trova
  percorrendo i dipendenti, che è il lavoro che si voleva evitare. Un
  ordine non si corregge a pezzi.

Questo è più debole della condizione del capitolo 41, §2. Là un conto
conservato decade con le sue dipendenze. Qui, fra il ritiro e l'uso,
il conto resta com'era e si sa soltanto che è da controllare. È un
compromesso, e i suoi costi restano aperti. Non è una soluzione.

Il lavoro rimandato non scompare. Ciò che non viene mai usato resta
non verificato, e può restarlo. Ciò che conviene rivedere per intero,
perché un ritiro grande lo ha reso quasi tutto invalido, è lavoro per
il tempo libero dalla conversazione, come nel capitolo 32, §4.

**Un rischio.** La verifica all'uso funziona se nessuno legge un
prodotto senza passare dalla verifica. È di nuovo una distinzione che
deve valere per ogni lettore. Per il criterio del capitolo 38, §4, sta
nella struttura. Un prodotto la cui origine è ritirata non deve essere
visibile, e non deve toccare a chi legge ricordarsi di controllare.

## 6. Che cosa cambia nei capitoli precedenti

- **Capitolo 29, §5.** Il controllo esatto del titolo non è
  esponenziale quando si hanno le derivazioni. La versione comoda, un
  luogo alla volta all'ipotesi corrente, coincide con il titolo
  stretto dei singoli e non si estende agli insiemi. Per il titolo
  largo basta un luogo alla volta letto sulle dipendenze. La frase «in
  generale il titolo va stimato» resta vera per i casi del §4, che
  sono la maggior parte di quelli del capitolo 29. Il titolo stretto
  vale come ordine. Non autorizza a ignorare i dubbi di grado alto.
- **Capitolo 31, §3.** La robustezza riceve un secondo uso. Ordina i
  dubbi.
- **Capitolo 32, §1.** La seconda condizione, sui luoghi derivati,
  era la più incerta. Per i debiti delle derivazioni trovate il titolo
  costa quanto scorrerne le dipendenze, e il grado dice da quali
  cominciare.
- **Capitolo 38, §8.1.** Registrare e lavorare in proporzione al turno
  stanno insieme per scrivere e per ritirare. Per lo spazio no, e non
  serve.
- **Capitolo 41, §2 e §5.** Il titolo esce dalle due righe che non
  passavano pulite, per il caso positivo. I problemi 4 e 5
  dell'elenco hanno una risposta parziale.

## 7. Precedenti e debiti

Citati a memoria.

- de Kleer, *An Assumption-Based Truth Maintenance System*,
  Artificial Intelligence, 1986. Ogni conclusione porta l'insieme
  delle assunzioni ultime da cui dipende, e si lavora su quegli
  insiemi. È il primo requisito del §5.
- Reiter, *A Theory of Diagnosis from First Principles*, Artificial
  Intelligence, 1987. Le diagnosi minime sono gli insiemi minimi che
  colpiscono tutti i conflitti. È la struttura del §2.
- Doyle, *A Truth Maintenance System*, 1979. Le dipendenze come ciò
  che rende possibile il ritiro.
- Howard, *Information Value Theory*, 1966. Un'informazione vale per
  la decisione che può cambiare.
- Pearl, *Probabilistic Reasoning in Intelligent Systems*, 1988. La
  pertinenza letta sulla struttura delle dipendenze invece che sulla
  tabella delle combinazioni.
