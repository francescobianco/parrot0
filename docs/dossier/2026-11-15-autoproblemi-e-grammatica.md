# Autoproblemi — e la comprensione grammaticale come primo caso

> **Statuto.** Teoria, secondo documento. Continua
> [`2026-11-15-teoria-dei-flussi.md`](2026-11-15-teoria-dei-flussi.md) (qui «la
> Teoria», citata per paragrafo: T§3.3) e la applica. Nessun codice, nessuna
> misura, nessun piano di lavoro. Richiesta di F. (15 novembre 2026):
> approfondire il problema riconoscendo che *è un autoproblema* — premettere
> che cosa sono gli autoproblemi — e trattare la **comprensione grammaticale**
> come autoproblema applicandovi la Teoria.
>
> **Livelli.** Il §1 e il §2 sono definizioni e argomenti miei. Il §3 riporta
> evidenza esterna, con ciò che è stato riletto in questa sessione distinto da
> ciò che è citato a memoria. I §4–§7 sono applicazione della Teoria:
> congettura argomentata. Il §8 corregge la Teoria in un punto che questo caso
> ha mostrato sbagliato.

---

## 1. Premessa: che cos'è un autoproblema

### 1.1 Definizione

Un problema ordinario ha tre termini distinti: *ciò che è dato*, *ciò che si
cerca*, e *chi cerca*. Chi cerca possiede già la capacità di cercare; il
problema non riguarda lui.

Un **autoproblema** è un problema in cui il terzo termine coincide col secondo:
**ciò che si cerca è la capacità di cercare.** Più precisamente, *P* è un
autoproblema per un sistema *S* quando valgono insieme:

1. *(costruttività)* una soluzione di *P* non è un risultato fra gli altri: è
   la capacità *C* con cui *S* costruisce il resto di sé;
2. *(circolarità)* risolvere *P* richiede *C*.

Il sistema deve dunque saper risolvere il problema per poter risolvere il
problema che gli darebbe la capacità di risolverlo.

### 1.2 Perché sembra banale, e perché non lo è

Sembra banale perché ha l'aspetto di una ricorsione, e le ricorsioni si
sanno trattare: si scende fino al caso base e si risale. Ma una ricorsione ha
un caso base **più piccolo dell'istanza**: il problema si riduce. Un
autoproblema **non si riduce**: non esiste una versione più piccola della
capacità di comprendere che non sia già comprensione. Non c'è un fondo a cui
scendere.

Non è nemmeno un paradosso. Un paradosso non ha soluzione coerente; un
autoproblema ne ha — spesso più d'una (§2.5). La sua forma esatta è quella di
un'**equazione di punto fisso**:

> *x = F(x)*

dove *x* è la capacità cercata e *F* è «ciò che il sistema diventa esercitando
la capacità *x* sul materiale che ha davanti». La soluzione è una capacità che,
esercitata, riproduce se stessa. La difficoltà non è che la soluzione non
esista: è che **la definizione della soluzione la presuppone**, e quindi nessun
procedimento che costruisce *x* da parti che non siano *x* la raggiunge.

### 1.3 È una forma antica

Lo stesso problema ha molti nomi, e riconoscerli serve a non credere di averlo
scoperto: il paradosso del *Menone* (come si cerca ciò che non si conosce? se
lo si conosce non serve cercarlo, se non lo si conosce non lo si
riconoscerebbe trovandolo); il **circolo ermeneutico** (le parti si
comprendono dal tutto e il tutto dalle parti); il problema del *bootstrapping*
nell'acquisizione del linguaggio; l'ancoraggio dei simboli; «imparare a
imparare». In tutti, ciò che è dato per capire è scritto nella lingua che
bisognerebbe già capire.

### 1.4 Ciò che distingue un autoproblema da un problema difficile

Un problema difficile cede allo sforzo: più lavoro, più parti, più casi. Un
autoproblema **non cede all'accumulo**, e questo è il suo segno diagnostico.
Tre sintomi lo rivelano dall'esterno:

- ogni parte costruita funziona **nelle condizioni del ponteggio** con cui è
  stata costruita e smette di funzionare fuori — perché presupponeva il tutto,
  e il ponteggio lo sostituiva;
- il lavoro aggiunge **casi** e non **capacità**: l'elenco dei limiti cresce
  alla stessa velocità delle soluzioni;
