# Dossier — il paradigma di automiglioramento (sessione del 15 novembre 2026)

> **Da dove riprendere.** Il [bilancio e la roadmap](2026-12-14-bilancio-e-roadmap.md)
> collocano il lavoro nella fase 2. La [ricerca profonda contro
> l'ignoto](2026-12-14-ricerca-profonda.md) prende forma nella
> [IR borderless](2026-12-14-il-confine-mobile.md). Il
> [capitolo 81](2026-12-15-che-cosa-salvare-di-un-tentativo.md)
> chiede come due tentativi falliti possano suggerire sia una
> soluzione sia un'obiezione a quella soluzione.
>
> Il [capitolo 58](2026-12-13-teoria-a-livelli.md)
> ordina la teoria per livelli di concretezza, dalle abilità cognitive
> manifeste alla conoscenza prolog-like. Il [capitolo 59](2026-12-13-dal-ragionamento-alla-kb.md)
> scende lungo i livelli e risale dalle clausole già presenti in parrot0.
> Il [capitolo 60](2026-12-13-quando-basta-una-parte.md) ricava quando
> basta una parte del sapere. Il [capitolo 61](2026-12-13-formare-il-prossimo-passo.md)
> mostra come ricavare una strategia e una grandezza che la guida.
> Il [capitolo 62](2026-12-13-scoprire-che-cosa-contare.md) ricava
> le unità della misura dagli esiti delle operazioni. Il
> [capitolo 63](2026-12-13-ricordare-per-correggersi.md) segue la
> revisione fino alle condizioni che cambiano come si impara. Il
> [capitolo 64](2026-12-13-scegliere-come-imparare.md) separa l'uso di
> un modo di imparare dalla sua preferenza e dice che cosa può giudicarlo.
> Il [capitolo 65](2026-12-13-la-dimensione-che-mancava.md) genera le
> relazioni candidate quando la descrizione dei casi si rivela povera.
> Il [capitolo 66](2026-12-13-la-fila.md) ricava una relazione ripetuta
> dalle correzioni già fatte. Il
> [capitolo 67](2026-12-14-lo-stato-fermo.md) torna alla domanda della
> missione e dice che cosa è una risposta. Il
> [capitolo 68](2026-12-14-due-nomi-una-risposta.md) segue una domanda
> su due oggetti e individua dove si perde la seconda richiesta.
> Il [capitolo 69](2026-12-14-quale-fatto-risponde.md) segue un fatto
> che descrive la composizione quando si chiede la funzione.
> Il [capitolo 70](2026-12-14-dove-si-perde-lo-gnomone.md) distingue
> una risposta parziale da una lettura parziale dello stesso testo.
> Il [71](2026-12-14-il-confine-mobile.md) cerca una mossa a partire
> da ciò che una scelta di lettura ha lasciato fuori.
> Il [72](2026-12-14-il-generatore-delle-mosse.md) propone di separare
> due usi di uno stesso dato per rendere possibile un legame nuovo.
> Il [73](2026-12-14-la-contromossa-dell-ignoto.md) ricava dalle
> stesse relazioni i casi su cui le regole possibili dissentono.
> Il [74](2026-12-14-quale-legame-verificare.md) ricava dal confronto
> dei seguiti quale legame verificare per primo.
> Il [75](2026-12-14-dove-finisce-il-gruppo.md) forma una mossa da una
> correzione del confine e ne ricava la condizione di riuso.
> Il [76](2026-12-14-di-chi-e-l-ultima-parola.md) cerca nel testo le
> prove che più voci di un elenco condividono la parola che lo chiude.
> Il [77](2026-12-14-altri-rispetto-a-chi.md) segue *other* fino alla
> presupposizione che insegna un'appartenenza.
> Il [78](2026-12-14-quando-la-ricerca-impara.md) riparte dal
> [monito di F.](../../TODO_TEORY.md#monito-14-dicembre-2026-sera).
> Quando la ricerca rilegge la prova che le ha fatto scegliere
> un'esperienza, può cambiare come sceglierà la prossima.
> Il [79](2026-12-14-il-motore-della-volonta-interiore.md) chiede
> da dove venga l'impegno a riaprire una ricerca già conclusa.
> L'[80](2026-12-15-come-avanza-la-frontiera.md) segue una parte
> della IR ancora senza nome o poco collegata fino a un nuovo uso.
> L'[81](2026-12-15-che-cosa-salvare-di-un-tentativo.md) cerca quel
> collegamento fra i passaggi riusciti di rami interrotti.
> La [teoria in una pagina](2026-12-13-la-teoria-in-una-pagina.md)
> (capitolo 41) riassume i capitoli 28–40, dice che cosa è dimostrato
> e che cosa è assunto, e mette in ordine i problemi rimasti. Il piano
> a sei fasi è nel [capitolo 27, Stop and go](2026-12-13-stop-and-go.md).
> I capitoli 28–37 sono stati corretti dopo due revisioni
> indipendenti, e ciascuno elenca che cosa è cambiato. I termini sono
> raccolti nel [glossario](2026-12-13-glossario.md).

> **Che cos'è questo file.** Il resoconto vivo di una sessione di lavoro, tenuto
> aggiornato mentre procede. Richiesta di F.: studiare il progetto e fare gli
> upgrade che rendono parrot0 un interlocutore paragonabile a un LLM, lavorando
> in profondità; poi, a sessione avviata: *«non siamo al livello di problema
> meccanicistico ma al livello di design della cognizione automatica … se parti
> da un'analisi delle abilità attuali rischi di ricondurre il progetto a un
> compendio mai colmabile di limiti non superati; la questione è inquadrare il
> progetto in un paradigma di automiglioramento usando memoria profonda, abilità
> essenziali costruttiviste e pattern comportamentali dinamici e addestrabili»*.
>
> **Stato dell'albero di partenza:** `gen510-riparazioni@212fd900`.
> **Ordine di lettura:** §0 le conclusioni e l'autocritica · §1
> l'interpretazione · §2 che cosa ne discende · §3 il lavoro fatto, con le
> misure · §4 ciò che resta · §5 metodo e fonti.

---

## 0-bis. Seconda correzione di F.: il lavoro è la teoria, non il codice

*(dopo aver letto il §0)* F.: *«nessuna misura ci può accorciare la distanza dal
nostro obiettivo; la misura è una falsa speranza oltre che inutile; il problema
è concettuale: manca una teoria generale della costruzione della cognizione e
del ragionamento attraverso flussi … il tuo difetto è pensare a un problema di
coding in cui attraverso segnali di rinforzo costruire le parti mancanti»*.

Ha ragione su due punti che il §0 non aveva visto. Il §0 propone ancora, al
passo 5 e al punto F, **una misura** come arbitro; e l'intero §1 descrive un
*ciclo* senza dire di che cosa sia fatto il mezzo in cui quel ciclo dovrebbe
girare. La teoria è in
[`2026-11-15-teoria-dei-flussi.md`](2026-11-15-teoria-dei-flussi.md); contiene
anche l'argomento per cui una misura sul comportamento non può guidare la
costruzione (§1.1 di quel testo: ogni segnale sul comportamento è soddisfatto a
costo minimo da una scorciatoia). **Dove questo dossier e la teoria divergono,
vale la teoria**; in particolare la tabella d'ordine in fondo al §0 è superata
dall'ordine di costruzione del §7.5 della teoria. Da questo punto la sessione
non ha toccato codice.

Il passo successivo, sempre teorico, è
[`2026-11-15-autoproblemi-e-grammatica.md`](2026-11-15-autoproblemi-e-grammatica.md):
la premessa sugli **autoproblemi** (un problema la cui soluzione è la capacità
di risolverlo; equazione di punto fisso; risolvibile solo per approssimazioni,
sotto quattro condizioni) e la **comprensione grammaticale** trattata come
primo caso con la teoria dei flussi. Quel testo corregge la teoria in un punto
(l'attesa va con i luoghi aperti, non dopo) e vi aggiunge un principio (P9).

Terzo testo teorico:
[`2026-11-15-ancoraggio-accoppiamento-scala.md`](2026-11-15-ancoraggio-accoppiamento-scala.md)
— l'ancoraggio al significato come secondo autoproblema (che risulta essere lo
stesso, a risoluzione più fine: una sola partizione per posto); **L6** come
apprendimento per accoppiamento, in cui nessuno dei due poli è noto; il
*circuito di accoppiamento* come candidato a circuito di base; perché la sua
natura di soluzione è visibile solo oltre una soglia di scala; e la risposta
alla domanda sulla natura dell'algoritmo.

Quarto testo teorico:
[`2026-11-15-soglia-nel-mezzo-discreto.md`](2026-11-15-soglia-nel-mezzo-discreto.md)
— il punto più esposto del terzo. Conclusione: «discreto» era la parola
sbagliata. Le cascate locali discrete hanno soglie (dimostrato); ciò che il
continuo dà e il discreto non ha è il *legame per somiglianza*, che ha un
corrispondente (la classe, prodotto dello stesso circuito, se il circuito
ricade sui propri prodotti); la differenza residua è il momento della
decisione, con uscita nota (assestare presto e ritirare per dipendenze).
Quattro condizioni di trasferibilità, e una regione intermedia — coerenza
sbagliata — che è probabilmente dove vive un sistema nutrito a mano.

Quinto testo teorico:
[`2026-11-15-chiusura-sotto-astrazione.md`](2026-11-15-chiusura-sotto-astrazione.md)
— i prodotti dell'accoppiamento sono un **reticolo**, non una partizione
(correzione al terzo testo); le chiusure sono tre (verticale, orizzontale, di
secondo ordine) e insieme danno la ricorsione; la condizione sul mezzo è un
**formato unico**; ciò che decide quali astrazioni tenere è l'**economia**
(si tiene ciò che accorcia), che è la strozzatura senza la ristrettezza; e la
chiusura non è un meccanismo in più ma l'accoppiamento applicato fra piani. La
teoria si riduce a tre cose: un mezzo a formato unico, un movimento, un
criterio di permanenza.

Sesto testo teorico:
[`2026-11-15-formato-unico.md`](2026-11-15-formato-unico.md) — il formato è
definito dal circuito, non dalla sintassi; sette proprietà più una negativa
(il formato non fissa i posti); la forma minima è lo **schema**, una
configurazione parzialmente specificata, di cui occorrenza, cornice, classe,
attributo, licenza, contrasto, regolarità e lezione sono gradi di
specificazione; due operazioni lo lasciano chiuso (specificare, generalizzare).
Corregge il quinto: **un LLM ha due formati**, campo e pesi; il formato unico
pieno — campo e memoria nello stesso formato — è una proprietà che un LLM non
ha, e l'ultima sezione dice perché potrebbe essere impossibile.

Settimo testo teorico:
[`2026-11-15-illeggibilita-dei-pesi.md`](2026-11-15-illeggibilita-dei-pesi.md)
— «illeggibile» copriva quattro cose (presente, presentabile, articolata,
tracciabile); l'illeggibilità dei pesi non è un libro chiuso ma l'assenza di un
libro: una disposizione che ammette molte scomposizioni, nessuna canonica. Il
formato unico pieno del sesto testo è **indebolito**: due forme, *sorgente*
(schemi) e *derivato* (ciò che è veloce), con una legge — *nessuna
disposizione orfana*. E dichiara l'ipotesi scomoda dell'intera serie: che la
non-articolazione sia un vantaggio solo, e che ricostruirlo pezzo per pezzo
non lo ricostruisca.

Ottavo testo teorico:
[`2026-11-15-ipotesi-scomoda.md`](2026-11-15-ipotesi-scomoda.md) — l'ipotesi
resa precisa e messa alla prova. Nella forma «i corrispondenti non cooperano»
**cade**: nella teoria ridotta somiglianza, pertinenza, propagazione
dell'apprendimento e grado sono letture di un solo oggetto, il reticolo degli
schemi con i sostegni (condizione: *unicità della struttura*). Ne sopravvive
una più dura: che gli LLM abbiano risolto **il modo di arrivare** alla
comprensione, non la sua forma. Contiene un'autocritica della serie — sei
documenti sulla forma del punto fisso, quasi niente sull'iterazione — e una
biforcazione: trovare una dinamica discreta, oppure usare la forma per rendere
articolata una competenza nata altrove.

Nono testo teorico:
[`2026-11-15-dinamica-discreta.md`](2026-11-15-dinamica-discreta.md) — la
prima strada. Una sola quantità che ogni passo fa calare (la **lunghezza**: è
la stessa che un LLM riduce); il merito per **ablazione**, che è la derivata di
un sistema fatto di voci e attraversa i piani da sé; due sorgenti di mosse, la
ricorrenza e l'**arresto** («il residuo è il gradiente»); tre cicli a tre
velocità; *crescere abbondante, scegliere per merito, potare tardi*. Il punto
esposto si riduce a una frase: le due dinamiche scendono la stessa quantità,
non è detto che scendano nello stesso posto. È una domanda sul paesaggio.

Decimo testo teorico:
[`2026-11-15-paesaggio.md`](2026-11-15-paesaggio.md) — che cosa rende benigno
un paesaggio non è la continuità ma come le parti della soluzione
interagiscono: **i sostituti sono innocui, i complementi sono le trappole**; i
complementi graduati si salgono alternando, quelli tutto-o-niente fermano
chiunque. Poiché la lingua è stata imparata per piccoli passi, i suoi
complementi sono graduati — proprietà della lingua, non del mezzo. Corregge il
nono in due punti («lo stesso posto» è equivalenza di funzione; il merito è il
contributo marginale mediato sugli ordini, non l'ablazione di una voce) e
aggiunge la *monotonia della struttura*. Resta una domanda sola, quantitativa:
quanto sono alti i gradini che la lingua offre.

Undicesimo testo teorico:
[`2026-11-15-altezza-dei-gradini.md`](2026-11-15-altezza-dei-gradini.md) —
«altezza» era una grandezza dove ne servono due: quanto un gradino rende ogni
volta, e a quanti casi si applica. Quattro caselle; un passo discreto ne vede
bene tre (grammatica; fatti e riferimenti, uno per uno; tendenze lungo le
dimensioni che il suo reticolo ha) e non la quarta: **ciò che è basso e largo
lungo dimensioni che nessuno ha proposto** — senso comune, plausibilità, tatto.
Profilo previsto: comprensione *esatta* forte, *graduata* debole, il contrario
di un LLM; con il dubbio dichiarato che le due non siano separabili. Chiude la
linea del «punto più esposto»: oltre restano domande sulla lingua, non sulla
teoria.

Dodicesimo testo teorico:
[`2026-11-15-esatto-e-graduato.md`](2026-11-15-esatto-e-graduato.md) —
l'obiezione sulla separabilità, scomposta in tre. Le due vie sono distinte, e
nessuna fa a meno dell'altra; ma il giudizio graduato che serve a *leggere* non
sta nella casella irraggiungibile: **l'ambiguità propone la propria
dimensione**, e i casi non ambigui rispondono. Ciò che resta fuori portata è
ciò che non decide fra letture — che cosa è naturale dire. Profilo corretto:
buon lettore, ragionatore affidabile, parlante rigido. Lo svantaggio di un
sistema articolato è nel **parlare**, non nel capire — più severo, per un
interlocutore. I profili di un sistema articolato e di un LLM risultano
speculari.

Tredicesimo testo teorico, linea nuova (domanda di F. sull'inferenza che negli
LLM emerge al livello aggregato):
[`2026-11-15-inferenza-macroscopica.md`](2026-11-15-inferenza-macroscopica.md)
— eseguire, descrivere e sintetizzare sono tre cose. Per **eseguire** un
circuito emerso il continuo non serve; **descriverlo** come circuito è una
teoria efficace, valida dove il livello macroscopico è *chiuso* e non
nell'alone; per **sintetizzarlo** il continuo dà la **nucleazione** — una
struttura che comincia a esistere senza che nessuno l'abbia proposta. Tutta la
dinamica dei testi precedenti è invece di *proposta*. Il limite del discreto e
l'alone del continuo sono lo stesso limite visto dalle due parti. Rilegge la
scommessa di `PRINCIPLES.md`: giusta per ciò che è netto, e affidata allo
strumento sbagliato (l'introspezione dà il racconto, non il circuito).

Quattordicesimo testo teorico, sull'ipotesi di F. del *circuito cognitivo
dinamico adattivo*:
[`2026-11-15-circuito-dinamico.md`](2026-11-15-circuito-dinamico.md) — i pesi
non sono un circuito, sono un **generatore di circuiti**; l'inferenza ne
**istanzia** uno per ogni ingresso, costruendolo mentre lo usa (instradamento e
porte calcolati dal contenuto). Il modello rudimentale di F. (luoghi, porte,
operatori) enunciato; tre modi di gestire il mai visto. La scommessa
sull'autosomiglianza resa precisa: tre livelli per velocità (lento, medio,
rapido) e *ciò che a un livello è imparare, al livello sopra è inferire*.
parrot0 ha per disegno gli stessi tre livelli (conoscenza, sessione, turno).
Dove si spezza per un sistema articolato: nucleare a un livello richiede il
generatore del livello sopra, e al livello lento manca — da cui *l'apprendimento
come lettura di livello superiore*.

Quindicesimo testo teorico:
[`2026-11-15-apprendimento-come-lettura.md`](2026-11-15-apprendimento-come-lettura.md)
— leggere, tolto ciò che si legge: elementi, generatore, configurazione
assestata, residuo. Una **torre a tre piani** con una regola: *l'esito di un
piano è il generatore del piano sotto*; in cima il nucleo fisso. Al secondo
piano gli elementi sono **episodi**, la frase è **la conversazione**, le parole
funzionali sono il **metalinguaggio**, la grammatica è il **contratto della
lezione**, l'ambiguità è l'**attribuzione del merito**. Trovano posto tre cose
che il progetto trattava come capacità a sé: la *memoria profonda*
(l'arricchimento del secondo piano), il *sogno* (il secondo piano che legge
senza interlocutore, su episodi riproposti e mescolati), la *rilettura*. I tre
pilastri nominati da F. all'inizio hanno ciascuno un posto.

Sedicesimo testo teorico:
[`2026-11-15-schemi-di-formazione.md`](2026-11-15-schemi-di-formazione.md) — il
terzo piano. Il nucleo dice *come* si forma uno schema; non dice fra che cosa
generalizzare, lungo che cosa, fin dove, con quanti casi, che cosa fare delle
eccezioni. Uno **schema di formazione** risponde a queste domande per una
specie di cose: condizione, mossa, misura. Le mosse sono del nucleo e sono un
repertorio chiuso; condizione e misura si imparano. Gli schemi di formazione
sono **il codice in cui gli schemi sono scritti**: è per questo che imparare
costa meno man mano che si sa. Il seme è la prudenza del nucleo. E la
conclusione: il terzo piano di parrot0 esiste ed è **fuori da parrot0** — è
`MANTRA.md`. È il contenuto esatto di «interiorizzare il supervisore» (§1.3).

Diciassettesimo testo teorico (16 novembre):
[`2026-11-16-mantra-come-schemi-di-formazione.md`](2026-11-16-mantra-come-schemi-di-formazione.md)
— i ventisei mantra letti uno per uno. Hanno **tre destini**: circa metà
diventano schemi di formazione; quattro sono condotta del primo piano; un terzo
esiste perché il substrato non ha una proprietà, e in un mezzo che la ha *si
dissolve*. Un dizionario dalla lingua di chi costruisce a quella del sistema, e
la traduzione dei principali in condizione, mossa, misura, ciascuno con una
forma dicibile. Un mantra è *il verdetto dell'economia, anticipato al primo
caso*. Una precondizione — il sistema deve compiere le proprie formazioni,
altrimenti i mantra non hanno su che cosa agire — e quattro stadi
dell'interiorizzazione, il terzo dei quali è riordinare da sé la conoscenza che
c'è già.

Diciottesimo testo teorico (16 novembre), su un materiale portato da F. — i
lavori in cui dentro un trasformatore è stato identificato un algoritmo:
[`2026-11-16-definire-e-isolare-un-circuito.md`](2026-11-16-definire-e-isolare-un-circuito.md)
— la **scala dell'evidenza** in quattro gradini (risposta, rappresentazione,
intervento, circuito validato) e il metodo della coppia minima. Due conferme:
le sette classi di un circuito ricostruito sono le operazioni della teoria, e
quel circuito **è l'esclusione** postulata nel documento sull'accoppiamento.
Una correzione: un circuito non è ciò che lavora ma ciò che *lavorerebbe* (le
teste di riserva). I luoghi derivati; lo stesso algoritmo in molte reti. E la
**definizione** che mancava alla serie: fedeltà, completezza, minimalità,
portata, specie. In un sistema articolato la traccia non è il circuito: è la
materia da cui ricavarlo.

Diciannovesimo testo teorico (13 dicembre), sulla conoscenza viva come
nucleo generativo di parrot0,
[`2026-12-13-conoscenza-viva-e-stato.md`](2026-12-13-conoscenza-viva-e-stato.md).
Due storie con la stessa risposta possono richiedere giudizi diversi dopo
lo stesso seguito. Il testo definisce lo stato sufficiente rispetto ai
seguiti ammessi e mostra come, in un frammento finito, si ricavano le
distinzioni mancanti risalendo dalle conseguenze alle premesse. La
congettura è che gli usi già presenti nella KB possano generare questi
seguiti e orientare così la formazione della IR, il richiamo del passato
e la revisione degli stessi criteri di apprendimento. Resta aperto come
scegliere composizioni fertili nel mondo aperto.

Ventesimo testo (13 dicembre),
[`2026-12-13-pertinenza-e-scelta.md`](2026-12-13-pertinenza-e-scelta.md).
La pertinenza dipende anche dall'impegno in corso. Quando più mosse
sono legittime, ogni coppia di letture può ammettere una risposta comune
senza che ce ne sia una per tutte. Con k mosse bastano al più k situazioni
per testimoniare l'impedimento, anche in un mondo infinito. Risalendo
dalle condizioni di validità di due mosse si ricava la forma di una
domanda utile e si può cercare nella KB chi sia in grado di rispondervi.
Rimane aperta l'origine degli impegni impliciti.

Ventunesimo testo (13 dicembre),
[`2026-12-13-origine-del-compito.md`](2026-12-13-origine-del-compito.md).
Il fine della persona, la questione in discussione e l'impegno di chi
risponde possono variare separatamente. Dalle differenze che si possono
lasciare irrisolte si ricostruiscono, sotto ipotesi esplicite, le regioni
massimali su cui una risposta comune è possibile. Restano indeterminati
il verso della preferenza e il valore relativo delle mosse. Una proposta
di parrot0 può generare un compito condiviso, e l'assenso successivo non
prova che quel compito fosse già nell'intenzione iniziale.

Ventiduesimo testo (13 dicembre),
[`2026-12-13-giudizio-graduato.md`](2026-12-13-giudizio-graduato.md).
Due formulazioni equivalenti alla fine della lettura possono rendere
possibili azioni diverse durante la lettura. Un uso della conoscenza
offre così un criterio per ordinare ciò che si dice. In un modello
finito si ricava quando una preferenza regge per ogni costo di attesa
ammesso e quanto si impara da un confronto esplicito. Episodi oggi
ininfluenti sulla scelta possono diventare decisivi per rivederne il
criterio. Restano aperti il giudizio di naturalezza a parità di usi e
la ricostruzione di ciò che il destinatario sa già fare.

Ventitreesimo testo (13 dicembre),
[`2026-12-13-prospettiva-altrui.md`](2026-12-13-prospettiva-altrui.md).
La prova con cui parrot0 attribuisce un ragionamento può usare fatti
ignoti a chi lo compie. In un modello finito si ricavano dalle capacità
le distinzioni che devono essere accessibili alla persona. Si determina
anche quando nessuna distribuzione delle informazioni spiega insieme
ciò che sa fare e ciò che le riesce impossibile, se si suppone che
sappia combinare liberamente i dati. Resta da capire come emerga in
parrot0 la composizione mancante quando nessuno ne ha indicato le parti.

Ventiquattresimo testo (13 dicembre),
[`2026-12-13-formazione-della-composizione.md`](2026-12-13-formazione-della-composizione.md).
Prima di conoscere la risposta si può già sapere come dovrebbe cambiare
se si rinominassero degli oggetti. In un albero di corrispondenze
biunivoche questo vincolo individua le parti necessarie e, con almeno
tre alternative, determina la funzione che le compone. Per operazioni
a più argomenti una legge più forte permette di cercare le composizioni
anche quando danno lo stesso esito. Una risposta può essere univoca
per ragioni estranee al compito. Resta da capire come si imparino le
variazioni che il compito autorizza.

Venticinquesimo testo (13 dicembre),
[`2026-12-13-variazioni-legittime.md`](2026-12-13-variazioni-legittime.md).
Dal controllo di un piano si possono ricavare variazioni che conservano
la riuscita. Quando il criterio è noto solo in parte, si può imparare
quali esiti accettati ne rendano accettabili altri. Il testo determina
quando l'esistenza di una soluzione per ciascun criterio ancora possibile
garantisce un piano comune. La distinzione fra conservare una possibilità
e conservare una garanzia ritorna nella revisione delle prove di parrot0.
Resta da costruire la situazione alternativa con tutte le sue conseguenze.

Ventiseiesimo testo (13 dicembre),
[`2026-12-13-mondi-alternativi.md`](2026-12-13-mondi-alternativi.md).
La storia accaduta e le sue alternative possono condividere leggi ancora
ignote. Per meccanismi deterministici si ricava un controllo congiunto
sulle sole applicazioni incontrate. Si può così stabilire che un valore
rimanga identico anche ignorando quale sia. In una rete monotona bastano
due valutazioni per calcolare gli estremi. Un solo effetto di verso
opposto può rendere ingannevole il loro accordo. Resta da capire quando
cercare una differenza causale che nessun episodio ha ancora rivelato.

Ventisettesimo testo (13 dicembre),
[`2026-12-13-stop-and-go.md`](2026-12-13-stop-and-go.md).
Punto di sosta e di ripartenza. Sei fasi collegano i risultati della
serie alla missione generale. Per ciascuna si indica quale lavoro deve
passare dal supervisore a parrot0 e come riconoscere quel passaggio.
Il prossimo incarico riguarda la scelta di un'esperienza capace di
distinguere spiegazioni che finora hanno funzionato altrettanto bene.

Ventottesimo testo (13 dicembre, corretto dopo revisione),
[`2026-12-13-quale-esperienza-cercare.md`](2026-12-13-quale-esperienza-cercare.md).
L'esperienza lascia in piedi più regole, e lo schema in uso è una di
loro. Il debito sono i casi su cui si dividono. Un uso è a credito
quando il caso presente cade lì, ed è la condizione ordinaria di ogni
trasferimento. Merita lavoro per tre ragioni dichiarate. Per le
congiunzioni, con soli casi favorevoli, si dimostra che le conferme
simili non eliminano niente e che un caso contrario dice quale
condizione conta solo se differisce in una cosa. Il titolo a chiedere
viene dalla decisione dell'altro. Un debito aperto trasforma la prosa
ordinaria in prova.

Ventinovesimo testo,
[`2026-12-13-giro-intero.md`](2026-12-13-giro-intero.md). Un motore
solo, riempire un luogo aperto che ha titolo, da sei sorgenti. Undici
stazioni, con ciò che il progetto dichiara già e ciò che manca. Il
controllo del titolo un luogo alla volta è sbagliato, e quello esatto
costa. Il giro non è chiuso. All'ingresso e alla formazione resta
qualcuno che sa dove guardare.

Trentesimo testo,
[`2026-12-13-origine-delle-caratteristiche.md`](2026-12-13-origine-delle-caratteristiche.md).
Il campo di un episodio. Le candidate a spiegare le eccezioni sono ciò
che sta in tutte e in nessun caso conforme. La stima vale per le
presenze e per voci né rare né comuni. Riconoscere la stessa voce in
due episodi è già un vocabolario.

Trentunesimo testo,
[`2026-12-13-correggere-il-modo-di-imparare.md`](2026-12-13-correggere-il-modo-di-imparare.md).
Sei cautele note come casi di una regola. Ciò che non varia fra i
sostegni non è assolto. La robustezza come minimo insieme di ritiri.
Una cautela va cercata contando, non per intersezione. La scala della
regia esterna.

Trentaduesimo testo,
[`2026-12-13-cercare-in-una-conoscenza-che-cresce.md`](2026-12-13-cercare-in-una-conoscenza-che-cresce.md).
Il lavoro di un turno deve dipendere da ciò che il turno apre. Due
condizioni, e la seconda, sui luoghi derivati, è la più incerta.
L'esperienza ordina e non esclude. Una prova positiva compilata non
contrae debiti propri.

Trentatreesimo testo,
[`2026-12-13-dire-quando-molte-risposte-sono-giuste.md`](2026-12-13-dire-quando-molte-risposte-sono-giuste.md).
Dire come leggere per conto di un altro, dichiarato come assunzione.
Il contenuto è la derivazione meno ciò che l'altro ha. Il carico dei
luoghi aperti per l'ordine. Un'ipotesi sulla variazione che resta
fissato il contenuto.

Trentaquattresimo testo,
[`2026-12-13-imparare-da-cio-che-i-testi-tacciono.md`](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md).
Ciò che un testo suppone nel lettore si ritrova nella forma dei suoi
buchi. Accomodare è formare. Contro la deriva di chi impara leggendo
il conteggio non regge e il contrasto sì, in un modello favorevole.

Trentacinquesimo testo,
[`2026-12-13-quando-la-risposta-e-lontana.md`](2026-12-13-quando-la-risposta-e-lontana.md).
Un ragionamento lungo come passi limitati rivolti a sé stessi.
Risolvere il nuovo ripercorrendo il vecchio e riparando dove si rompe.
Che la difficoltà si sposti sulla disposizione dei passi è una
congettura.

Trentaseiesimo testo,
[`2026-12-13-quando-la-regola-non-decide-sempre.md`](2026-12-13-quando-la-regola-non-decide-sempre.md).
La variabilità è ciò che resta dopo le distinzioni che convengono.
Quanti casi servono per credere a una distinzione scelta fra molte.
Una nuova eccezione aggiorna un conto e non crea candidate.

Trentasettesimo testo,
[`2026-12-13-che-cosa-conta-come-paragonabile.md`](2026-12-13-che-cosa-conta-come-paragonabile.md).
Il confronto come profilo previsto per famiglie. Prove per variazione.
La seconda condizione di riuscita come andamento a sistema congelato.
Quanto materiale serve per la parola «paragonabile».

Trentottesimo testo,
[`2026-12-13-che-cosa-non-si-impara.md`](2026-12-13-che-cosa-non-si-impara.md).
Un criterio per decidere che cosa sta nel nucleo. Otto voci, di cui
quattro sono obblighi di conservazione. Ciò che è scritto a mano vale
come lezione dell'autore, con robustezza uno, e può essere
riguadagnato.

Trentanovesimo testo,
[`2026-12-13-due-nuclei-a-confronto.md`](2026-12-13-due-nuclei-a-confronto.md).
Anche in un trasformatore le operazioni sono fisse e le condizioni
apprese. La differenza è quanto è stato appreso, la somiglianza e
l'assestamento sotto molti vincoli. Ciò che si costruisce intorno a
un modello corrisponde alle voci aggiunte al nucleo.

Quarantesimo testo,
[`2026-12-13-quanto-bisogna-leggere.md`](2026-12-13-quanto-bisogna-leggere.md).
Imparare da un caso vale un fattore e non un ordine di crescita, e
solo per chi conserva gli episodi. La scala di una persona è
raggiungibile, quella di un modello no. Tre misure da fare per prime.

Quarantunesimo testo,
[`2026-12-13-la-teoria-in-una-pagina.md`](2026-12-13-la-teoria-in-una-pagina.md).
La sintesi, il controllo di unicità della struttura, lo stato di
ciascuna affermazione, i problemi rimasti in ordine, cinque esiti che
farebbero cadere la teoria.

Quarantaduesimo testo,
[`2026-12-13-da-dove-viene-la-mossa.md`](2026-12-13-da-dove-viene-la-mossa.md).
Formare è riempire un luogo che attende uno schema. La specie del
vuoto decide la mossa. Il debito è il resto della lista dei candidati.

Quarantatreesimo testo,
[`2026-12-13-laltro-come-contesto.md`](2026-12-13-laltro-come-contesto.md).
Il modello dell'interlocutore come contesto separato. Attribuire per
classe è un prestito, cioè un uso a credito. Un prestito smentito
ritira anche le frasi scelte contando su di esso.

Quarantaquattresimo testo,
[`2026-12-13-titolo-e-robustezza.md`](2026-12-13-titolo-e-robustezza.md).
Con derivazioni positive, un insieme di dubbi conta se colpisce tutte
le derivazioni della risposta, e il più piccolo di questi insiemi è la
robustezza. Il controllo non è esponenziale. Il ritiro costa uno e la
verifica la paga l'uso.

Quarantacinquesimo testo,
[`2026-12-13-somiglianze-senza-nome.md`](2026-12-13-somiglianze-senza-nome.md).
Per un caso che nessuno schema prende, ogni episodio conservato offre
un antenato. La somiglianza si misura in bit condivisi e si cerca
dalle voci rare. Riduce la rigidità dei primi tempi e non la chiude.

Quarantaseiesimo testo,
[`2026-12-13-riuscire-senza-avere-ragione.md`](2026-12-13-riuscire-senza-avere-ragione.md).
Una lettura riuscita è una ricerca interrotta, e ha un debito di
ricerca. Cinque segnali che una lettura sbagliata lascia comunque. Le
eccezioni con più cause e le caratteristiche che sono rapporti.

Quarantasettesimo testo,
[`2026-12-13-che-cosa-importa-allaltro.md`](2026-12-13-che-cosa-importa-allaltro.md).
Quanto costa un esito a qualcuno si legge, nel suo contesto, da che
cosa cade con esso e da se si può rimettere. Quando ciò che cade con
un errore contiene ciò che cade con l'altro si decide senza pesi.

Quarantottesimo testo,
[`2026-12-13-dire-e-riempire.md`](2026-12-13-dire-e-riempire.md). Uno
schema letto diventa dicibile quando è ritrovabile a partire da ciò
che dice. Le sorgenti di una forma, e perché si riprendono le parole
dell'altro. Il tono come debito delle forme fuse.

Quarantanovesimo testo,
[`2026-12-13-prova-su-una-storia-nuova.md`](2026-12-13-prova-su-una-storia-nuova.md).
Una storia mai usata, percorsa dall'autore e da un lettore
indipendente. Lo scheletro dei turni coincide, le risposte no. Venti
scelte non determinate contro le quattro viste dall'autore. Un esito
favorevole paga solo i debiti di grado uno.

Cinquantesimo testo,
[`2026-12-13-le-misure-prima-dellesperienza.md`](2026-12-13-le-misure-prima-dellesperienza.md).
La misura è la scelta, a ogni uso, di un punto della lista dei
candidati. Senza esperienza la sceglie la posta. Quanti esiti servono
per impararla, e da dove vengono senza un interlocutore.

Cinquantunesimo testo,
[`2026-12-13-seconda-prova.md`](2026-12-13-seconda-prova.md). Una
storia scritta da chi non conosce la teoria, percorsa da due lettori
indipendenti. Concordano dove c'è una richiesta, divergono dove
l'utente riferisce senza chiedere. Due regole: prima la dominanza poi
la reversibilità, e quando un resoconto obbliga.

Cinquantaduesimo testo,
[`2026-12-13-e-la-stessa-cosa.md`](2026-12-13-e-la-stessa-cosa.md).
Quando due menzioni sono la stessa cosa. Un'identità è un ponte che si
ritira, non una fusione. Servono più bit del logaritmo delle cose a
cui la menzione potrebbe riferirsi. Una contraddizione fra menzioni
legate è prima un dubbio sul legame.

Cinquantatreesimo testo,
[`2026-12-13-il-passo-che-manca.md`](2026-12-13-il-passo-che-manca.md).
Un passo mancante è una premessa rimasta vuota più un fatto rimasto
senza uso. Un anello si trova, due di fila no. La risposta
condizionale, e perché ogni condizionale detto è una richiesta di
lezione.

Cinquantaquattresimo testo,
[`2026-12-13-terza-prova.md`](2026-12-13-terza-prova.md). Una storia
in cui non c'è niente da riparare: capire perché un amico non
risponde. Due lettori concordano nella sostanza su sei turni su sei.
Dove non sa niente del mondo il sistema descritto dice la struttura
del ragionamento dell'altro. Mancano i contesti di chi non c'è e la
lettura degli atti mancati. Tabella delle tre prove.

Cinquantacinquesimo testo,
[`2026-12-13-chi-non-ce.md`](2026-12-13-chi-non-ce.md). Le persone di
cui si parla e che non parlano. Atti riferiti, parole citate e
interpretazioni di chi racconta vanno in tre posti diversi. La misura
di un atto mancato è ciò che la stessa persona fa con gli altri e
faceva prima.

Cinquantaseiesimo testo,
[`2026-12-13-il-controllo-che-mancava.md`](2026-12-13-il-controllo-che-mancava.md).
Le stesse storie lette senza i capitoli danno quasi le stesse
risposte. Le tre prove non misuravano la teoria. La differenza
osservata è una sola e riguarda le dipendenze di un consiglio dato.
Ciò che distingue il sistema descritto non è che cosa risponde a un
turno, ma che cosa gli resta dopo.

Cinquantasettesimo testo,
[`2026-12-13-dove-la-differenza-non-ce.md`](2026-12-13-dove-la-differenza-non-ce.md).
Prova mirata con criteri scritti prima: quattro lettori, due senza i
capitoli, tutti soddisfano i criteri. Ritira il caso del capitolo 56.
Sulla carta si confronta solo la condotta, e lì teoria e modello
prudente coincidono. Ciò in cui differirebbero chiede di costruire.

Cinquantottesimo testo,
[Una teoria a livelli di concretezza](2026-12-13-teoria-a-livelli.md).
Su indicazione di F. ripartiamo dalle abilità manifeste. Fra queste e
le clausole distinguiamo il problema da risolvere, i circuiti, le
operazioni e la rappresentazione. Quando un livello spiega il successivo?
Che cosa resta da spiegare se il sistema sa comporre passi già noti?

Cinquantanovesimo testo,
[Dal ragionamento alla conoscenza prolog-like e ritorno](2026-12-13-dal-ragionamento-alla-kb.md).
Come si forma un passaggio intermedio. Una legge per scegliere una
sequenza di osservazioni, una condizione per escluderne intere famiglie
e una proprietà ricavata dalle regole additive esistenti. Seconda discesa
sulla formazione e il ritiro di corrispondenze fra relazioni.

Sessantesimo testo,
[Quando basta una parte della conoscenza](2026-12-13-quando-basta-una-parte.md).
Un sostegno e un'esclusione richiedono ricerche diverse. Come si può
tralasciare una dipendenza anche in presenza di cicli, quali garanzie
di copertura occorrono e che cosa riaprire se cambia una premessa.

Sessantunesimo testo,
[Come si forma il prossimo passo](2026-12-13-formare-il-prossimo-passo.md).
La capacità di risolvere i problemi successivi impone condizioni al
primo passo. In una famiglia finita si ricavano la strategia e, variando
le risorse, la distinzione fra stati che corrisponde al numero di
alternative. Confronto con i percorsi di indagine, isolamento e piano.

Sessantaduesimo testo,
[Scoprire che cosa contare](2026-12-13-scoprire-che-cosa-contare.md).
Come controllare una misura del lavoro residuo guardando i singoli
passi. Una costruzione ricava dagli esiti quali descrizioni debbano
contare per una sola e da quali attributi si possano riconoscere.

Sessantatreesimo testo,
[Che cosa occorre ricordare per potersi correggere](2026-12-13-ricordare-per-correggersi.md).
Il lavoro di revisione può richiedere più informazione del giudizio
corrente. Nel circuito del contatto si distinguono la validità della
lettura, i fatti che ne dipendono e il credito del modo di imparare.
Una condizione può influire sulla lettura senza essere registrata dalla
via ordinaria che ne attribuisce l'uso.

Sessantaquattresimo testo,
[Scegliere fra due modi di imparare](2026-12-13-scegliere-come-imparare.md).
Usare un metodo in un caso e preferirlo per il futuro sono impegni
diversi. Le rivali compatibili con gli stessi episodi si contano. Il
caso che le separa non basta senza un giudizio indipendente dalla
famiglia in gara. L'invarianza rispetto all'ordine delle esperienze
esclude un modo di imparare senza chiedere esiti. Nelle clausole del
contatto lo stato dipende dall'ordine di arrivo.

Sessantacinquesimo testo,
[La dimensione che mancava](2026-12-13-la-dimensione-che-mancava.md).
Due occasioni uguali nella descrizione con giudizi opposti escludono una
congiunzione di premesse. Le relazioni candidate si generano dai
partecipanti della via fallita e dalle due relazioni primitive, per
anelli. Ciò che si guarda per primo si crede con meno occasioni. La
dimensione si trasferisce come vocabolario, il valore al più come
ordine. Allargare la descrizione svaluta i sostegni che non si possono
rileggere.

Sessantaseiesimo testo, [La fila](2026-12-13-la-fila.md). Una
composizione si annuncia quando le correzioni successive si incatenano.
Due forme, la catena e la fila, vengono dalle operazioni e dal rientro.
La fila si ricava sovrapponendo una correzione a sé stessa. I suoi pezzi
si fissano con un caso ciascuno. L'estensione senza limite non si
esclude mai e si sceglie per economia. Si trasferisce la forma e non la
guardia.

Sessantasettesimo testo, [Lo stato fermo](2026-12-14-lo-stato-fermo.md).
Nato da un dialogo con F. La risposta è lo stato fermo dell'ingresso
sotto la conoscenza, e include ciò che è rimasto aperto e ciò che è
rimasto doppio. Tre condizioni perché i due sistemi coincidano. Lo stato
fermo esiste sempre, contiene le proprie alternative, costa poco. Le
prime due si leggono su un turno.

Sessantottesimo testo, [Due nomi, una risposta](2026-12-14-due-nomi-una-risposta.md).
Il lettore trova le parole di entrambi i nomi anche quando si chiede la
funzione di un solo oggetto. Nel passaggio ai temi perde il rapporto fra
i nomi. Il piano si ferma al primo testo prioritario. Il contabile della
fonte può fermarsi ancora prima. Un secondo caso mostra come un
controesempio richiesto possa riaprire una lettura sospesa.

Sessantanovesimo testo, [Quale fatto risponde?](2026-12-14-quale-fatto-risponde.md).
La stessa regola ammette l'attività del cuore e la composizione
dell'estintore. La frase di origine conserva un indizio sullo scopo
e una limitazione che il fatto ha perso. La domanda sulla fonte può
rinviare alla voce di un altro oggetto nominato nello stesso turno.

Settantesimo testo, [Dove si perde lo gnomone?](2026-12-14-dove-si-perde-lo-gnomone.md).
Il banco sulla meridiana accetta anche una sola delle due parti.
La quantità di testo rimasto fuori dalla prova può segnalare
un'omissione. Due finali della stessa lunghezza mostrano che serve
ancora ricavare quale parte della risposta meriti una seconda lettura.

Il [bilancio delle sei fasi](2026-12-14-bilancio-e-roadmap.md)
e la [nota sulla ricerca profonda](2026-12-14-ricerca-profonda.md)
inquadrano la proposta di F. per la fase 2.

Settantunesimo testo, [Il confine mobile](2026-12-14-il-confine-mobile.md).
Una cella può essere già collegata alla prova e ancora priva di una
definizione. Su *sump pump* si ricavano cinque proposte da due ricevute.
La scelta è l'uscita della ricerca sulla lista ordinata dei passi.
Il testo distingue anche
le ragioni della potatura ricorsiva da ciò che si può apprendere
campionando le mosse osservabili degli LLM.

Settantaduesimo testo, [Il generatore delle mosse sulla IR borderless](2026-12-14-il-generatore-delle-mosse.md).
Una variabile può servire a due compiti diversi. Separarne gli usi e
collegarli attraverso un frammento di prova permette alla ricerca
di formare una relazione che prima le mancava. Gli argomenti sono
i legami che attraversano il confine del frammento. Il §VII delimita
la garanzia di enumerazione.

Settantatreesimo testo, [La contromossa dell'ignoto](2026-12-14-la-contromossa-dell-ignoto.md).
Aprendo un posto nella prova si trovano espressioni che distinguono
quattro generalizzazioni di *and*. Una di esse, *as well as*, richiede
di separare l'inizio dalla fine del connettivo. Il conto delle prove
necessarie dipende da che cosa si vuole stabilire e da chi è in grado
di giudicare le varianti.

Settantaquattresimo testo, [Quale legame verificare per primo?](2026-12-14-quale-legame-verificare.md)
Per sapere se il danno è fra gli effetti dell'erosione può convenire
verificare prima come si lega l'eutrofizzazione. Il §III ricava due
strategie ottime e mostra come cambia il primo passo se una fonte
necessaria più avanti diventa inaccessibile. Il §V prova a generare
anche un gruppo che il primo conto aveva ricevuto già formato.

Settantacinquesimo testo, [Dove finisce il gruppo?](2026-12-14-dove-finisce-il-gruppo.md)
Il gruppo *a gnomon* finisce a 76 e la ricerca di *which* chiede 77.
Servono due estremi. Il §I trova 19 punti di disaccordo fra parola e
token senza ricevere la divisione in gruppi. Il §V ricava quando due
usi dello stesso estremo vanno separati. Il §VI riusa la separazione
su *50perc*, dove non c'è punteggiatura.

Settantaseiesimo testo, [Di chi è l'ultima parola?](2026-12-14-di-chi-e-l-ultima-parola.md)
*Warm, shallow, clear, sunny, and agitated water* e *fish, mollusks,
worms, …* hanno la stessa forma. Per le classi dichiarate non si
distinguono. Fra due regolarità contate sul testo, quella del plurale
decide due elenchi su cinque. L'altra sostiene senza escludere.
*Warm* resta doppio. Le eccezioni alla regola del plurale indicano
tre sequenze formate male.

Settantasettesimo testo, [Altri rispetto a chi?](2026-12-14-altri-rispetto-a-chi.md)
*Other N* presuppone che il termine di confronto sia un `N`. Nei 31
testi la parola compare 38 volte, 12 dopo un elenco. Oggi è scartata
e le appartenenze presupposte non vengono imparate. Il conto confronta una condotta
larga e una stretta. Sui coralli nessuna delle due è sicura e solo
un'esclusione chiude la lettura.

Settantottesimo testo, [Quando la ricerca impara a cercare](2026-12-14-quando-la-ricerca-impara.md).
La stessa ricerca può aprire un posto nella lettura, nella prova
di una conclusione e nella prova che ha scelto una consultazione.
Il terzo uso permette di ricavare una regola per scegliere le
esperienze successive. Due consultazioni separano entrambe tre
ipotesi in due più una. Una sola lascia insieme le due ipotesi che
autorizzano la stessa risposta. L'[appendice](2026-12-14-conti-del-78.md)
riporta i conti, le sconfitte su altre fonti e il limite delle
vie già presenti nella KB.

Settantanovesimo testo, [Il motore della volontà interiore](2026-12-14-il-motore-della-volonta-interiore.md).
Una rettifica può mettere in dubbio un consiglio senza che nessuno
ripeta la domanda. A parità di informazioni mancanti, se il piano è
stato ritirato cambia la ragione per cercarle. Il capitolo distingue
lo scopo di sapere, la scelta della fonte e l'atto di chiedere.

Ottantesimo testo, [Come avanza la frontiera della IR](2026-12-15-come-avanza-la-frontiera.md).
Un turno sull'acciaio permette di rileggere una frase su Einstein.
Che cosa si è formato fra i due tentativi? Dai dialoghi d'archivio
alla costruzione del 72, il capitolo segue ciò che una mossa mette
a disposizione della successiva. Propone di valutare il vantaggio
anche dopo un'occasione di apprendimento tenuta fuori dalla formazione.

Ottantunesimo testo, [Che cosa salvare di un tentativo fallito](2026-12-15-che-cosa-salvare-di-un-tentativo.md).
Un ramo arriva a un dato, un altro si ferma prima di poterlo usare.
Riunendoli si risolvono sei casi e si introducono due errori.
Da dove può venire il controllo che li separa? Il capitolo ricava
anche quali prove ricordare quando una fonte può essere ritirata.
L'[appendice](2026-12-15-conti-del-81.md) distingue il conto sulle
regole scritte dai seguiti costruiti sulla carta.

Accanto ai capitoli, gli [appunti sul campionamento degli LLM](2026-12-14-appunti-campionamento-funzione-di-valutazione.md)
per ricavare una funzione di valutazione. Conservati su richiesta di
F., non verificati.

---

## 0. Conclusioni di alto livello, e un'autocritica

*(scritto dopo la domanda di F. a metà sessione: «ti vedo lavorare nel
particolare cercando di sbloccare abilità del primo livello: siamo certi di
stare facendo la cosa giusta?»)*

**No, non del tutto — e la deriva va detta.** Avevo scritto il paradigma (§1) e
poi ho scelto come primo circuito il primo esempio fallito del piano sintetico
(«and of Italy?»). È esattamente il movimento da cui F. aveva messo in guardia:
partire da un'abilità mancante. Il circuito è servito da **sonda**, ma al terzo
passo stavo scrivendo quaranta righe di predicati `resume_guess_*` per far
*proporre* a parrot0 la lettura di **un** fenomeno: un'autocorrezione cablata
sull'istanza, cioè il contrario di ciò che il §1 afferma. L'ho tolta (§3.5).

**Che cosa regge, di ciò che è stato fatto, al livello giusto:**

1. *Un reperto strutturale, non un'abilità* (§3.1). Nella KB viva la memoria
   della sessione era **spenta**: costruita a gen506h, provata dove l'orologio
   parte da zero, morta dove parrot0 vive. Nessuna suite lo vedeva.
2. *Uno strato, non un'abilità* (§3.4). La porta dopo il dispatch
   (`turn_continuation/2`) è la stazione «riporre lo stesso bisogno» del ciclo:
   tre piani la chiedevano con tre nomi.
3. *La ripresa* (§3.2) **è** un'abilità di primo livello. Vale come prova che
   una capacità nuova si compone da abilità costruttive esistenti senza C, e
   come ciò che ha fatto trovare (1). Non di più.

**Le conclusioni, in ordine di importanza:**

**A. Il progetto non manca di capacità: manca di chiusura.** Il corpus ha già
quasi ogni stazione del ciclo di automiglioramento; ciò che manca è che il
ciclo lo percorra parrot0 e non chi lo addestra (§1.3).

**B. Il difetto dominante è «costruito, verificato altrove, spento dal vivo».**
In una sola sessione, seguendo un solo turno, ne sono usciti tre casi: la
memoria di sessione (un orologio), la diagnosi dell'arresto che parla a
`/debug` e non all'interlocutore, un `if` nel C che vieta ogni seguito dopo un
muro. Il corpus li chiama «organi spenti» e ne elenca decine *per ammissione
dei piani stessi*. Finché questo è vero, **aggiungere abilità ha rendimento
basso**: si aggiungono organi a un corpo in cui gli organi non sono collegati.

**C. Ne segue che il lavoro giusto non è una lista di abilità, è un censimento
di vitalità.** Per ogni stazione del ciclo: *è viva nella KB viva?* Chi la
produce, chi la consuma, si accende in una chat reale? È un lavoro di
rilevatori (specie + rilevatore, `fenomenologia-dei-difetti`), non di circuiti,
ed è misurabile dall'interno — che è ciò che lo rende un passo verso
l'autonomia e non un'altra campagna.

**D. Il meccanismo generale dell'autocorrezione non è ancora scritto, e non va
scritto per fenomeno.** La forma generale è: *una forma di turno che fallisce
per un solo pezzo, in una classe insegnabile, è una proposta di lezione*
(`lesson_near_miss/2` è il seme che esiste). Vale per ogni forma della KB, e
ognuna delle 1466 `turn_form` ne diventa sorgente. Scriverlo per le riprese
sarebbe stato il mantra #22 al contrario: un caso senza il circuito.

**E. La latenza è un vincolo del paradigma, non un dettaglio.** Il ciclo si
paga in letture annidate (riporre = rileggere). Con un turno base a ~0,7–1 s e
un boot a 18 s (§3.3), ogni stazione interiorizzata costa un secondo
all'interlocutore. Il paradigma scala solo se il turno base scende: quel
lavoro (`np_closer`, `answer_frame`, tre viste al boot) è una precondizione,
non manutenzione.

**F. Che cosa non so.** Se il grado di autonomia (§1.5) salga davvero quando si
riaccendono le stazioni: è una tesi, non una misura. Si falsifica con una sola
prova: una conversazione reale condotta da un modello locale (`llm-challenge`),
contando per ogni arresto quante stazioni compie parrot0 da solo, prima e dopo.
Se riaccendere stazioni non muove quel numero, questa interpretazione è
sbagliata e va corretta, non difesa.

**La proposta d'ordine che ne esce** (sostituisce l'elenco per abilità):

| passo | che cos'è | perché prima |
|---|---|---|
| 1 | censimento di vitalità delle stazioni del ciclo nella KB viva | dice dove il corpo è scollegato; rende onesto tutto il resto |
| 2 | il turno base sotto i 300 ms, il boot sotto 1 s | senza, ogni stazione costa un secondo |
| 3 | l'arresto parla all'interlocutore (la diagnosi di `/debug turn` come mossa) | è già calcolata: va solo girata |
| 4 | la proposta di lezione dal quasi-riuscito, **generale sulle forme** | è l'autocorrezione, una volta sola |
| 5 | la misura del grado su conversazioni reali | falsifica o conferma A–D |

---

## 1. L'interpretazione

### 1.1 Da dove viene

Sono stati letti per intero i 94 documenti di `docs/plans/` (4,2 MB, tredici
filoni), `MANTRA.md`, `PRINCIPLES.md`, `docs/autocorrezione.md`. Tredici
rapporti di studio, uno per filone, hanno estratto framework, leggi, correzioni
di F. e meccanismi — non i limiti. Ciò che segue è la riduzione di quei rapporti
a **una** lettura; ogni affermazione porta la fonte nel §5.

Il reperto che decide la lettura è questo: **tredici filoni scritti in mesi
diversi, con nomi diversi, arrivano alle stesse sei frasi.**

| la frase | dove ricompare (nomi diversi dello stesso oggetto) |
|---|---|
| **La lacuna è un arresto dell'inferenza, non un'assenza nella KB** | `information_need/4` (autocrescita), ruolo `missing` di un frame (multi-hop), `Gap` del kernel tipizzato (coding-agent), `turn_gap_kind → turn_gap_remedy` (llm-challenge), residuo della lettura (frontier D14), «forma ≠ risposta» (universal-comprehension) — **sette tassonomie, mai unificate** |
| **Prima della capacità, l'oggetto condiviso** | D33/D35/D37, il cassetto senza maniglia, «una IR, N consumatori», la porta del «chi», «la lettura del turno che nessuno fa», mantra #23 |
| **Leggere non è credere; lo stato è una vista** | fase pura di lettura, letture versionate, tabellone delle questioni, ritenzione per ragioni, `issue_state` |
| **Si aggiunge uno strato, non si cancella e non si isola** | dimenticare è uno strato, mondi come contesti, mantra #25, sostegni (`read_support`), provenienze |
| **La condotta è conoscenza: nominabile, insegnabile, ritirabile** | mantra #16/#17/#21, `faculty_yield`, `move_policy`, la mossa come conseguenza inferita, carattere come contenuto di due mondi |
| **La crescita si misura sullo strumento, non sulla risposta** | catena di insegnabilità e «vitalità», radice/circolo/riga a mano, «una risposta in più o uno strumento in più?», M moltiplica e W somma |

Sei frasi dette tredici volte non sono un backlog: sono **un solo ciclo visto
da sei lati**.

### 1.2 Il ciclo unico

Ogni atto cognitivo di parrot0 — leggere un turno, rispondere, ricevere una
lezione, leggere una pagina, correggersi — è lo stesso movimento:

```
   attesa ──► assimilazione ──► esito = prova  ⊕  residuo tipato
     ▲         (leggere con                         │
     │          ciò che si ha)                      ▼
 consolidamento ◄── riequilibrio ◄── accomodamento ◄── mossa
 (strato, sostegno,   (si ripone lo    (candidato in     (inferita dallo stato:
  promozione o         STESSO bisogno;  uno strato,       rispondere, qualificare,
  ritiro)              transfer,        con sostegno)     chiedere, leggere, rimandare)
                       contrasto)
```

È il ciclo costruttivista nella sua forma operazionale, senza nessun richiamo a
vita o coscienza: **assimilare** è leggere l'ingresso con gli schemi che si
possiedono; il **residuo** — ciò che la lettura non spiega — è lo squilibrio;
**accomodare** è modificare lo schema (una forma, una distinzione, un ponte, una
condotta); **riequilibrare** è riporre lo stesso bisogno e vedere che ora si
chiude. Il turno è l'oracolo di se stesso (`autocorrezione.md` §13: la verifica
è il ripasso del turno).

I livelli della scala già scritta (L0–L5 × A0–A3, `train-the-learning-process`)
non sono abilità diverse: sono **lo stesso ciclo applicato a oggetti diversi** —
un fatto (L0), una classe (L1), un'occorrenza (L2), l'uso ordinario (L3), una
condotta (L4), una struttura o un mondo (L5), e infine il modo stesso di
imparare (A3). «Comprensione, metacomprensione e autocrescita sono lo stesso
ciclo» è scritto in `apprendimento-assistito.md:598-615`; qui diventa il
principio d'ordine.

### 1.3 Che cosa manca all'autonomia: il ciclo c'è, ma lo chiude qualcun altro

Il rapporto sul processo di apprendimento contiene la frase più importante di
tutto lo studio, detta quasi di passaggio: *il ciclo completo R1–R8 è eseguito
dall'agente esterno, non da parrot0*. Chi diagnostica la specie del difetto,
sceglie il rimedio, formula la lezione, ripone il turno, fa l'ablazione, salva —
è il supervisore (F., o l'agente che lavora nel repository).

parrot0 **possiede già quasi ogni stazione** del ciclo:

| stazione | esiste | a chi è rivolta oggi |
|---|---|---|
| specie della lacuna | `turn_gap_kind/2`, `gap-kinds.p0` | a `/debug turn` |
| rimedio per specie | `turn_gap_remedy/2`, `arrests.p0` | a `/debug turn` |
| «semi che puoi piantare» | `debug.p0` | al supervisore, in italiano |
| prova a secco di una lettura | `p0_try_reading` | al lettore delle lezioni |
| rilettura | `reread(…)`, radice dal gen511 | alle forme insegnate |
| domanda in coda, sì/no, ritiro | `bridges.p0` | **all'interlocutore** — l'unico ciclo chiuso da parrot0 |
| questione aperta che sopravvive | `issues.p0` | al dispatch |

La diagnosi è calcolata e **parla al supervisore**; all'interlocutore arriva
«I don't understand that yet.». La distanza da un interlocutore autonomo non è
(solo) capacità mancante: è **la direzione in cui il ciclo è cablato**.

Da qui l'interpretazione, in una riga:

> **Autonomia cognitiva = interiorizzazione del supervisore.** Ogni passo che
> oggi compie chi addestra parrot0 deve diventare una mossa che parrot0 inferisce
> dal proprio stato, scritta in KB, insegnabile e ritirabile come ogni altra
> condotta. La KB viva non si costruisce aggiungendo conoscenza: si costruisce
> **chiudendo cicli** — e ogni struttura che entra deve dichiarare la sua
> stazione nel ciclo.

È la forma «sociale» del costruttivismo: ciò che prima accade *fra* maestro e
discente accade poi *dentro* il discente. È anche esattamente ciò che
`autocorrezione.md` §13 chiama «l'autocorrezione fatta in due», portato alla
sua conseguenza.

### 1.4 I tre pilastri, come li legge questo ciclo

**Memoria profonda — è ciò che rende il ciclo ripetibile.** Non un archivio:
ogni cosa ricordata conserva *contenuto, atto, contesto e derivazione*
(`lettura-della-prosa`, M1–M3), ha un indirizzo, e resta finché una **ragione**
la cita (`retention_reason/1`). Tre scale dello stesso patrimonio: la sessione
(«la sessione è il prompt», `discourse.p0` §6), la conoscenza conservata con i
suoi sostegni, la fonte esterna rileggibile. Il ciclo ne ha bisogno in due
punti: per *riporre lo stesso bisogno* (serve che la domanda sia rimasta un
oggetto) e per *ritirare un sostegno invece di una conclusione*.

**Abilità essenziali costruttiviste — sono poche, e sono quelle che il ciclo
usa su se stesso.** Dai rapporti, l'insieme minimo convergente:

1. *leggere in una rappresentazione comune dichiarando copertura e residuo*;
2. *chiamare e ispezionare* la conoscenza come dato (`apply/2`, `kb_clause/4`);
3. *ridire e rileggere* (`reread`: il rientro nella stessa pipeline — è ciò
   che `thinking.md` chiama pensiero);
4. *depositare ciò che si è visto* (i sensori riflessivi: `paradox_event`,
   `turn_outcome`, `inference_incomplete`);
5. *scrivere in uno strato con un sostegno* e ritirarlo;
6. *tenere aperta una questione* e riconoscere la mossa che la chiude.

Tutto il resto si **costruisce** da queste: una forma di turno è (1)+(3); una
lezione è (1)+(5); l'autocorrezione è (4)+(3)+(5); la ripresa di una domanda è
(6)+(3). Il test costruttivista di una capacità nuova: *di quali di queste sei è
fatta?* Se la risposta è «di nessuna, è un lettore nuovo», è un'esplorazione con
scadenza (mantra #24).

**Pattern comportamentali dinamici e addestrabili — sono le mosse del ciclo,
scelte dallo stato.** Una condotta non è un piano con un ingresso: è la
conseguenza di stato + obiettivo + ipotesi aperte (`train-the-smart-agent`).
Addestrabile significa tre cose insieme: ha un nome pronunciabile, una lezione
la cambia dal turno dopo, la ritrattazione la riporta indietro.

### 1.5 La misura che ne discende

Se l'autonomia è interiorizzazione del ciclo, la misura non è il wall-rate né
il punteggio di un giudice: è **quante stazioni del ciclo compie parrot0 da
solo su un arresto reale**.

| grado | che cosa fa parrot0, sull'arresto di un turno |
|---|---|
| 0 | muro generico |
| 1 | nomina la specie giusta dell'arresto |
| 2 | consegna il rimedio: la domanda, o la frase che lo insegnerebbe |
| 3 | alla risposta dell'interlocutore, installa e **ripone da solo** il turno |
| 4 | trasferisce: il gemello mai visto ora passa |
| 5 | ritira quando la lezione viene smentita, e sa dire perché non lo sa più |
| 6 | trova il rimedio senza interlocutore (legge, inferisce) e lo tiene in quarantena |

È la «scala di giudizio» di `train-the-smart-agent` applicata non alla scena ma
al ciclo. Non sostituisce le misure esistenti: dice **quale colonna guardare**.

---

## 2. Che cosa ne discende per il lavoro

1. **Non si aggiunge una capacità senza la sua stazione.** Per ogni struttura
   nuova: chi la produce, chi la consuma, con quale frase si insegna, come si
   ritira, quale arresto la segnala quando manca. Una struttura con una di
   queste caselle vuota è un *organo spento* (`universal-code-comprehension`).
2. **Prima di costruire, si cerca l'organo spento.** Lo studio ne ha contati
   decine: predicati progettati senza consumatore, e — peggio — consumatori
   scritti e scollegati. Il §3.1 è il primo caso trovato in questa sessione, ed
   è istruttivo perché era invisibile a tutta la suite.
3. **L'ordine è quello del ciclo, non quello delle capacità.** Prima la
   memoria che rende riponibile un bisogno (§3.1, §3.2), poi l'arresto che
   parla all'interlocutore (§4.1), poi il ripasso automatico (§4.2), poi la
   quarantena e il ritiro. La generazione aperta resta per ultima, come nel
   piano sintetico: comporre bene prima di aver letto produce errori convincenti.
4. **Ogni circuito si chiude in KB, e il C perde o resta fermo.** Il C riceve
   solo correzioni di meccanica (un orologio, uno scope).

---

## 3. Il lavoro fatto

### 3.1 Un organo spento: la memoria della sessione non esisteva nella KB viva

**Sintomo di partenza.** «what is the capital of France?» → «Paris.» →
«and of Italy?» → «I don't understand that yet.» (il primo esempio del piano
sintetico, riprodotto a `212fd900`).

**Che cosa si è trovato seguendo `/debug` e non il sintomo.** `discourse.p0` §6
(«la sessione è il prompt», gen506h) archivia ogni turno finito sotto lo scope
`turn_N` perché una regola possa quantificare su due turni. Nella KB viva non
funzionava **niente** di quello strato, per tre difetti di meccanica:

| difetto | effetto | cura |
|---|---|---|
| lo scope prendeva il nome da `b->turns`, la KB legge `turn_counter` = `turns + turn_base` (l'orologio portato da `clock_top/1`, ~150 nella KB viva) | `previous_turn` → `turn_151`, l'archivio scriveva `turn_1`; la recenza vedeva ogni turno vecchio di 150 e lo faceva scadere subito | lo scope usa lo stesso numero che la KB legge |
| `turn_outcome`, `turn_topic`, `turn_module`, `turn_register` erano archiviati e poi ritirati per intero (`kb_retract_pred`) | «il turno prima era una domanda risolta?» non aveva dove leggersi | si azzera ciò che non è un turno archiviato (`turn_fact_reset`) |
| un turno annidato (`reread`, una clausola ridetta) faceva avanzare l'orologio e archiviava il turno esterno **a metà** | dopo una rilettura `previous_turn` puntava a un mezzo turno con l'input del turno prima | orologio e archivio sono del turno detto dall'interlocutore (`respond_depth <= 1`) |

È la forma ricorrente D33/D35/D37 — *due percorsi che devono accordarsi e non
condividono l'oggetto su cui accordarsi* — e l'oggetto qui era **un numero**.
Era verde dove l'orologio parte da zero (i banchi), spento dove parrot0 vive.
Bilancio C: +36 righe circa in `src/brain/99-registry.c`, tutte meccanica di
scope; nessuna parola, nessuna condotta.

**Misura (sonda via test-engine, KB viva).** Prima: `turn_input`,
`turn_reply`, `turn_outcome`, `turn_module` solo su `current_turn`. Dopo:
presenti anche sotto lo scope del turno precedente, e `previous_turn` punta a
quello scope.

### 3.2 La ripresa: una domanda risolta resta un oggetto (KB pura)

**Il principio.** Un frammento («and of Italy?») porta un referente e nessun
predicato; il predicato sta nella domanda del turno prima. Non serve un lettore
nuovo: si **ridice** quella domanda col referente nuovo e la si **rilegge** come
turno intero. Abilità costruttive usate: (6) la questione che resta + (3) il
rientro. Risponde chiunque avrebbe risposto alla domanda piena, o un muro onesto.

**Dove.** `kb/core/discourse.p0` §9 — una forma di turno (`question_resumed`),
due atti già esistenti (`op(match, …)` poi `reread({result})`), una vista
(`resumed_question/2`). **Zero righe di C.**

**Che cosa è insegnabile parlando:** quali parole aprono una ripresa
(`elliptic_opener_cue/1`), quali esiti lasciano una domanda riprendibile
(`resumable_outcome/1`), quali parole del frammento non sono il referente
(`stopword/1`).

**Tre correzioni fatte strada facendo, ognuna un caso della regola «prima
l'oggetto condiviso»:**

1. *Una ripresa non si poteva riprendere* («and of Italy?» → «what about
   germany?»): il turno prima era un frammento. Ora la ripresa annota la domanda
   intera che ha ridetto (`turn_question_at/2`) e `turn_asked/2` la restituisce.
2. *Il vecchio referente non si trovava.* La prima versione lo cercava nella
   storia del discorso (`entity_mentioned/2`), che raccoglie i candidati **per
   maiuscola**: «Paris» in «where is Paris?» non c'era, «germany» minuscolo
   nemmeno. Ora si legge dalla **IR del turno di prima** conservata sotto il suo
   scope: l'ultimo nodo token della domanda (`resume_old/2`). Lettore e ripresa
   si accordano sul nodo, non su una lista parallela.
3. *La forma tardiva non arrivava.* «what about germany?» era preso dalle
   facoltà di contenuto prima delle forme tardive; la forma è precoce e resta
   onesta perché rivendica solo se la rilettura tiene.

**Misura in chat (KB viva, 15 novembre):**

| scambio | prima (`212fd900`) | dopo |
|---|---|---|
| capital of France? → «and of Italy?» | muro | **Rome.** |
| … → «what about germany?» → «and japan?» (riprese di riprese) | muro | **Berlin.** · **Tokyo.** |
| who wrote Hamlet? → «and Macbeth?» | muro | **William shakespeare.** |
| where is Paris? → «and Rome?» → «and tokyo?» | muro | **Italy and lazio.** · **Japan.** |
| how many legs does a spider have? → «and a dog?» | — | **A dog has 4 legs.** |
| is a whale warm-blooded? → «and a snake?» (percorso preesistente) | ok | ok, invariato |
| «and then what happened?», «and you?» | — | non rubati |
| «and what is the capital of Spain?» (domanda piena con «and») | Madrid. | Madrid. |

**La prova causale (insegna → usa → trasferisci → ritira), detta in chat:**

```
> what of Italy?                                   I don't understand that yet.
> "what of" is a follow up opener                  Learned: "what of" is a follow up opener.
> what is the capital of France?                   Paris.
> what of Italy?                                   Rome.
> what of japan?                                   Tokyo.          ← mai visto
> forget that "what of" is a follow up opener      I no longer treat «"what of"» as a follow up opener.
> what is the capital of France?                   Paris.
> what of Italy?                                   I don't understand that yet.
```

La maniglia pronunciabile è `class_surface(elliptic_opener_cue, follow up
opener)`; il cricchetto è `tests/p0t/conversation/question_resumed.p0t`
(quattro test, con la crescita a runtime e il suo ritiro).

**Non regressione, puntuale.** I tre banchi che già esercitavano riprese
ellittiche per altre vie passano invariati: `mix_place_containment` 7,
`mix_property_inheritance` 11, `mix_household_safety` 9.

**Limiti dichiarati (aperti, non finti):** referente di più parole; domanda di
prima con due referenti (va *chiesto* quale, non indovinato); ripresa della
relazione («and the population?»); ripresa a distanza di più turni; il
frammento nudo («Italy?»), che ha già il suo arresto tipato
(`frame_residue(_, missing_relation)`, `arrests.p0`) ed è il punto in cui
ripresa e autocorrezione si toccano. Vedi §4.

### 3.2-bis La ripresa a distanza: l'ultima domanda risolta, non il turno prima

Fra la domanda e la sua ripresa può stare altro (un grazie, una lezione, un
turno non capito). La sorgente è l'ultima **domanda** che ha avuto risposta: la
annota un contabile dopo la risposta (`question_settled_at/1`), l'unico momento
in cui forza del turno ed esito sono entrambi noti; il suo turno resta in
memoria *per questa ragione* (`retention_reason(resumable_question)`: una
ragione di ritenzione è una riga, `discourse.p0` §6bis). KB pura.

```
> what is the capital of France?   Paris.
> thanks                           You're welcome!
> what of Spain?                   Madrid.
```

### 3.4 Il seguito del turno: parrot0 ripone da solo ciò su cui si era fermato

**È il primo passo del supervisore portato dentro** (§1.3, grado 3 della scala
§1.5). Fino a oggi: un turno si arresta, chi addestra dice la lezione, e poi
*chi addestra* ripone la domanda per vedere se ora si legge. Adesso:

```
> what is the capital of France?        Paris.
> what of Italy?                        I don't understand that yet.
> "what of" is a follow up opener       Learned: "what of" is a follow up opener.
                                        So, back to what you asked: Rome.
```

**Come è fatto.** *Una porta in C, la condotta in KB.* Dopo la risposta, al
livello esterno, `turn_done` chiede alla KB `turn_continuation(current_turn,
Frase)`; se c'è una frase se la ridice come turno annidato e ne tiene l'esito
**solo se regge** (lo stesso criterio di `reread`); la composizione passa da
`response_template(turn_continued, …)`. Tutto ciò che decide sta in
`discourse.p0` §10:

| che cosa | dove | si cambia parlando? |
|---|---|---|
| quali esiti sono un arresto | `unsatisfying_outcome/2` (già in `meta.p0`) | sì, è una classe di fatti |
| che cosa conta come «ha insegnato» | `turn_taught/1` — il turno ha scritto conoscenza nuova (`kb_turn_act/4`) | regola KB |
| come si dice il seguito | `response_template(turn_continued, …)`, en/it | sì (`a reply for`) |

**Perché la porta è una sola e generale.** `initiative.md` conta nove siti che
reimplementano l'iniziativa perché *manca lo strato dopo il dispatch*;
`continue-as-resumption.md` chiede la mossa che riprende l'incompiuto;
`thinking.md` chiama pensiero il rientro nella stessa pipeline. Sono tre nomi
dello stesso posto: «dopo aver risposto, c'è altro da fare in questo turno?».
`turn_continuation/2` è quel posto; oggi ha una clausola (riporre dopo una
lezione), domani onorare un'offerta o proseguire un'impresa sono righe.

**Bilancio C.** +40 righe in `turn_done` (`src/brain/99-registry.c`): una
domanda alla KB, un turno annidato, un template. Nessuna parola, nessuna
condizione di condotta.

**Limiti dichiarati.** Il seguito ripone solo il turno immediatamente
precedente; non distingue ancora una lezione pertinente da una che non c'entra
(ripone comunque, e tace se non regge: costa un turno annidato); la risposta
composta deve stare in un termine (512 byte) o resta solo la prima parte.

### 3.3 Reperto di misura: il boot costa 18–21 s, a HEAD

Non è un effetto di questa sessione (misurato su una copia pulita di
`212fd900`: 17,5 s), ed è il motivo per cui `make test-engine` fallisce
(«no socket after 15s») e `make soft-test` non parte. `PARROT0_BOOT_TRACE=1`
dice dove va il tempo, tutto nel congelamento delle viste:

| sito | costo | nota |
|---|---|---|
| `view_pair` | 10,6 s, 323 chiamate | l'enumerazione a coppie delle viste binarie |
| `finite_reading_verb_form` | 5,3 s, ricostruita ≥ 5 volte | si sporca a ogni vista da cui dipende: ordine di congelamento |
| `self_trait_key` | 5,2 s, **incompleta** | esaurisce il budget di 500 000 passi: la vista non si congela mai (L5, imprint) |

Non curato in questa sessione (nota in memoria del 2 ottobre: F. aveva chiesto
di non inseguire la lentezza del boot attribuendola al risparmio energetico).
Lo si registra perché due dei tre siti non dipendono dalla macchina: una vista
che finisce il budget e una vista ricostruita cinque volte sono difetti con un
nome. Finché resta, la verifica si fa a motore già avviato.

---

### 3.5 Un circuito tolto: «intendevi questo?» scritto per un fenomeno solo

Provato e **rimosso** nella stessa sessione. Davanti a un apri-ripresa
sconosciuto («what of Italy?») parrot0 formulava l'ipotesi e la chiedeva
(«Did you mean: what is the capital of italy?»); il «yes» avrebbe installato
l'apri-ripresa. La domanda usciva giusta. Tolto per tre ragioni: (1) era
un'autocorrezione cablata su un fenomeno — quaranta righe `resume_guess_*` —
mentre la forma generale è una sola per tutte le forme (§0, D); (2) il «yes»
veniva preso dallo strato dell'iniziativa: per tenerlo serviva una questione
sul tabellone, cioè altra macchina per un caso; (3) aveva rivelato che il mio
primo criterio di «ha insegnato» era falso (ogni annotazione di servizio
contava come lezione, e dopo un muro *qualunque* turno riponeva la domanda) —
quello è corretto e resta (`turn_taught/1` esclude `turn_scratch/1`).

Resta come reperto utile: **un `if` nel C** (`last_module != "fallback"`,
`turn_done`) vieta a `turn_reply_follows/2` di aggiungere qualunque cosa dopo
un muro. È una condotta compilata (mantra #17) ed è il motivo per cui nessuna
regola KB può oggi far dire a un muro «intendevi…?». Non l'ho toccato: va
spostato in KB insieme al meccanismo generale, non prima.

---

## 4. Ciò che resta

L'ordine è quello del §0 (tabella in fondo). Qui solo i residui *di questa
sessione*, perché non si perdano:

- **Tempo.** La ripresa sulle capitali costa ~1,08 s contro il tetto di 1 s
  del banco (7 righe rosse di solo tempo in `question_resumed.p0t`, 14 asserti
  di contenuto verdi). Il profilo dice che è il turno base letto due volte
  (`np_closer` 364 ms, `answer_frame` 361 ms a profilo acceso), non il
  circuito. Non ho alzato il tetto.
- **Banchi con numeri di turno assoluti.** `retention.p0t` e
  `dialogue_board.p0t` scrivono `turn_2`, `bookmark(nota, 1)`: valevano quando
  l'orologio partiva da zero. Erano già rossi a `212fd900` (retention 16/10)
  per il difetto del §3.1; con la cura l'archivio è coerente con l'orologio
  (~150 nella KB viva) e i numeri assoluti del banco no (13/13). È debito del
  banco, da riscrivere relativo a `turn_counter`; annotato in `TEST_TODO.md`.
- **Limiti della ripresa**, elencati al §3.2. Non li inseguo: sono casi.
- **La suite intera non è stata lanciata** (politica di F.); `make soft-test`
  non parte per il boot (§3.3).

---

## 5. Metodo e fonti

**Come si è lavorato.** Lettura integrale del corpus per filoni (13 rapporti);
poi un solo circuito, scelto perché è la stazione «riporre lo stesso bisogno»
del ciclo; diagnosi con `/debug trace`, `/debug turn` e sonde `!mcp kb.match`
nel test-engine prima di ogni modifica; cura in KB; verifica in chat sulla KB
viva. La suite intera non è stata lanciata (politica dei test di F.).

**Fonti delle frasi del §1** (file in `docs/plans/` salvo diversa indicazione):
arresto e autocorrezione preliminare — `docs/autocorrezione.md` §0, §13,
`autocrescita.md` §0a; oggetto condiviso — `frontier-kb-natural-dialogue.md`
(D33–D37), `apprendimento-assistito.md:690-770`; leggere ≠ credere, residuo —
`frontier-kb-natural-dialogue.md:3875-4010`; strato — `l3-upgrade.md:2069-2104`,
`one-kb.md`; condotta — `MANTRA.md` #16–#21, `train-the-smart-agent.md:44-51`;
strumento vs risposta — `quadro-preliminare-kb-viva.md:800-801`,
`radici-insegnabilita.md`; ciclo eseguito dall'agente esterno —
`train-the-learning-process.md` (R1–R8); stesso ciclo a più livelli —
`apprendimento-assistito.md:598-615`; scala L×A —
`train-the-learning-process.md:2508-2532`; tre modalità di memoria —
`integrazione-cognitiva-operativa.md:217-246`.
