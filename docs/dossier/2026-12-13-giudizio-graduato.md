# Quando due risposte giuste valgono diversamente

> **Statuto.** Ventiduesimo testo della serie. Riprende la quarta casella
> dell'[esatto e il graduato](2026-11-15-esatto-e-graduato.md) e il limite
> trovato nell'[origine del compito](2026-12-13-origine-del-compito.md).
> I §§3–5 danno risultati condizionati a un modello finito della lettura.
> La parte congetturale riguarda soprattutto come formare quel modello
> dalla conoscenza viva. Gli esempi sono esperimenti mentali. Le lezioni
> proposte descrivono capacità ancora da costruire.

«Sono al telefono con mia sorella. Dov'è che ci aspetta la guida?
E a che ora arriviamo noi?»

> **A** La guida vi aspetta all'ingresso nord. Arrivate alle 18:10.

> **B** Arrivate alle 18:10. La guida vi aspetta all'ingresso nord.

Prendiamo per accertati entrambi i fatti. Supponiamo che l'ordine
delle domande, da solo, dica poco sull'urgenza relativa.

La sorella è già davanti al museo, all'ingresso sbagliato. Dopo la prima
frase di A la si può far incamminare. Dopo la prima di B si può dirle
quanto dovrà aspettare, se si conosce l'ora corrente. Cambiamo un
particolare. La sorella sa dove andare e sta per decidere se ha tempo
di prendere un caffè. Ora le serve prima l'orario.

Nella IR i fatti comunicati da A e B potrebbero essere identici. Una
memoria che conservasse anche l'ordine delle parole saprebbe distinguere
le due formulazioni. Le mancherebbe ancora la ragione per cui **la stessa
permutazione, nelle due storie, ha valore opposto**.

## 1. Un'autocritica sulla quarta casella

Il dodicesimo testo aveva trovato una sorgente di criteri per capire.
Quando una frase ammette due letture, il punto in cui le derivazioni si
separano suggerisce lungo quale dimensione raccogliere esperienza. Per
parlare pareva mancare proprio questa sorgente. Due frasi dicono la
stessa cosa. Dove cercare la differenza che rende una preferibile?

Avevamo confrontato le letture **a frase finita**.

Nel [diciannovesimo testo](2026-12-13-conoscenza-viva-e-stato.md) due
storie si distinguono se uno stesso seguito cambia il giudizio. Qui
basta ammettere che un seguito possa inserirsi *durante* una risposta.
Immaginiamo che cada la linea, che la sorella chieda «allora, mi
muovo?», o che chi legge distolga lo sguardo per controllare il cartello
davanti a sé. Uno stesso seguito separa le due letture parziali.

Da dove viene quel seguito? Per raggiungere una persona che aspetta a
uno di più ingressi occorre sapere a quale dirigersi. È una dipendenza
di un'attività del mondo. La si può conoscere prima di aver mai dovuto
scegliere come disporre due frasi in italiano.

**Un uso della conoscenza può fornire una dimensione lungo cui giudicare
la lingua in uscita.** La dipendenza che permette di accorgersi che a
qualcuno manca un dato permette anche di accorgersi che glielo si sta
dando tardi.

Questo restringe la quarta casella. Restano aperti, fra gli altri, due
problemi. Avere prima un dato può importare poco. E fra «ci vediamo
lì» e «lì ci vediamo» può esserci una differenza avvertibile anche
quando, ai fini dell'appuntamento, il lettore sa fare esattamente le
stesse cose a ogni pausa.

## 2. Quando è davvero disponibile una risposta

Il ventunesimo testo chiamava `Basta(X)` la possibilità di dare una
risposta comune a tutte le situazioni ancora aperte in X. Per il
lettore di una risposta occorre fare un passo ulteriore.

Immaginiamo una guida che, secondo il programma, aspetti sempre allo
stesso ingresso. Il programma è nella KB di parrot0. Il viaggiatore
sa soltanto che la guida ha scelto un ingresso fisso. Può sapere che
c'è una direzione giusta senza saperla indicare. Oppure può avere il
programma in tasca e doverlo ancora trovare e leggere.

Prendiamo una questione q, una risposta r e un'ipotesi i su chi legge.
Al punto t della lettura distinguiamo tre cose.