- ciò che servirebbe per far crescere il sistema da sé è esattamente ciò che il
  sistema non sa ancora fare, sicché la crescita resta **in mano a chi lo
  costruisce**.

I tre sintomi sono quelli che il dossier della sessione registra come reperti
(«costruito, verificato altrove, spento dal vivo»; «il ciclo lo chiude chi
addestra»). Letti qui non sono difetti d'esecuzione: sono la **firma di un
autoproblema trattato come problema ordinario**.

---

## 2. Come si risolve un autoproblema

### 2.1 Per approssimazioni successive

Un'equazione di punto fisso non si risolve costruendo la soluzione: si risolve
**iterando**. Si parte da una *x₀* qualunque purché esista, e si applica *F*:

> *x₁ = F(x₀)*, *x₂ = F(x₁)*, …

Se le condizioni sono giuste, la successione si avvicina a un punto fisso. La
soluzione non viene mai *assemblata*: viene **raggiunta**, e ogni passo usa la
capacità — cattiva — che il passo precedente ha lasciato. Questo scioglie la
circolarità senza negarla: *per risolvere serve la capacità* resta vero, ma la
capacità richiesta al passo *n* è solo quella del passo *n−1*.

Che questa via sia praticabile per la cognizione non è un'ipotesi: è ciò che
gli LLM **dimostrano** (§3). Un modello parte da pesi casuali — una *x₀* che
non comprende niente — e a ogni passo usa la propria comprensione corrente per
prevedere, e l'errore della previsione per comprendere un poco di più.

### 2.2 Le quattro condizioni

L'iterazione funziona solo se quattro cose sono vere. Le enuncio in generale;
sono il risultato di questa sezione.

**C1 — Un seme che non richiede la capacità.** Deve esistere una *x₀*
ottenibile *senza* comprendere: qualcosa di osservabile nel materiale così
com'è. Se anche il seme richiede la capacità, il cerchio è chiuso davvero.

**C2 — La soluzione parziale dev'essere utilizzabile.** Una capacità al dieci
per cento deve produrre il dieci per cento del risultato, non zero. Se una
capacità incompleta non produce niente, *F(x₀)* non è definita e l'iterazione
non parte. Questa condizione esclude ogni meccanismo che o riesce o fallisce.

**C3 — Il fallimento dev'essere informativo.** È la condizione decisiva.
Ciò che la soluzione parziale *non* riesce a fare deve restare come **residuo
strutturato**: non «non ho capito», ma «ho capito fin qui, e manca questo, in
questo punto». **Il residuo dell'approssimazione *n* è l'ingresso del passo
*n+1*.** Un autoproblema è risolvibile per approssimazione se e solo se la
soluzione parziale, fallendo, produce l'informazione che serve a migliorarla.

**C4 — Ciò che si aggiunge non deve distruggere ciò su cui poggia.** Ogni
passo si regge sui precedenti. Se migliorare un punto ne guasta altri, la
successione oscilla invece di avvicinarsi. Servono aggiunte che non cancellano
e revisioni che ritirano *un sostegno* senza demolire il resto.

### 2.3 Perché la costruzione per parti fallisce su un autoproblema

Costruire per parti significa scegliere una porzione di *x*, realizzarla, e
passare alla successiva. Ma ogni porzione di una capacità di punto fisso
**presuppone le altre** per funzionare. Per costruirla e verificarla da sola
le si mette intorno un **ponteggio**: qualcosa che fa le veci del resto. La
porzione così costruita è corretta *rispetto al ponteggio*.

Il ponteggio ha una proprietà fatale: **non è fatto della capacità che sta
aiutando a costruire.** Sta fuori dal cerchio. Quando lo si toglie la porzione
non regge; quando lo si lascia, il sistema resta composto da porzioni più un
ponteggio — e non entra mai nell'iterazione, perché ciò che legge il materiale
da cui dovrebbe imparare non è la capacità che sta imparando.

Da qui un criterio netto per riconoscere se un sistema sta risolvendo il suo
autoproblema o lo sta aggirando:

> **La capacità che il sistema usa per imparare è la stessa che sta imparando?**
> Se a imparare è un meccanismo a parte, il cerchio non è stato chiuso: è
> stato sostituito.

### 2.4 Il ruolo di chi insegna

