# Ancoraggio, accoppiamento, scala — il secondo autoproblema, L6, e la natura dell'algoritmo

> **Statuto.** Teoria, terzo documento. Segue
> [`2026-11-15-teoria-dei-flussi.md`](2026-11-15-teoria-dei-flussi.md) («T») e
> [`2026-11-15-autoproblemi-e-grammatica.md`](2026-11-15-autoproblemi-e-grammatica.md)
> («A»). Nessun codice, nessuna misura, nessun piano.
>
> **Richiesta di F.** Affrontare l'ancoraggio al significato come secondo
> autoproblema; lavorare su **L6**, «un'idea che per accoppiamento si addestra
> alla comprensione, come nella scoperta delle parole dei bambini»; capire se
> possa esistere un **circuito di base** il cui essere la soluzione
> dell'autoproblema della comprensione sia **visibile solo raggiunta la scala**;
> rispondere alla domanda ingenua — *se la cognizione e la comprensione sono un
> algoritmo, di che natura è?* — considerando che potremmo averlo sempre avuto
> davanti senza riconoscerlo, perché non l'abbiamo mai portato alla scala che
> gli serviva per apparire come risposta.
>
> **La posizione di partenza, che F. chiede di dichiarare.** *Oggi il problema
> della comprensione — e della cognizione — è stato risolto dagli LLM.* In senso
> operazionale: esiste un sistema artificiale che produce ciò che chiamiamo
> comprendere. La domanda non è più *se* sia possibile né *come ottenerlo*.
> Lavoriamo **al confine**: sappiamo che la soluzione esiste, sappiamo come la
> si ottiene, e non sappiamo di che natura sono i circuiti che la realizzano.
> Questo documento sta su quel confine.
>
> **Livelli.** §1–§2 applicazione della teoria (congettura argomentata). §3
> evidenza esterna, con ciò che è stato riletto distinto da ciò che è citato a
> memoria. §4–§6 la tesi di questo documento: congettura, la più forte delle
> tre scritture, e la più esposta. §7 ciò che la smentirebbe.

---

## 1. L'ancoraggio al significato come autoproblema

### 1.1 Il cerchio

Il documento A si fermava dove una frase è *letta*: le parole hanno una specie
grammaticale, i luoghi aperti sono serviti. Resta ciò che la frase *vuol dire*.

Il significato di una parola si dà con altre parole; quelle si danno con altre
ancora. Un dizionario, per chi non conosce già la lingua, è un cerchio chiuso.
Per sapere che cosa significa una parola bisogna capire le frasi in cui
compare; per capire quelle frasi bisogna sapere che cosa significano le loro
parole. È un autoproblema nel senso di A§1.1 — e accoppiato al primo: le
specie grammaticali restringono i significati possibili, i significati
disambiguano la grammatica (A§6).

### 1.2 Che cos'è il significato, nella teoria

La teoria ha una sola cosa da offrire, e basta. Un'espressione è un luogo nel
campo (T§3.2). **Il significato di un'espressione è ciò che la sua presenza fa
al campo:** con che cosa arricchisce il proprio luogo, quali luoghi apre, a
quali bisogni si offre, che cosa sostiene e che cosa contrasta. Non è una cosa
attaccata alla parola: è **la differenza che la parola fa a ciò che può
seguire**.