1. Quali interpretazioni restano aperte al lettore, dati i suoi
   precedenti e il tratto di r che ha già ricevuto?
2. Quale conclusione sa effettivamente ricavarne con le operazioni e
   il tempo che gli attribuiamo?
3. La conclusione regge nelle situazioni ammesse dal compito, compresi
   i vincoli che chi risponde conosce e il lettore potrebbe ignorare?

Una persona convinta a torto di poter partire supera il secondo
controllo e può fallire il terzo. Un lettore che dovrebbe fare un
calcolo fuori dalla sua portata può fallire il secondo anche quando
tutte le interpretazioni portano, deduttivamente, allo stesso numero.

Chiamiamo disponibile una soluzione di q quando il lettore sa esibire
una mossa concreta, giustificata dalle letture che gli restano e valida
per il compito. Se q richiede una dimostrazione, la mossa deve
comprendere quella dimostrazione. Se richiede soltanto di riconoscere
un luogo, può bastare indicarlo sulla pianta.

C'è un'insidia nel dare un premio a chi anticipa la conclusione.

> Arrivate alle 18:10, se partite subito. Altrimenti più tardi.

Fermandosi alla virgola qualcuno può già ripetere un'ora. Il seguito
precisa la portata dell'asserzione. Per valutare la frase occorre
controllare **quale conclusione** sopravvive. «Le 18:10 sono garantite»
e «le 18:10 sono la prima possibilità» hanno conseguenze diverse.

Per una risposta completa fissiamo punti di lettura da 0 a T su una
scala comune di costo. Al punto 0 il lettore dispone dei suoi precedenti.
Definiamo

    τᵢ(q,r) = primo punto da cui una stessa soluzione di q è
              disponibile e resta tale fino alla fine di r.

Se manca la soluzione scriviamo ∞. Nel confronto a posteriori possiamo
controllare tutta r. Mentre la si sta ancora componendo, attribuire già
quel vantaggio richiede che la soluzione regga per tutti i completamenti
ancora ammessi dal piano. Altrimenti resta una previsione da rivedere.

La stabilità evita di premiare una falsa partenza. Il danno di aver
indotto qualcuno ad agire troppo presto è un'altra conseguenza, che
può rendere inammissibile l'intera formulazione. Il solo τ la perderebbe.

## 3. Quanto si può decidere senza conoscere i pesi

Teniamo fissi il lettore e un insieme finito Q di questioni. Le due
risposte soddisfano gli impegni presi. Confrontiamole limitatamente
al vantaggio di rendere disponibili le soluzioni in tempo. Dopo la
fine del testo più breve conserviamo il suo stato finale.

    Dᵣ(t) = { q in Q per cui τ(q,r) ≤ t }.

Un modo di dare valore a r consiste nell'assegnare un peso positivo
w(q) a ciascun uso e un valore f(t) all'averlo disponibile al tempo t.
Assumiamo soltanto che f sia non crescente, non negativa e valga zero
per ∞. Il valore complessivo in questa famiglia di giudizi è

    V(r) = Σq w(q) f(τ(q,r)).

**Proposizione.** A vale almeno quanto B per ogni scelta di w e f se
e solo se, a ogni t, Dᵦ(t) è contenuto in Dₐ(t).

**Dimostrazione.** L'inclusione a ogni t equivale ad avere per ogni q
un tempo in A minore o uguale a quello in B. Ogni addendo rispetta
allora il confronto. Se invece q è disponibile in B e manca in A al
tempo t, diamo valore uno alle soluzioni disponibili entro t e zero
alle altre. Basta che il peso di q superi la somma di tutti gli altri
pesi per rendere B strettamente migliore. □

La dimostrazione produce qualcosa di utile quando il confronto fallisce.
Indica **un uso e una scadenza** per cui la preferenza potrebbe
rovesciarsi. «Serve a tua sorella sapere dove andare prima che chiuda
la telefonata?» ha ora una ragione precisa. Il
[ventesimo testo](2026-12-13-pertinenza-e-scelta.md) dà condizioni per
capire se valga la pena di porre una domanda. Spesso si fa prima a
dare entrambe le informazioni.

Se conosciamo i pesi relativi, possiamo essere più incisivi pur
ignorando quanto costi aspettare. Scriviamo

    Wᵣ(t) = somma dei pesi di ciò che è disponibile entro t.