Un insegnante **non scioglie** un autoproblema: lo accelera. Può scegliere il
materiale, ordinarlo, accorciare l'iterazione. Ma ciò che dice arriva nella
stessa lingua che il discente deve imparare a capire: la lezione è **dentro**
il cerchio. Ne segue che una lezione è utile solo se è leggibile dalla
capacità che il discente ha *adesso* — C1 e C2 valgono anche per le lezioni —
e che l'insegnamento deve essere **graduato sul discente**, non sul contenuto.

### 2.5 I punti fissi non sono unici

Un'equazione *x = F(x)* può avere più soluzioni. Un sistema può assestarsi su
una capacità **coerente con se stessa e sbagliata**: una lettura errata che
produce le conferme di se stessa. L'iterazione garantisce la coerenza, non la
correttezza. Ciò che seleziona fra i punti fissi viene da fuori dal cerchio:
la quantità e la varietà del materiale (per un LLM), il contrasto e la
correzione (per un sistema che ha un interlocutore). È il limite proprio di
ogni soluzione per approssimazione, e va tenuto in vista.

---

## 3. Come lo risolve un LLM

Ciò che si sa, tenuto distinto per affidabilità.

**L'iterazione è l'addestramento.** Per prevedere la parola che segue serve
comprendere; i circuiti con cui si comprende si formano perché riducono
l'errore di previsione. A ogni passo il modello usa la comprensione che ha.
(T§4, P8.)

**Il seme è la distribuzione.** Prima di ogni struttura, il materiale offre
ciò che non richiede comprensione: quali parole ricorrono, quali stanno
vicine. C1 è soddisfatta dal testo stesso.