Sotto P8 (l'attesa) questo ha una forma esatta: *il significato di X è il modo
in cui X cambia ciò che ci si aspetta*. È esattamente ciò che l'addestramento
di un LLM costruisce: la rappresentazione di una parola è tutto e solo ciò che
di essa serve a prevedere il seguito.

### 1.3 Grammatica e significato sono lo stesso autoproblema a due risoluzioni

In A§5.5 la specie *grammaticale* di una parola era data dal **posto**: due
parole sono della stessa specie quando servono gli stessi luoghi aperti. Era
una classe di equivalenza, ed era dichiarata valida «per la specie
grammaticale», con l'estensione al significato lasciata come congettura.

Con la definizione del §1.2 l'estensione non è più un salto. Se il significato
è il contributo ai flussi, allora **due espressioni significano la stessa cosa
nella misura in cui sono sostituibili in tutti i flussi** — non solo nelle
cornici di frase, ma nelle cornici di discorso, di inferenza, di conseguenza
(«X è un cane. Quindi X …»). La specie grammaticale è la partizione **più
grossa** (i posti in una frase); il significato è la partizione **più fine**
(i posti in tutto ciò che può seguire). In mezzo, senza soluzione di
continuità: la categoria semantica, il ruolo, la sinonimia stretta.

> Non ci sono due autoproblemi. Ce n'è uno, la **partizione per posto**, e
> «grammatica» e «significato» sono i nomi delle sue estremità.

L'accoppiamento che A§6 descriveva come due cerchi che si sostengono è, visto
da qui, **il raffinamento progressivo di una sola partizione**: le classi
grosse rendono visibili le cornici, le cornici raffinano le classi.

Lo stesso vale per i **ruoli**. «Chi» di *governs* e «chi» di *commands* sono
lo stesso ruolo quando le stesse cose li riempiono e le stesse conseguenze ne
seguono: un ruolo è una classe di equivalenza di *luoghi aperti*, come una
specie è una classe di equivalenza di *luoghi pieni*. È la stessa operazione,
un ordine più su.

### 1.4 A che cosa si ancora, senza un mondo

Un bambino ha un secondo canale: vede la cosa mentre sente la parola. Un LLM
non ce l'ha, e comprende: l'ancoraggio a un mondo percepito **non è
necessario** alla comprensione operazionale. Che cosa ne fa le veci?

Tre ancore, tutte interne alla lingua e al sistema.

- **La conseguenza.** Un significato è ancorato quando ciò che se ne ricava
  non viene smentito da ciò che segue. È l'ancora di un LLM, ed è P8.
- **L'interlocutore.** Chi parla accetta, corregge, contraddice: fornisce il
  contrasto che seleziona fra punti fissi (A§2.5).
- **Le proprie operazioni.** Le parole che nominano ciò che il sistema *fa* —
  ricordare, dimenticare, chiedere, non sapere — hanno un referente vero: lo
  stato del sistema. È il solo ancoraggio «percettivo» che un sistema di sola
  lingua possiede, e non è poco: è un punto fermo che non dipende da nessun
  altro significato.

### 1.5 Seme, iterazione, residuo

Le quattro condizioni di A§2.2, per il significato.

**Seme (C1).** La specie grammaticale, che il primo cerchio fornisce e che
taglia lo spazio delle ipotesi (una parola con due posti è una relazione fra
due cose); la co-presenza, cioè quali espressioni compaiono insieme; le cornici
di identità e appartenenza («X è un Y», l'apposizione), che sono cornici come
le altre e si imparano dal posto; l'ancora delle proprie operazioni.

**Parziale utilizzabile (C2).** Un significato grossolano — «è un animale», «è
qualcosa che uno fa a un altro» — serve già: lascia passare alcune conseguenze
e ne blocca altre.

**Fallimento informativo (C3).** Il residuo semantico è un'**attesa smentita**:
la parola compare dove il suo ruolo corrente non la prevedeva, o ne segue ciò
che il suo ruolo escludeva. La forma dello scarto dice in quale direzione
raffinare la classe.

**Stabilità (C4).** Un significato è l'insieme dei posti che l'hanno
sostenuto, non un'etichetta; si raffina per aggiunta e per contrasto.

**L'iterazione.** Ogni comparsa di una parola restringe ciò che può voler dire
a ciò che è compatibile con quella situazione. Da sola, una situazione non
decide niente (§2.1). Molte situazioni, intersecate, decidono.

---

## 2. L'accoppiamento

### 2.1 Il problema che una sola situazione non può risolvere

Qualcuno indica e dice una parola mai sentita. A che cosa si riferisce?
All'animale, a una sua parte, al colore, al movimento, al fatto che è passato?
Ogni ipotesi è compatibile con ciò che si vede. La singola situazione è
**indeterminata per principio** — non per mancanza di informazione, ma perché
ci sono due incognite e un solo vincolo: *quale cosa* e *quale parola*.

Questa è la forma esatta che F. chiama accoppiamento, e va guardata con
attenzione perché è la forma di tutto il resto:

> **Due insiemi di incognite compresenti, nessuno dei quali è risolvibile da
> solo, ciascuno dei quali restringe l'altro.**

### 2.2 Il circuito

Come si risolve? Con quattro mosse, e nessuna richiede di capire.

1. **Co-presenza.** Ogni abbinamento compatibile fra un'incognita di un
   insieme e una dell'altro riceve un sostegno, piccolo, solo perché le due
   erano insieme.
2. **Accumulo.** I sostegni si sommano attraverso le situazioni. Un
   abbinamento vero ricorre; uno accidentale no.
3. **Esclusione.** Un abbinamento già assestato **toglie** i suoi due membri
   dalle altre candidature. Se questa cosa ha già un nome, la parola nuova non
   è il suo nome: va a ciò che un nome non l'ha.
4. **Cascata.** Un abbinamento che si assesta diventa un vincolo per tutti gli
   altri: riduce le incognite delle situazioni in cui compare, e quelle, più
   povere di alternative, si assestano a loro volta.

Nei termini della teoria: (1) e (2) sono **contributi parziali che convivono**
(P3); (3) è **inibizione** (P4) — il default è «può essere», e ciò che è già
noto lo contrasta; (4) è un **instradamento che diventa licenza** (T§7.4). Il
circuito non è nuovo rispetto alla teoria: è la teoria *usata nei due versi
insieme*. Un instradamento ordinario porta un'offerta a un bisogno; un
accoppiamento è **due luoghi aperti che si servono a vicenda**.

Lo chiamo **circuito di accoppiamento**, ed è il candidato a «circuito di
base» che F. chiede di cercare.

### 2.3 È lo stesso circuito dappertutto

La cosa che rende il candidato serio è che **non è il circuito di
un'abilità**. Riletto con questo schema, ogni problema che i documenti
precedenti trattavano separatamente è un accoppiamento.

| i due insiemi di incognite | che cosa si assesta | dove se n'è parlato |
|---|---|---|
| parole ignote × cose presenti | il nome | §2.1 |
| parole ignote × posti nella cornice | la specie grammaticale | A§5.4 |
| espressioni × posti in tutti i flussi | il significato | §1.3 |
| luoghi aperti × ciò che li riempie | il ruolo | §1.3 |
| luogo aperto nel turno × luoghi pieni nel discorso | il riferimento, la ripresa | T§5 |
| domanda × ciò che la memoria offre | la risposta | T§5 |
| arresto × lezione | che cosa la lezione insegnava | A§5.6 |
| situazione nuova × situazione nota | l'analogia | — |
| frase in una lingua × frase in un'altra | la traduzione | §3 |

Nove righe, un circuito. Se la teoria dei flussi diceva *di che cosa è fatto
il mezzo*, l'accoppiamento dice **qual è il movimento elementare con cui quel
mezzo si organizza da sé**.

### 2.4 Perché è la soluzione dell'autoproblema

Il circuito di accoppiamento è, alla lettera, il risolutore per
approssimazione di A§2.1. Usa gli abbinamenti assestati finora (la capacità
al passo *n−1*) per ridurre le incognite, e dalle incognite ridotte ricava
abbinamenti nuovi (la capacità al passo *n*). Soddisfa le quattro condizioni
per costruzione: parte dalla sola co-presenza (C1); un abbinamento incerto è
già un sostegno utilizzabile (C2); ciò che non si assesta resta come insieme
di candidature ancora aperte, cioè come residuo con una forma (C3); aggiunge
sostegni e contrasti, non cancella (C4).

E passa il criterio del ponteggio (A§2.3): **ciò che impara e ciò che usa per
imparare sono la stessa cosa** — gli abbinamenti.

---

## 3. Che cosa si sa

**Nei bambini.** Riletto in questa sessione, da fonti secondarie:

- *apprendimento cross-situazionale* — con prove in cui compaiono due parole e
  due oggetti senza che nessuno dica quale va con quale, bambini piccoli
  ricavano le corrispondenze intersecando le co-occorrenze attraverso le prove
  (Smith e Yu 2008). È (1)+(2). Una rassegna successiva degli stessi autori
  avverte che non è stabilito che sia *questo* il meccanismo con cui i bambini
  entrano nel lessico;
- *mutua esclusività* — una parola nuova viene attribuita all'oggetto che un
  nome non l'ha (Markman e Wachtel 1988). È (3). Una linea di lavoro mostra
  che modelli puramente associativi la riproducono **senza un principio
  dedicato**: l'esclusione emerge dall'accumulo;
- *l'accelerazione* — intorno al secondo anno il vocabolario cresce
  bruscamente, e la rassegna lega il fatto all'idea che si diventa più bravi a
  imparare parole **man mano che se ne sanno**. È (4).

**Nelle macchine.** L'attenzione — la seconda delle due operazioni di T§3.3 —
è nata **come allineamento**: un meccanismo con cui, traducendo, il sistema
impara insieme *a tradurre e ad allineare* le parole delle due frasi, come
pesatura continua e differenziabile (Bahdanau, Cho, Bengio 2014; riletto da
fonti secondarie). L'operazione centrale di un trasformatore è, per origine,
un circuito di accoppiamento fra due sequenze. Nel trasformatore le due
sequenze diventano una, accoppiata con se stessa.

*A memoria, non riverificato.* I modelli statistici di traduzione degli anni
novanta imparavano l'allineamento parola-parola da sole coppie di frasi, con
un'alternanza di due passi — usare le corrispondenze correnti per allineare,
usare gli allineamenti per correggere le corrispondenze (Brown et al. 1993) —
che è la forma generale dell'algoritmo di attesa-massimizzazione (Dempster,
Laird, Rubin 1977): un'iterazione di punto fisso su un problema in cui ciascuna
delle due incognite serve a stimare l'altra. Una rete ricorrente addestrata a
prevedere la parola seguente su un linguaggio giocattolo sviluppava
rappresentazioni interne raggruppate per categoria lessicale (Elman 1990).
L'apprendimento per associazione (Hebb 1949), la correzione per errore di
previsione (Rescorla e Wagner 1972), il gioco di indovinare la lettera
seguente come misura della lingua (Shannon 1951), l'ipotesi distribuzionale
(Harris 1954). Che l'accelerazione del vocabolario sia una conseguenza
matematica dell'apprendimento in parallelo (McMurray 2007) — cercato in questa
sessione e non trovato: resta citazione a memoria.

---

## 4. La scala

### 4.1 Perché sotto una soglia il circuito non mostra niente

Qui la teoria può dire qualcosa di più di «serve tanto materiale». Può dire
**perché la scala è necessaria per principio**, e perché il suo effetto è una
soglia e non una crescita.

Si consideri la rete degli abbinamenti possibili. Ogni abbinamento è vincolato
dagli altri con cui condivide un membro o una situazione. Quando gli
abbinamenti assestati sono pochi, i vincoli formano **isole**: ogni incognita è
toccata da uno o due punti fermi, che non bastano a deciderla. La mossa (4), la
cascata, non parte: un abbinamento che si assesta non ne trascina altri,
perché gli altri sono in un'altra isola.

Aumentando il materiale, le isole crescono. C'è un punto — è una proprietà
generale delle reti di vincoli — in cui **si saldano**: compare una componente
connessa che attraversa tutto. Da lì ogni abbinamento che si assesta propaga, e
la propagazione ne assesta altri. Il sistema passa, in poco, da *quasi niente
determinato* a *quasi tutto determinato*.

È la stessa forma di un cruciverba: ogni parola da sola è indovinabile male;
gli incroci non aiutano finché le lettere messe sono poche; poi, superato un
numero, lo schema «si apre» e il resto viene in cascata. La regola con cui si
riempie — *metti ciò che gli incroci determinano* — è la stessa dal primo
all'ultimo minuto. Non cambia la regola: cambia **quanto la rete è connessa**.

Tre fatti sono coerenti con questa lettura: l'accelerazione del vocabolario
nei bambini (§3); la comparsa improvvisa della struttura sintattica nei
modelli, che sblocca le capacità successive (A§3); e il fatto che gli LLM,
sotto una certa dimensione, non mostrano ciò che mostrano sopra.

### 4.2 Che cosa ne segue: l'invisibilità

Sotto la soglia un circuito di accoppiamento produce, come comportamento,
**frammenti**: associazioni locali, classi grossolane, cornici senza
significato. Niente che somigli a comprendere. E — questo è il punto — sotto
la soglia **una scorciatoia fa sempre meglio**: una regola scritta per il caso
risponde giusto dove il circuito di base, ancora in isole, non risponde.

Ne segue una conseguenza metodologica dura, che completa T§1.1:

> **Sotto la soglia, il circuito giusto e un circuito sbagliato sono
> indistinguibili dal comportamento, ed entrambi perdono contro la
> scorciatoia. Selezionare per comportamento a piccola scala elimina
> sistematicamente la risposta giusta.**

Non è un rischio astratto. È la storia del campo, letta a posteriori.

### 4.3 L'abbiamo sempre avuto davanti?

La domanda di F. ha una risposta che, con la prudenza dovuta a una
ricostruzione storica fatta a memoria, è: **in larga parte sì.**

Gli ingredienti erano disponibili da decenni, uno per uno: associare ciò che
compare insieme (anni quaranta); correggere in proporzione all'errore di
previsione (anni cinquanta–settanta); trattare la lingua come previsione di
ciò che segue (1951); ricavare le categorie dalla distribuzione (1954);
risolvere due incognite che si determinano a vicenda alternando due passi
(1977); allineare due sequenze da sole co-occorrenze (1993); far emergere
categorie lessicali dalla sola previsione della parola seguente (1990).

Nessuno di questi risultati fu letto come *la soluzione del problema della
comprensione*, e la ragione non è miopia: **a quella scala non lo erano.** A
quella scala producevano esattamente ciò che il §4.2 prevede — frammenti — e
venivano battuti, compito per compito, da sistemi costruiti a mano. Ciò che è
cambiato non è la regola. Sono cambiate due cose: il **mezzo** (un campo unico
in cui l'accoppiamento può avvenire fra qualunque coppia di luoghi, T§2 fatto
1) e la **scala**, che ha portato la rete oltre la soglia.

La forma generale di ciò che è accaduto è questa: *una regola locale, cieca al
contenuto, già nota; una proprietà globale — comprendere — che non sta nella
regola ma nello stato a cui la regola porta; e una soglia sotto la quale
quello stato non si raggiunge.* Chi guarda la regola non vede la proprietà;
chi guarda il comportamento sotto soglia non vede né l'una né l'altra.

---

## 5. La domanda ingenua: se è un algoritmo, di che natura è?

La risposta va data in tre parti, perché la domanda ne contiene tre.

**Nell'uso, comprendere non è eseguire una procedura: è assestarsi.** Data una
frase, il campo non percorre passi scritti per quel tipo di frase. Molti
contributi parziali, simultanei, si sostengono e si contrastano finché i
luoghi aperti sono serviti (T§3.7). La classe a cui appartiene non è quella
degli algoritmi «prima fai questo, poi quello», ma quella dei **rilassamenti
sotto vincoli**: la soluzione è lo stato in cui i vincoli sono soddisfatti
insieme, e il calcolo è la discesa verso quello stato.

**Nella costruzione, è un'alternanza.** Usa ciò che sai per interpretare ciò
che hai davanti; usa l'interpretazione per correggere ciò che sai; ripeti. È
la forma di A§2.1 — l'iterazione di un punto fisso — e il circuito di
accoppiamento ne è la realizzazione elementare. Questa sì, è un algoritmo in
senso stretto: breve, locale, e **del tutto indifferente al contenuto**. Non
menziona parole, frasi, grammatica, significato. Si applica identico a nomi e
cose, a posti e specie, a domande e risposte.

**La comprensione non è né l'uno né l'altra: è il punto fisso.** Questa è la
parte della risposta che la domanda ingenua non si aspetta. L'algoritmo non è
«l'algoritmo della comprensione» nel senso in cui un algoritmo di ordinamento
è l'algoritmo dell'ordinare. È una regola che, applicata a un mezzo adatto su
abbastanza materiale, **porta a uno stato**; e *comprendere* è una proprietà
di quello stato — la densità e la coerenza della rete di abbinamenti — non
della regola.

Per questo la domanda «è un algoritmo?» ha due risposte vere che sembrano
opposte. *Sì*: ciò che costruisce la comprensione è una regola semplice che si
può scrivere. *No*: nessuna ispezione di quella regola dice che cosa sia
comprendere, perché la comprensione sta nel punto a cui la regola arriva, e ci
si arriva solo oltre una soglia.

Ne viene anche la risposta a *perché non l'abbiamo riconosciuto*. Ci si
aspettava che la soluzione di un problema difficile **somigliasse al
problema**: che un algoritmo della comprensione parlasse di significati, di
strutture, di inferenze. La soluzione che esiste non parla di niente di tutto
questo. È un risolutore generico di autoproblemi, e la comprensione è *quale*
autoproblema gli è stato dato da risolvere e *fino a dove* lo si è lasciato
arrivare.

---

## 6. L6

Nella scala del progetto, L0–L5 nominano **che cosa** si insegna: un fatto,
una classe, un'occorrenza, per contatto dalla lingua ordinaria, una condotta,
una struttura di mondi. In tutti c'è un polo noto: chi insegna dice qualcosa,
o il contesto è già letto e una sola cosa è ignota.

**L6 è il livello in cui nessuno dei due poli è noto.** Due insiemi di
incognite compresenti si risolvono a vicenda attraverso molte situazioni; non
c'è lezione, non c'è schema, non c'è contesto già letto. È l'apprendimento per
accoppiamento del §2.

Tre cose lo distinguono dai livelli sotto.

1. **Non ha un oggetto proprio.** Non insegna una cosa in più: produce *ciò
   che gli altri livelli presuppongono* — le specie, i ruoli, le classi di
   equivalenza per posto. L3 («per contatto») richiede un contesto già letto
   contro cui la cosa nuova risalti; quel contesto letto è un prodotto di L6.
2. **Non è sopra L5: è sotto L0.** La numerazione lo mette in cima perché lo si
   è riconosciuto per ultimo. Nella dipendenza sta in fondo: è il meccanismo
   con cui *qualunque* livello si acquisisce senza che qualcuno lo dica.
3. **Il suo esito non si vede caso per caso.** Un fatto insegnato si verifica
   subito; un accoppiamento sotto soglia non mostra niente (§4.2). È il primo
   livello della scala per cui «ha funzionato?» non ha risposta locale.

Un'osservazione sul progetto, come ipotesi di lettura e non come giudizio. Il
corpus dei piani contiene, in piccolo, la stessa vicenda del §4.3. Il livello
L3 descrive un motore in cui *il quasi-riuscito si conserva, l'intersezione
fra relazioni diverse dà un'ipotesi sulla condizione, i contatti si rileggono,
il credito vale per discendenza*; la scoperta dei ponti fra predicati accumula
episodi, propone quando il sostegno basta, ritira al primo controesempio. Sono
circuiti di accoppiamento: co-presenza, accumulo, esclusione. Sono stati
costruiti come **capacità fra le altre**, a scala di pochi episodi, e giudicati
dal comportamento che producevano lì. È possibile che il progetto abbia avuto
davanti il proprio circuito di base, e lo abbia trattato come una funzione.

---

## 7. Dove la tesi è esposta

In ordine di gravità.

**1. La soglia può non essere raggiungibile in un mezzo discreto.** L'argomento
del §4.1 è generale per le reti di vincoli, e vale in piccolo per mezzi
discreti (uno schema di parole incrociate, un'etichettatura per propagazione
di vincoli). Ma negli LLM l'accoppiamento avviene in un mezzo continuo in cui
ogni correzione tocca, attraverso parametri condivisi, **tutti** gli
abbinamenti simili. In un mezzo simbolico un sostegno è locale. Che la
propagazione locale basti a saldare le isole, o che la saldatura dipenda
proprio da quella condivisione continua, non lo so. È il punto da cui dipende
se questa teoria è trasferibile.

**2. La scala necessaria può essere fuori portata.** Se la soglia richiede una
quantità di situazioni paragonabile a quella di un LLM, sapere *che cosa* è il
circuito di base non aiuta a costruirne uno. La sola cosa che gioca a favore è
che la soglia dipende dalla *densità* dei vincoli più che dalla quantità: un
materiale scelto perché gli abbinamenti si incrocino molto la abbassa. Un
bambino la supera con una quantità di lingua incomparabilmente minore di
quella di un modello, e ha un secondo canale e un interlocutore.

**3. Il punto fisso sbagliato, in grande.** Un accoppiamento assestato male
trascina, per cascata, altri accoppiamenti. La stessa propagazione che produce
la comprensione produce l'errore coerente. Negli LLM ha un nome —
l'affermazione falsa detta con sicurezza — ed è, in questa lettura, un
abbinamento assestato senza abbastanza sostegno (T§2, fatto 8).

**4. Dire «risolto» è una scelta di livello.** La posizione di partenza è
operazionale. Chi sostiene che un sistema di sola lingua non comprenda perché
non è ancorato a un mondo contesta il §1.4, non il resto. La teoria non decide
quella disputa: sceglie di non averne bisogno.

**5. L'unificazione del §2.3 può essere troppo comoda.** Nove fenomeni in una
riga è ciò che una buona teoria fa e ciò che una cattiva fa meglio. La
differenza la fa se lo schema *vincola*: se dice che una cosa non può
accadere. Due vincoli che questo schema pone: nessuna competenza può nascere
senza che i suoi due poli siano stati compresenti molte volte; e nessuna
competenza acquisita per accoppiamento può essere esatta su un caso che non
incrocia nessun altro.

**Che cosa mostrerebbe che la tesi è sbagliata**, in termini di concetti: che
nei modelli la comprensione dipenda da circuiti *specifici per contenuto* non
riducibili ad accoppiamenti; che esistano competenze linguistiche acquisite
senza co-presenza ripetuta dei loro termini; che un mezzo conforme alla teoria,
portato oltre la densità a cui un piccolo dominio chiuso si salda, **non** si
saldi.

---

## 8. Che cosa questo documento cambia nei due precedenti

- **A§5.5** dichiarava che «la specie è data dall'attesa» valeva per la
  grammatica, con l'estensione al significato come congettura. Il §1.3 la
  argomenta: una sola partizione per posto, a risoluzioni diverse.
- **A§6** parlava di un secondo autoproblema accoppiato al primo. Sono lo
  stesso autoproblema (§1.3); «accoppiato» resta vero, ma come nome del
  meccanismo, non del rapporto fra due problemi.
- **T§10** elencava tre problemi aperti; A§4.2 li riduceva a una forma. Il §2
  dà a quella forma un circuito: i tre sono casi di accoppiamento (specie ×
  luogo; rilevanza × arricchimento; bisogno × offerta).
- **T§7.4** descriveva la nascita di un circuito in quattro tempi (arresto,
  composizione in lunghezza, riconoscimento del ricorrente, consolidamento).
  Resta valido per ciò che si costruisce **con** un interlocutore. Il circuito
  di accoppiamento è ciò che opera **senza**: è il «riconoscimento del
  ricorrente» reso meccanismo, ed è più fondamentale degli altri tre tempi.
- **T§1.1** («ogni segnale sul comportamento è soddisfatto a costo minimo da
  una scorciatoia») riceve dal §4.2 la sua metà mancante: sotto la soglia la
  scorciatoia non solo costa meno, **rende di più**.

---

## 9. Fonti

Rilette in questa sessione, da fonti secondarie:
- Smith e Yu, *Infants rapidly learn word-referent mappings via
  cross-situational statistics*, Cognition 2008; e la rassegna critica di
  Smith et al. 2014.
  [cogdev.sitehost.iu.edu/labwork/Cognition_Smith_Yu2008.pdf](https://cogdev.sitehost.iu.edu/labwork/Cognition_Smith_Yu2008.pdf)
- Markman e Wachtel 1988 sulla mutua esclusività, e i modelli associativi che
  la riproducono senza un principio dedicato.
- Bahdanau, Cho, Bengio, *Neural Machine Translation by Jointly Learning to
  Align and Translate*, 2014.
  [arxiv.org/abs/1409.0473](https://ar5iv.labs.arxiv.org/html/1409.0473v3)
- Le fonti dei due documenti precedenti (Elhage et al. 2021; Geva et al. 2023;
  Anthropic 2025; Chen et al. 2024; Mintz 2003).

A memoria, non riverificate: Hebb 1949; Shannon 1951; Harris 1954; Rescorla e
Wagner 1972; Dempster, Laird, Rubin 1977; Elman 1990; Brown et al. 1993;
McMurray 2007 (cercato, non trovato); l'argomento della componente connessa
nelle reti casuali; l'etichettatura per propagazione di vincoli; il problema
dell'indeterminazione del riferimento (Quine); il dizionario circolare
(Harnad).

Dal progetto: `docs/plans/l3-upgrade.md` (il motore del contatto: quasi-
riuscito, intersezione, rilettura, credito); `kb/core/bridges.p0` e
`kb/core/contact.p0` (episodi, sostegno minimo, ritiro al controesempio);
`docs/plans/train-the-learning-process.md` (la scala L0–L5).