**A vale almeno quanto B per ogni f se e solo se Wₐ(t) ≥ Wᵦ(t) a ogni t.**
Per vederlo, poniamo f(T+1) uguale a zero. Allora

    V(r) = Σ da t=0 a T di [f(t) − f(t+1)] Wᵣ(t).

Ogni q entra nella somma dal momento in cui diventa disponibile.
I coefficienti da allora in poi sommano proprio a f(τ). Sono tutti
non negativi. Nell'altro verso, una scadenza secca al punto dove la
disuguaglianza fallisce basta a rovesciare il confronto.

Nell'esempio iniziale supponiamo che a chi telefona manchino entrambi
i dati, che sappia già come usarli e che ogni frase costi un'unità.
Dopo la prima frase gli insiemi sono incomparabili. Dopo la seconda
coincidono. Sapere che orientare la sorella conta più che stimare
l'attesa basta a
preferire debolmente A per ogni f, e strettamente quando f cala fra
i due punti. Chi può leggere comodamente tutto prima di qualunque
azione potrebbe essere indifferente.

Se sono plausibili più modelli del lettore, possiamo ripetere il
confronto in ciascuno. Un motivo che regge in tutti consente di
scegliere anche senza sapere quale sia quello giusto. Se l'ordine si
inverte, abbiamo individuato un'incertezza su chi legge che ora conta.

La quantificazione è limitata. Se la sorella ha bisogno di *entrambe*
le informazioni per scegliere, bisogna includere quella decisione fra
gli usi. Sommare i progressi su due domande separate potrebbe assegnare
valore a un anticipo che per lei vale zero.

## 4. Dal confronto alla composizione

Fino a qui qualcuno ci ha offerto due formulazioni da confrontare.
Possiamo ricavare anche un ordine che nessuno ci ha offerto?

Consideriamo un caso ristretto. Ci sono n contributi autonomi. Ciascuno
risolve una questione al proprio termine e costa cᵢ > 0 in qualunque
posizione. Ogni ordine è lecito. Prendiamo un costo di attesa lineare,
per cui cerchiamo di minimizzare Σᵢ wᵢ τᵢ. Su un orizzonte finito in cui
tutte le questioni si chiudono, equivale a usare f(t) = T − t.

Scambiamo due contributi consecutivi a e b. I precedenti e i seguenti
conservano i loro tempi. Se a precede b, b attende in più cₐ. Se b
precede a, a attende in più cᵦ. Conviene mettere a davanti quando

    wᵦ cₐ ≤ wₐ cᵦ      ossia      wₐ / cₐ ≥ wᵦ / cᵦ.