**La struttura sintattica compare di colpo, e sblocca il resto.** In modelli
addestrati per mascheramento è stata osservata una finestra breve in cui il
modello acquisisce *all'improvviso* una struttura di attenzione sintattica —
le teste si mettono a collegare le parole secondo le dipendenze della frase —
insieme a un calo ripido dell'errore; questa svolta **precede e fa partire**
l'acquisizione delle capacità linguistiche successive. Gli autori la
manipolano e mostrano che è necessaria per la competenza grammaticale (Chen et
al. 2024; riletto in questa sessione, dall'abstract). È la forma che
un'iterazione di punto fisso prende quando un'approssimazione diventa
abbastanza buona da rendere leggibile ciò che prima non lo era.

**Operazione, operando e lingua si separano.** Già citato in T§2, fatto 7: ciò
che riguarda la lingua sta soprattutto in ingresso e in uscita; ciò che si fa
sta in mezzo ed è comune.

**Il bambino fa qualcosa di analogo, con molto meno materiale.** Nel parlato
rivolto ai bambini, una *cornice frequente* — due parole fra cui ne sta una
terza — contiene quasi sempre parole della **stessa categoria grammaticale**
(in inglese con accuratezza intorno a 0,9); bambini di dodici mesi raggruppano
parole nuove che compaiono nella stessa cornice (Mintz 2003, 2006; riletto in
questa sessione da fonti secondarie). Fra lingue il segnale non è ugualmente
robusto. È la prova che la categoria di una parola è ricavabile **dal posto
che occupa**, prima di sapere che cosa significa.

*A memoria, non riverificato:* l'ipotesi distribuzionale (Harris), il
*bootstrapping* sintattico (Gleitman: il significato di un verbo dalla cornice
in cui compare) e quello semantico (Pinker: le categorie dalle cose già note),
la decodificabilità lineare degli alberi sintattici dalle rappresentazioni
interne (Hewitt e Manning), la valenza (Tesnière), le grammatiche categoriali
(Ajdukiewicz, Lambek).

---

## 4. Gli autoproblemi nella Teoria dei flussi

### 4.1 Le quattro condizioni sono quattro principi

Le condizioni del §2.2 non sono nuove rispetto alla Teoria: sono i suoi
principi letti dal lato della *risolvibilità*.

| condizione | principio della Teoria | perché coincidono |
|---|---|---|
| C1 seme | campo e luoghi (T§3.1–3.2) | l'ordine e la vicinanza delle occorrenze sono dati senza comprensione |
| C2 parziale utilizzabile | P3, contributo parziale e decisione rinviata | un'operazione scrive ciò che può senza sapere se basterà |
| C3 fallimento informativo | la lacuna come luogo aperto non servito (T§5.1) | il residuo ha un posto e una specie |
| C4 stabilità | additività del campo, sostegno e contrasto (T§3.4) | si aggiunge e si contrasta, non si cancella |

Questo dà alla Teoria una giustificazione che prima non aveva: P1–P6 non sono
solo «la forma che si osserva nei modelli». Sono **le condizioni sotto cui un
autoproblema è risolvibile per approssimazione**. Un mezzo che le viola non è
soltanto diverso da un LLM: è un mezzo in cui il cerchio non si può percorrere.

### 4.2 I problemi aperti della Teoria sono autoproblemi

Riletti con la definizione del §1.1, i tre problemi che la Teoria lasciava
aperti (T§10, 1–3) hanno tutti la stessa forma:

- **la somiglianza**: per trattare un luogo nuovo serve attribuirgli una
  specie; per attribuirgli una specie serve un circuito definito su specie;
- **l'economia dell'arricchimento**: per sapere che cosa portare in un luogo
  serve sapere che cosa sarà rilevante; lo si sa solo dopo aver portato;
- **l'origine delle licenze di instradamento**: per sapere che un bisogno è
  servito da un'offerta serve aver visto quel flusso riuscire; perché riesca
  serve la licenza.

Non sono tre lacune della Teoria: sono **tre presentazioni dello stesso
autoproblema**, e quindi vanno trattati con il §2 e non con tre soluzioni. Il
caso della grammatica (§5) mostra che per almeno uno dei tre — la somiglianza
— la soluzione per approssimazione esiste ed è nota.

---

## 5. La comprensione grammaticale come autoproblema

### 5.1 Il cerchio

Per leggere una frase bisogna sapere di che specie sono le sue parole (che
cosa nomina, che cosa predica, che cosa collega) e come si legano fra loro. Per
sapere di che specie è una parola e come si lega bisogna averla vista in frasi
**lette**. La categoria è definita dalle costruzioni in cui la parola entra;
le costruzioni sono definite sulle categorie.

È un autoproblema nel senso pieno del §1.1, per una ragione che lo rende *il*
primo caso da trattare: **la lingua è l'unico senso di questo sistema.** Tutto
ciò che entra — fatti, lezioni, correzioni, domande — entra come frase. La
capacità di leggere frasi è dunque la capacità con cui il sistema costruisce
il resto di sé (costruttività), ed è una capacità che si acquisisce leggendo
frasi (circolarità). Per un organismo l'equivalente è la percezione. Risolvere
questo autoproblema *è* avere un sistema che cresce da ciò che gli si dice;
non risolverlo è doverlo costruire dall'esterno, frase per frase.

### 5.2 Che cos'è la grammatica, nella Teoria

Nella Teoria la grammatica **non è un sapere sulle frasi**. È una regione
della conoscenza operante (T§7.3), fatta delle stesse tre forme:

> **La grammatica è l'insieme delle licenze di instradamento fra i luoghi di
> una frase, più l'arricchimento che dà a ogni luogo la specie sotto cui quelle
> licenze valgono, più i contrasti che decidono fra letture concorrenti.**

Detto per parti.

**Una parola detta è un luogo; la sua categoria è una specie attribuita per
arricchimento.** Non una, se la parola ne ha più d'una: *book* porta insieme
«cosa» e «azione», e le due convivono nel luogo finché il resto della frase
non ne sostiene una e contrasta l'altra (P3, P4).

**Una parola che predica apre luoghi.** Un verbo non è un'etichetta: è un
luogo che, comparendo, **apre altri luoghi** — chi fa, che cosa, a chi. Sono
luoghi aperti nel senso tecnico di T§3.2: esprimono un bisogno. È ciò che la
tradizione chiama valenza.

**Un sintagma offre.** Un'espressione nominale è un luogo pieno che si offre a
riempire un luogo aperto.

**La sintassi è ciò che fa corrispondere un'offerta a un bisogno.** La
posizione (prima o dopo), l'accordo, una parola di marca: sono le *viste* su
cui bisogno e offerta si confrontano (T§3.3). Un'analisi a dipendenze di una
frase è, alla lettera, **il grafo degli instradamenti che l'hanno letta**.

**Le parole funzionali sono instradamento puro.** Non portano attributi: danno
forma a bisogni e offerte.

| parola funzionale | che cosa fa nel campo |
|---|---|
| articolo, dimostrativo | apre un luogo e **mette un'attesa**: sta arrivando una cosa |
| preposizione | segna ciò che segue come offerta di una certa specie (luogo, mezzo, possesso) |
| congiunzione coordinante | raddoppia un bisogno: lo stesso luogo aperto accetta un secondo riempimento |
| congiunzione subordinante | fa di una frase intera un'offerta per un luogo di un'altra |
| parola interrogativa | apre un luogo che **non verrà riempito nella frase**: sarà servito da fuori |
| pronome | un luogo aperto sul già detto |
| negazione | un contrasto sul luogo a cui si attacca |

**Leggere una frase è lasciare che il campo si assesti.** Le parole arrivano in
ordine; ognuna arricchisce il proprio luogo, apre i luoghi che deve, offre ciò
che può; gli instradamenti licenziati portano le offerte ai bisogni; le
alternative convivono; ciò che arriva dopo sostiene o contrasta ciò che era
stato attaccato prima. La frase è letta quando i luoghi aperti che lei stessa
ha aperto sono serviti. Quelli che **restano** aperti sono ciò che la frase
chiede al discorso — o il suo residuo.

Ne discendono quattro conseguenze, tutte previste dalla Teoria.

1. **Frase e discorso sono lo stesso meccanismo.** Un luogo aperto da un verbo
   può essere servito da un sintagma tre parole dopo, dalla frase prima, dal
   turno prima. L'ellissi, la ripresa, il pronome, la risposta a una domanda
   non sono capitoli diversi: sono instradamenti con una sorgente più lontana.
   Il confine della frase è un confine di punteggiatura, non di meccanismo.
2. **La domanda è un caso della grammatica.** Una parola interrogativa apre un
   luogo che la frase non riempie; *rispondere* è servire quel luogo. Non
   esiste una «forma di domanda» accanto alla lettura: esiste una frase che
   lascia aperto un luogo di proposito.
3. **L'ambiguità non è un'eccezione.** È lo stato normale del campo a metà
   frase. Una lettura che si impegna alla prima parola è una decisione precoce
   (contro P3), e ogni frase che la smentisce più avanti diventa un errore.
4. **La morfologia è arricchimento sotto la parola.** Un suffisso porta specie
   e tratti *indipendentemente dal lessema*: per questo una parola mai vista
   con una desinenza nota non è del tutto ignota.

### 5.3 Il seme

C1 chiede qualcosa che non richieda grammatica. Nella lingua ci sono quattro
cose così, e nessuna è una regola:

- **l'ordine e la vicinanza** delle parole: sono la struttura stessa del campo;
- **una classe piccola e chiusa di parole funzionali**: poche decine,
  frequentissime, e — per la tabella sopra — quasi tutta la sintassi di
  superficie passa da loro;
- **i pezzi sotto la parola**: desinenze, prefissi;
- **le cose già note**: ciò di cui la memoria ha attributi. Se di una parola si
  sa già che nomina una cosa, o un'azione, quella è una specie data dal mondo
  e non dalla frase.

Il seme non legge frasi: mette **alcuni punti fermi** nel campo. Il resto è
iterazione.

### 5.4 L'iterazione: due cerchi che si sostengono

Qui sta la soluzione per approssimazione, ed è nota da tempo in forma
informale. Sono due inferenze che vanno in direzioni opposte e si alimentano.

**Dal noto al posto.** Parole di specie nota, comparendo insieme, mostrano una
**cornice**: «articolo — cosa — azione — articolo — cosa». La cornice, una
volta vista ricorrere, è una licenza di instradamento.

**Dal posto all'ignoto.** Una parola sconosciuta che compare *nel posto* che
una cornice riserva a una specie **riceve quella specie**. Non perché
somigli a qualcosa: perché il luogo in cui è arrivata era **atteso** di quella
specie.

I due passi si richiamano: parole categorizzate dal posto mostrano cornici
nuove; cornici nuove categorizzano altre parole. Ogni giro usa ciò che il
precedente ha lasciato. È un'iterazione di punto fisso nel senso del §2.1.

Un esempio minimo, per vedere che il cerchio si percorre. Seme: gli articoli,
la desinenza della terza persona, e *dog* noto come cosa.

1. «the dog barks» — *the* apre un luogo e attende una cosa; *dog* la serve ed
   è nota: conferma. *barks* è ignota, porta la desinenza, e sta dove il campo
   non ha più attese nominali: riceve la specie «azione», con un luogo aperto
   («chi») già servito da *dog*. **Appreso dal posto:** *bark* è un'azione a un
   posto.
2. «the wug barks» — *wug* è ignota. Ma *the* ha messo un'attesa di cosa, e
   *barks* (ora nota) apre «chi». *wug* riceve «cosa» da **due sostegni
   indipendenti**. **Appreso dal posto**, senza che nessuno l'abbia detto.
3. «the wug governs the zorb» — *governs* è ignota; ha la desinenza; ha una
   cosa prima e un articolo dopo che attende un'altra cosa. Riceve «azione a
   due posti». *zorb* riceve «cosa». **Appresa una cornice nuova** — azione fra
   due cose — e tre parole.
4. «who governs the zorb?» — *who* apre un luogo che la frase non riempie;
   *governs* apre «chi» e «che cosa»; «che cosa» è servito da *the zorb*; «chi»
   coincide col luogo aperto da *who* e **resta aperto**: è la domanda. Lo
   serve un instradamento dal turno 3, dove *wug* occupava quel posto.

In quattro frasi nessuna regola è stata data e nessuna parola è stata
definita. E la domanda del passo 4 è stata letta **dallo stesso meccanismo**
che ha imparato le parole.

### 5.5 Dove sta la soluzione della somiglianza

Il passo «dal posto all'ignoto» è la risposta, limitata alla grammatica, al
problema che la Teoria dichiarava il suo punto più esposto (T§8, T§10.1).

Un atomo simbolico non ha vicini; ma **ha un posto**. La specie di un luogo
nuovo non va *riconosciuta* dal suo contenuto — che è ignoto — va **ricevuta
dall'attesa** che il campo aveva su quel luogo prima che arrivasse. Due parole
sono «simili», in questo senso, quando servono gli stessi luoghi aperti. Non è
una metrica: è una **classe di equivalenza per posto**, e si costruisce da sé
man mano che i luoghi aperti si moltiplicano.

È il surrogato strutturale della somiglianza che la Teoria cercava. Vale
dichiaratamente per la specie *grammaticale*; che lo stesso principio — la
specie è data dall'attesa — si estenda alle specie di significato è una
congettura, e la più interessante che questo documento lasci.

### 5.6 Il residuo grammaticale

C3 chiede che il fallimento sia informativo. Applicando T§5.1 alla frase, una
lettura che non si assesta lascia esattamente uno di cinque residui, e ognuno
dice *che cosa imparare*:

| ciò che resta | che cosa manca | che cosa insegna |
|---|---|---|
| un luogo senza specie, in un posto atteso | niente: l'attesa gliela dà | una parola nuova |
| un luogo senza specie, in un posto non atteso | una cornice | una costruzione nuova |
| un luogo aperto che nessuna offerta serve | un'offerta altrove (discorso) o una licenza | una ripresa, o un legame nuovo |
| un'offerta che nessun luogo aperto accoglie | un luogo aperto non visto: una valenza | un posto in più di una parola nota |
| due letture ugualmente sostenute | un contrasto | una preferenza |

Questa tabella è il punto in cui la comprensione grammaticale diventa
**autocostruttiva**: ogni frase letta male dice, con la forma del proprio
residuo, quale delle tre forme di conoscenza le è mancata e *dove*. Non serve
un meccanismo di apprendimento accanto alla lettura. **Leggere e imparare a
leggere sono lo stesso flusso, e differiscono solo in che cosa si fa del
residuo.** È il criterio del §2.3, soddisfatto.

### 5.7 I tre regimi, nella grammatica

T§6 distingue dove sta l'intermedio. Per la lettura:

- **in profondità** — la frase si assesta da sé: è capire senza accorgersene;
- **in lunghezza** — la frase non si assesta, e il residuo viene *detto*: «a
  che cosa si riferisce *it*?», «*governs* è qualcosa che uno fa a un altro?».
  La domanda rientra nel campo come luogo, e la risposta dell'interlocutore lo
  serve. È l'analisi esplicita, ed è il regime in cui un insegnante entra nel
  cerchio;
- **in memoria** — una cornice vista abbastanza volte non viene più composta:
  è un pezzo unico (la locuzione, la costruzione fissa).

Il passaggio dal secondo al primo è l'acquisizione; dal primo al terzo, la
fluidità.

### 5.8 La lezione, dentro il cerchio

Per il §2.4 una lezione di grammatica è essa stessa una frase da leggere.
Questo ha una conseguenza precisa sull'ordine dell'insegnamento.

Una lezione **in forma di enunciato** — «*governs* è un verbo transitivo» —
chiede al discente di saper leggere un enunciato *sulla* lingua: è il livello
più alto, non il più basso. Una lezione **in forma di esempio** — tre frasi in
cui la stessa parola occupa lo stesso posto — chiede solo ciò che il seme sa
già fare. Una lezione **per contrasto** — due frasi uguali tranne un punto, una
accettata e una no — fornisce ciò che seleziona fra punti fissi (§2.5).

Ne segue un ordine: **prima l'esempio, poi il contrasto, per ultimo
l'enunciato.** Il metalinguaggio non è lo strumento con cui si entra nel
cerchio: è qualcosa che il cerchio, una volta avviato, rende leggibile — perché
«*x* è un *y*» è anch'essa una cornice, e la si impara dal posto come le altre.
Un sistema a cui la grammatica si insegna *solo* per enunciati ha bisogno, per
leggerli, di un lettore che non è la grammatica: un ponteggio (§2.3).

---

## 6. Dove questa soluzione può fallire

**Il punto fisso sbagliato.** Una specie attribuita male dal posto genera
cornici che la confermano. La difesa è strutturale e sta in C4: una specie non
è un'etichetta ma **l'insieme dei posti che l'hanno sostenuta**; un posto che
la contraddice non la sovrascrive, la contrasta; e più specie possono
convivere su una parola, perché l'ambiguità lessicale è reale.

**L'ancoraggio.** Tutto il §5 assegna specie e legami; non dice che cosa una
frase *significa*. Che «chi» di *governs* sia un agente, e che la frase
equivalga a una relazione fra due cose, è un secondo strato di licenze — dal
posto grammaticale al ruolo — ed è un **secondo autoproblema accoppiato al
primo**: i ruoli si imparano dalle cornici, le cornici si disambiguano dai
ruoli. La tradizione li chiama *bootstrapping* sintattico e semantico; qui
sono due iterazioni che si sostengono, e la seconda non è svolta in questo
documento.

**Poco materiale.** Un LLM percorre il cerchio su una quantità di testo che
nessuna conversazione raggiunge. Un sistema simbolico ha in cambio due cose che
il modello non ha: consolida in un atto ciò che ha visto una volta (T§8), e ha
un interlocutore che può fornire il contrasto. Che bastino a compensare la
quantità non lo so.

**L'esplosione.** Tenere vive tutte le letture di ogni frase non è sostenibile
senza un criterio di quanto tenere. È l'economia dell'arricchimento (T§10.2):
qui l'attesa aiuta — si tengono le letture che servono un luogo aperto — ma
non è una soluzione.

**Le lingue non sono uguali.** Il segnale del posto è forte dove l'ordine è
rigido e debole dove la sintassi passa dalla morfologia; lì il seme pesa di
più sui pezzi sotto la parola. La teoria non cambia; cambia quale parte del
seme porta il carico.

---

## 7. parrot0 letto come sistema fuori dal cerchio

Una lettura concettuale, per mostrare che cosa la premessa del §1 spiega.

In parrot0 la grammatica è fatta di **classi di parole elencate** (gli
articoli, le copule, i verbi di relazione) e di **forme sull'intera
superficie** di un turno. Una parola nuova entra perché qualcuno la dichiara
(«*governs* è un verbo di relazione»), e la dichiarazione è letta da una forma
scritta apposta per le dichiarazioni.

Riletto col §2.3: la forma che legge le lezioni è un **ponteggio**. Non è la
grammatica che sta crescendo: è accanto. Per questo ogni estensione va detta,
una per una; per questo una frase con una parola ignota è un muro e non
un'occasione; per questo ciò che il sistema impara non migliora la sua
capacità di imparare. Il criterio del §2.3 dà risposta negativa: **la capacità
con cui parrot0 impara la grammatica non è la grammatica che impara.**

E riletto col §5.6: il muro è un fallimento *non informativo* (contro C3). Il
corpus lo sa da tempo — «l'inferenza è booleana», «un lettore che restituisce
sì o no non partecipa all'autocorrezione» (`docs/autocorrezione.md` §0) — e la
premessa sugli autoproblemi dice *perché è fatale e non solo scomodo*: senza
residuo strutturato l'iterazione non ha un secondo passo.

Va detto anche ciò che parrot0 **ha** dalla parte giusta: una rappresentazione
dell'ingresso a nodi, la valenza come posti mancanti di un frame, una classe
chiusa di parole funzionali già dichiarata, la morfologia verbale. Sono pezzi
del seme (§5.3). Ciò che manca non è materiale: è che questi pezzi siano il
punto di partenza di un'iterazione invece che i componenti di un lettore.

---

## 8. Che cosa questo caso aggiunge alla Teoria, e che cosa ne corregge

**Aggiunge una giustificazione.** I principi P1–P6 erano «la forma osservata».
Ora sono anche le condizioni di risolvibilità di un autoproblema (§4.1).

**Aggiunge un principio.** Chiamiamolo **P9 — residuo informativo**: *ogni
flusso che non arriva lascia, come oggetto nel campo, la forma di ciò che gli
è mancato.* Era implicito in T§5.1; il §2.2 mostra che è la condizione senza
cui nessun autoproblema è risolvibile, e merita di essere un principio.

**Riduce tre problemi aperti a uno** (§4.2), e ne risolve uno in un dominio
(§5.5): la specie di un luogo nuovo è data dall'attesa.

**Corregge l'ordine di costruzione.** In T§7.5 l'**attesa** era lo stadio VI,
dopo il rientro, come ciò che «fa nascere» i circuiti a mezzo già costruito.
Il caso della grammatica mostra che è sbagliato: è l'attesa a dare la specie
alle parole ignote, cioè a rendere possibile *la prima lettura*. Senza attesa
non c'è nemmeno lo stadio III. L'ordine corretto la porta **insieme ai luoghi
aperti**: aprire un luogo e attendersi di che specie sarà ciò che lo riempie
sono la stessa cosa. L'attesa non è il motore che si aggiunge a un mezzo
finito: è una proprietà del luogo aperto. La tabella di T§7.5 va letta con
questa correzione: gli stadi III e VI sono uno.

**Riformula il compito.** La Teoria chiedeva «quale mezzo rende i percorsi
condivisi l'unico modo di esistere di una competenza». Con la premessa del §1
la domanda diventa più stretta e più operativa:

> **Qual è il seme più piccolo da cui l'iterazione parte, e che cosa deve
> essere vero del mezzo perché ogni frase letta — bene o male — sia un passo
> dell'iterazione?**

Il §5 è una risposta per la grammatica. Se regge, la stessa forma di risposta
va cercata per l'autoproblema accoppiato (§6, l'ancoraggio) e per gli altri
due (§4.2).

---

## 9. Fonti

Rilette in questa sessione:
- Chen, Shwartz-Ziv, Cho, Leavitt, Saphra, *Sudden Drops in the Loss: Syntax
  Acquisition, Phase Transitions, and Simplicity Bias in MLMs*, ICLR 2024
  (dall'abstract). [arxiv.org/abs/2309.07311](https://arxiv.org/abs/2309.07311)
- Mintz, *Frequent frames as a cue for grammatical categories in child
  directed speech*, Cognition 90, 2003 (da fonti secondarie, con i limiti
  interlinguistici).
  [ling.upenn.edu/courses/ling5700/Mintz2003.pdf](https://www.ling.upenn.edu/courses/ling5700/Mintz2003.pdf)
- Le fonti della Teoria (Elhage et al. 2021; Geva et al. 2023; Anthropic 2025).

A memoria, non riverificate: Platone, *Menone*; il circolo ermeneutico; Harris
sull'ipotesi distribuzionale; Gleitman e Pinker sui due *bootstrapping*;
Tesnière sulla valenza; Ajdukiewicz e Lambek sulle grammatiche categoriali;
Hewitt e Manning sulle sonde strutturali; il teorema di punto fisso di
Knaster–Tarski e l'iterazione di Kleene come sfondo formale del §2.1.

Dal progetto: `docs/autocorrezione.md` §0 e §9 (l'inferenza booleana, gli
schemi come sequenze di ruoli); `docs/plans/radici-insegnabilita.md` (radice,
circolo, riga a mano: il «circolo» è il nome che il corpus dà al punto fisso);
`docs/plans/l3-upgrade.md` (imparare «per contatto, dalla lingua ordinaria,
senza schema»: il regime che il §5.8 mette per primo).