Eliminando le inversioni si ottiene un ordine ottimo. È la classica
[regola di Smith](https://onlinelibrary.wiley.com/doi/10.1002/nav.3800030106)
per un problema di sequenziamento. Qui interessa il passaggio dalle
questioni aperte a un piano per esporre ciò che si sa. Perfino in
questo caso elementare, l'informazione più importante può venire
seconda se anticiparla ritarderebbe molto tutte le altre.

Appena entrano le dipendenze, la stessa regola applicata ai soli
contributi pronti può sbagliare. Supponiamo che A introduca una
distinzione indispensabile per capire B e che C sia indipendente.
Tutti costano uno. I pesi di A, B e C sono rispettivamente 1, 8 e 3.

| Ordine lecito | Costo di attesa |
|---|---|
| C A B | 3×1 + 1×2 + 8×3 = 29 |
| A C B | 1×1 + 3×2 + 8×3 = 31 |
| A B C | 1×1 + 8×2 + 3×3 = 26 |

Fra A e C, C ha il rapporto migliore. Iniziare da A permette però di
rendere disponibile B al secondo passo. È un motivo per aprire una
spiegazione con una distinzione a cui, presa da sola, il lettore
attribuisce scarsissimo valore.

La dipendenza può anche scomparire. Se il lettore ha già acquisito A,
può diventare lecito partire da B. Se A era dovuta solo per rendere B
comprensibile, si può considerare di ometterla. Se il lettore ha
chiesto di verificare le premesse, A conserva una funzione autonoma.

Perciò copiare l'ordine della prova nella risposta darebbe un risultato
fragile. **Ciò che è servito a parrot0 per scoprire una conseguenza e
ciò che serve all'altro per potersene servire possono avere dipendenze
diverse.** La memoria della prova offre un insieme iniziale di relazioni
da interrogare.

## 5. Che cosa insegna una preferenza

Ora percorriamo il ragionamento all'indietro. Abbiamo assistito a
una scelta fra due ordini. Quanto ne possiamo imparare?

Nel caso di due contributi indipendenti del §4 siano x il rapporto
wₐ/wᵦ e d il rapporto cₐ/cᵦ. Supponiamo di avere un giudizio esplicito
fra le due versioni, a parità di contenuto, a costi conosciuti, e che
il giudizio segua il criterio lineare. Allora

    «a prima di b va almeno altrettanto bene»  implica  x ≥ d
    «b prima di a va almeno altrettanto bene»  implica  x ≤ d.

La preferenza stretta rende stretta la disuguaglianza. Se il rapporto
fra i pesi resta stabile in più occasioni, ogni confronto taglia via
una parte dei valori possibili. Fra i limiti inferiori conta il massimo,
fra i superiori il minimo. Qualunque valore positivo rimasto rispetta
tutti i giudizi ricevuti, per la stessa equivalenza del §4.

Supponiamo che due giudizi deboli abbiano lasciato

    2 ≤ x ≤ 4.

| Nuova proporzione dei costi d | Che cosa si può prevedere |
|---|---|
| 1 | a prima di b |
| 3 | Entrambi gli ordini sono ancora possibili |
| 5 | b prima di a |

È già avvenuto un trasferimento. Si possono prevedere **due scelte
opposte da una medesima preferenza** senza averle incontrate e senza
sapere se x sia 2, 3 o 4. Mettere nella KB «a prima di b» dopo il primo
giudizio avrebbe perso proprio questa possibilità.

Il caso centrale suggerisce dove una correzione sarebbe informativa.
Se stiamo già scrivendo insieme un testo e l'autore sta scegliendo fra
due versioni, lì il suo giudizio restringerebbe l'intervallo. Se ha
fretta di sapere dove andare, il vantaggio di insegnare qualcosa a
parrot0 difficilmente giustifica interromperlo.

Supponiamo adesso che arrivi un giudizio a favore di b per d = 1.
Richiede x ≤ 1. Insieme al precedente x ≥ 2 testimonia che il modello
non regge. Per trovare la contraddizione bastano i due episodi che
fissano i limiti incompatibili. Per guarirla occorre sapere di più.

- Chi legge conosceva già a? Il tempo di disponibilità potrebbe
  essere zero in entrambi gli ordini.
- Il secondo contributo dava un senso al primo? Potrebbe essere
  caduta l'indipendenza.
- La persona stava dettando a qualcun altro ciò che leggeva?
  Potrebbe essere cambiato il costo di aspettare.
- Un ordine suonava condiscendente? Potrebbe essere entrato in gioco
  un giudizio che il modello trascura interamente.

L'intervallo vuoto localizza due episodi da rileggere. Da solo lascia
aperte tutte queste spiegazioni. E se i tempi erano solo stimati,
prima di dichiarare il conflitto bisogna controllare che persista
anche lasciandoli variare entro le stime ammesse.

Qui si vede un lavoro specifico per la memoria profonda. Per scegliere
oggi possono bastare i due estremi. Per ritirare domani la testimonianza
che dava il massimo bisogna poter ritrovare il limite successivo. Per
scoprire che il confronto valeva solo quando si dettava occorre poter
rileggere anche gli episodi che **non avevano spostato alcun estremo**.
Un riassunto sufficiente per la scelta può essere insufficiente per
imparare a scegliere.

## 6. Il dato che una conversazione ordinaria non dà

Abbiamo concesso al §5 un privilegio grande. Qualcuno aveva visto le
due formulazioni ed espresso un confronto pertinente. Di solito
parrot0 ne emette una sola.

Supponiamo che nell'ottanta per cento dei casi comparabili in cui è
stata detta A l'altra persona abbia saputo subito indicare l'ingresso.
Ammettiamo perfino che quella frequenza dia esattamente la probabilità
di riuscita usando A in quella popolazione. Ecco due mondi compatibili
con tutto ciò che abbiamo osservato se abbiamo sempre detto A.

| Mondo | Riuscita con A | Riuscita con B |
|---|---|---|
| I | 0,8 | 0,5 |
| II | 0,8 | 0,9 |

Ripetere A indefinitamente lascia aperto il segno del suo vantaggio.
E anche conoscendo entrambe le colonne sapremmo qualcosa sulla riuscita
di un compito. La persona potrebbe apprezzare di più la versione che
le lascia il gusto di arrivarci da sola.

Ci sono poi due storie che possono produrre lo stesso confronto
esplicito. Nella prima la persona voleva da sempre che le si desse
prima il luogo. Nella seconda, sentendo la proposta di parrot0, si
accorge di poter intanto far muovere la sorella. Ora vuole il luogo
per primo. «Sì, molto meglio così» è sincero in entrambe.

Il [ventunesimo testo](2026-12-13-origine-del-compito.md) trovava
questo problema nella formazione di un compito condiviso. Qui
l'effetto può arrivare fino ai criteri con cui verrà giudicata la
prossima risposta. Occorre datare anche la formazione della preferenza,
quando si riesce a ricostruirla, e poter lasciare ignoto il suo inizio.

| Traccia rimasta | Quale uso è giustificato in prima istanza |
|---|---|
| «Per questa telefonata dammi prima il luogo» | Vincolo locale sull'ordine |
| «Fra le due stesure preferisco la seconda» | Confronto fra quelle versioni nella situazione del giudizio |
| La sorella si incammina dopo la prima frase | Evidenza sulla possibilità di agire a quel punto, da confrontare con ciò che sapeva già |
| Un autore apre spontaneamente con il luogo | Attestazione di un uso in un contesto |
| Parrot0 rilegge A e vi ritrova il luogo | Verifica interna di una lettura possibile |

Il passaggio da una riga all'altra richiede un'ipotesi ulteriore.
Perfino un confronto esplicito fra versioni permette di aggiornare
l'intervallo del §5 solo nella misura in cui reggono le ipotesi che
collegano quel giudizio all'attesa.

## 7. Come potrebbe nascere un criterio che nessuno ha nominato

Il rischio teorico è di aver spostato il lavoro infinito dalla lista
delle competenze alla lista delle cose che un lettore vorrebbe poter
fare presto. Torniamo all'ingresso del museo. Supponiamo che nella KB
manchi qualunque preferenza su come ordinare le informazioni di viaggio.

Un episodio conservato contiene una prima risposta, un'interruzione
e una ripresa.

> «Arrivate alle 18:10.»
>
> «Aspetta, mia sorella sta andando via. Dove le dico di andare?»
>
> «All'ingresso nord.»

Prima di trattarlo come una lezione di stile, proviamo a leggerlo come
una storia del mondo.

1. **Ricostruire il seguito effettivo.** La questione interposta è
   dare una direzione alla sorella. Chi deve dare l'indicazione e chi
   deve muoversi sono due persone diverse. La domanda fornisce già
   un uso osservato che non occorreva elencare in anticipo.
2. **Risalire alla premessa.** Per scegliere fra due direzioni occorre
   distinguere le destinazioni compatibili. Il punto d'incontro detto
   nella ripresa fornisce quella distinzione se chi ascolta sa collegare
   il nome dell'ingresso a un percorso.
3. **Variare il momento.** Anticipare la ripresa, mantenendo fermi i
   fatti e gli impegni, avrebbe reso disponibile prima quella premessa.
   Verificare che fosse già nota a chi rispondeva. Se l'ha appresa
   durante l'interruzione, l'alternativa era allora impraticabile.
4. **Cercare il medesimo rapporto altrove.** Rileggere episodi in cui
   un atto in corso dipendeva da una distinzione consegnata più tardi,
   inclusi quelli in cui l'ordine opposto era preferito. Il primo
   episodio propone la relazione da cercare. La sua portata rimane
   da stabilire.

Il punto 3 produce un giudizio circoscritto. Anticipare il luogo
avrebbe permesso di dare l'indicazione prima. La sorella avrebbe potuto
andarsene comunque. Anche l'interruzione avrebbe potuto avere luogo
perché la persona desiderava una conferma.

Ora consideriamo chi, durante una riunione, deve distribuire la bozza
giusta e poi discuterne le modifiche. Un titolo ripetuto su due versioni
lascia aperta la scelta. La data potrebbe risolverla. Se anche la data
coincide, può servire il nome di chi l'ha rivista. Quale dato anticipare
si ricava tornando dalla decisione ai documenti effettivamente in
concorrenza. Se sono già tutti davanti alla stessa copia, può essere
più utile aprire con la modifica.

Per ottenere questo trasferimento servono conoscenze specifiche sui
documenti. Il guadagno sarebbe poter acquisire domani una nuova maniera
di distinguere due copie e usarla anche per decidere **come iniziare
una risposta**, senza una seconda lezione sulla prosa.

Il movimento fra i tre piani della serie diventerebbe visibile.

| Piano | Che cosa cresce |
|---|---|
| Conoscenza del mondo | Quale differenza permette a questa persona di compiere quell'atto |
| Conoscenza della condotta | Quando vale la pena di anticipare l'informazione che porta la differenza |
| Formazione | Come ricavare da una ripresa del dialogo un confronto fra due modi di esporre lo stesso contenuto |

Una possibile lezione al secondo piano sarebbe «Quando sto dando
istruzioni a qualcuno, dimmi prima quello che gli permette di fare il
passo successivo». La restrizione «solo se ti dico che siamo al
telefono» dovrebbe restringerne l'impiego. «Ritiro quella preferenza
sull'ordine» dovrebbe toglierne il sostegno, lasciando intatte le altre
ragioni eventualmente presenti, la vicenda della sorella e il sapere
su come distinguere due documenti.

Al terzo piano si potrebbe insegnare «Quando ti interrompo per chiedere
un dettaglio che avresti dato più avanti, controlla se mi serviva per
fare qualcosa che era già in corso». Una persona che rigetta questa
interpretazione della propria interruzione ci restituisce a sua volta
un caso da cui apprendere i limiti dello schema.

## 8. Quello che si può imparare leggendo

Una parte degli episodi può provenire dalla lettura di conversazioni
altrui, di revisioni, di testi con più stesure. L'allineamento nella
IR offre una possibilità specialmente interessante per parrot0. Si
possono incontrare **due realizzazioni di uno stesso impegno prima di
saperle generare entrambe**.

Una revisione sposta una condizione davanti alla conclusione. Per
prima cosa bisogna verificare se sono rimasti fermi riferimento,
portata, fonte, modalità e forza dell'atto. Cambiare «è» in «potrebbe
essere» può correggere una tesi. Trattarlo come un semplice cambiamento
di tono insegnerebbe a confondere due impegni.

Se l'impegno regge, si può cercare la prima pausa alla quale le due
stesure consentono seguiti diversi. Il procedimento dei §§2–3 suggerisce
un asse di confronto anche se il revisore ha lasciato soltanto i testi.
Il fatto che un revisore abbia conservato una versione offre poi un
indizio sulla sua scelta. Restano da scoprire le alternative che aveva
considerato e le sue ragioni.

Questo lascia un residuo importante del dodicesimo testo. Immaginiamo
che tutte le questioni che sappiamo porre diano profili identici, e
che in una comunità una versione suoni comunque più naturale. Possono
mancare usi sociali, aspettative su ciò che viene messo a contrasto,
abitudini ritmiche o semplicemente esperienza di come parla quella
comunità. Sarebbe circolare introdurre fra le questioni «suona bene?»
e dichiarare risolto il problema grazie al §3.

C'è però una distinzione utile anche qui. Contare quante volte una
forma è apparsa e stimare quanto spesso sia stata scelta **quando
entrambe erano possibili** sono lavori diversi. Se conosco due rese
di una relazione, posso cercare nella memoria occasioni che ammettevano
entrambe. Una nuova conoscenza sulla portata di una delle due può farmi
escludere dal confronto metà degli esempi di ieri. Può cambiare il
giudizio graduato senza che nel frattempo io abbia letto una sola frase
nuova. Anche il denominatore dipende da ciò che so leggere.

Prendiamo cento occorrenze, sessanta di A e quaranta di B. Una
distinzione appena imparata mostra che in cinquanta delle sessanta
occorrenze di A la forma B avrebbe cambiato il referente. Supponiamo
che negli altri casi entrambe le forme conservino l'impegno. Fra le
occasioni di scelta così ricostruite, A passa dal 60% al 20%, dieci
casi su cinquanta. La conoscenza nuova può rovesciare la tendenza
apparente anche se nessuno ha mai corretto esplicitamente lo stile.

Che le due rese fossero entrambe ammissibili per me oggi lascia incerto
se lo fossero per l'autore allora. Un lessico regionale, una consegna
del redattore o una citazione obbligata possono cambiare il confronto.
L'uso attestato resta prezioso anche quando manca una base per
attribuire una preferenza.

## 9. Dove la proposta rischia di fallire in parrot0

Il [piano sull'interlocutore](../plans/interlocutore-di-frontiera.md)
lega già situazione, possibilità, ragioni, aspettativa ed esito. Nella
KB i [frame di turno](../../kb/core/turn-frames.p0) offrono una lettura
condivisa, le [decisioni](../../kb/core/decisions.p0) mantengono visibili
candidati e preferenze condizionali, gli [episodi](../../kb/core/episodes.p0)
conservano candidati e aspettativa al momento del verdetto. Il
[contatto](../../kb/core/contact.p0) distingue l'ipotesi nata da un uso
dalla sua conferma.

La proposta aggiunge una domanda che attraversa questi oggetti.
**Se avessi detto prima questo pezzo, quale seguito sarebbe diventato
possibile per quale persona, e che cosa avrei ritardato in cambio?**

Ci sono tre modi precisi di mancare il risultato.

- Il confronto cambia soltanto quando il luogo viene nominato con
  parole già viste. Si è imparata una regolarità di superficie. La
  dipendenza fra l'atto e la distinzione necessaria resta da dimostrare.
- Il confronto rimane identico quando si scopre che la sorella conosce
  già il luogo e deve solo decidere quanto aspettare. È venuta meno
  proprio la ragione che autorizzava l'anticipo. Se la scelta resta,
  deve avere un altro sostegno.
- Rileggendo l'episodio, parrot0 conclude che il lettore sapeva già
  tutto ciò che parrot0 ha imparato dopo. Così ogni spiegazione ben
  riuscita rischia di diventare retroattivamente superflua.

Il terzo fallimento è il più profondo. Anche con una memoria perfetta
del dialogo, il lettore che oggi lo ripercorre può disporre di strumenti
che nessuno dei due possedeva allora. La nuova lettura deve poter
scoprire una possibilità trascurata e insieme riconoscere a chi fosse
accessibile in quel momento. È un problema di attribuzione dentro la
KB completa, comune alla memoria di sé e alla comprensione dell'altro.

La domanda successiva è dunque **come si forma e si corregge un'ipotesi
su ciò che un'altra persona può già ricavare, quando parrot0 dispone di
una sola mente e deve continuare a usarla tutta?**

Il [ventitreesimo testo](2026-12-13-prospettiva-altrui.md) risale
dalle capacità attribuite a una persona alle differenze che devono
esserle accessibili e cerca il limite di questa ricostruzione.

## 10. Precedenti e debiti

- W. E. Smith, [*Various optimizers for single-stage production*](https://onlinelibrary.wiley.com/doi/10.1002/nav.3800030106),
  1956. Il §4 riprende il risultato sul tempo di completamento pesato.
  La riduzione a contributi indipendenti è l'ipotesi da sorvegliare
  quando lo si applica al discorso.
- Cohn-Gordon, Goodman e Potts, [*An Incremental Iterated Response
  Model of Pragmatics*](https://aclanthology.org/W19-0109/), 2019.
  Modellano il ragionamento pragmatico incrementale nella produzione
  e nell'interpretazione. Qui il confronto riguarda il momento in cui
  un uso diventa stabilmente disponibile lungo una risposta.
- Perdomo, Zrnic, Mendler-Dünner e Hardt, [*Performative Prediction*](https://proceedings.mlr.press/v119/perdomo20a.html),
  2020. Studiano decisioni fondate su previsioni che possono cambiare
  la distribuzione degli esiti. Il §6 distingue il problema di osservare
  una sola alternativa da quello di contribuire a formare la preferenza
  che poi si osserva.
