# 32. Cercare in una conoscenza che cresce

> **Statuto.** Trentaduesimo testo della serie. Riguarda due dei
> quattro lavori che il [capitolo 27](2026-12-13-stop-and-go.md)
> assegna alla fase 5, il costo della ricerca e il filo a distanza.
> Usa il giro del [capitolo 29](2026-12-13-giro-intero.md). Il §3
> contiene un conto su una distribuzione ipotetica. Il §5 contiene una
> distinzione che credo esatta e una conseguenza pratica. Non contiene
> misure su parrot0. I tempi che il progetto ha misurato stanno nei
> documenti che li riportano con la loro data. Seconda stesura, dopo
> una revisione indipendente. Le correzioni sono nel §7.1.

Il capitolo 27 metteva in guardia. Un primo ciclo autonomo potrebbe
produrre un interlocutore lento. E avvertiva che due lavori della fase
5 dovevano cominciare subito. Ogni ricerca deve poter terminare. Ogni
turno deve poter dire qualcosa di utile anche a ricerca incompleta.

Per la seconda il capitolo 29 ha posto un requisito, che ogni stato
intermedio si possa dire, e lo ha mostrato su quattro stazioni. Non è
ancora una garanzia. Resta la prima, e resta una domanda
più dura. I [mantra](../../MANTRA.md) dicono che la KB crescerà sempre
e che il carico è una condizione. Ogni capitolo da 28 in poi ha
aggiunto cose da conservare. Campi, formazioni, registri, dipendenze.

**Che cosa deve restare costante mentre tutto il resto cresce?**

## 1. Il lavoro proporzionale al turno

La risposta che propongo è una sola grandezza.

> **Il lavoro di un turno deve dipendere da ciò che il turno apre, non
> da quanto il sistema sa.**

Nel giro del capitolo 29 il lavoro è la somma, sui luoghi con titolo,
del costo delle sorgenti tentate. Crescendo la conoscenza crescono tre
cose. I candidati per ogni luogo. Le dipendenze di ogni risposta. I
debiti di ogni schema.

Nella prima stesura dicevo che il numero dei luoghi aperti da un turno
non cresce. È vero solo per i luoghi che il turno apre direttamente,
le letture e l'obbligo. La stazione 5 apre un luogo per ogni
dipendenza e la 6 uno per ogni uso a credito, e queste due quantità
crescono con la conoscenza. Con i campi del capitolo 30 i debiti
crescono ancora.

Il principio ha dunque due condizioni, e la seconda è la più
difficile.

1. **Il costo di un singolo luogo non deve dipendere dalla grandezza
   della memoria.**
2. **Fra i luoghi derivati, quelli su cui si lavora devono essere solo
   quelli con titolo**, e stabilire il titolo deve costare meno che
   riempirli. Il capitolo 29, §5, dice che in generale il titolo va
   stimato. Qui sta il rischio maggiore per la velocità.

Per la prima condizione. Un luogo aperto
porta la propria attesa, cioè la specie di cosa che lo riempirebbe.
**L'attesa è un indirizzo.** Se la memoria è ordinata per specie, il
costo di riempire un luogo è la grandezza del cassetto a
quell'indirizzo, e non quella della memoria.

Vale per le attese semplici. La richiesta di contrasto del capitolo
28, §4.1, chiede episodi per combinazione di caratteristiche, comprese
quelle assenti. Non è l'apertura di un cassetto. Si può servire
partendo dal cassetto più piccolo fra quelli delle caratteristiche
richieste e filtrando il resto. Il costo è allora la grandezza di quel
cassetto, e per combinazioni di caratteristiche tutte comuni resta
alto.

Il resto del problema è tenere piccoli i cassetti. Il
[capitolo 30](2026-12-13-origine-delle-caratteristiche.md), §4.1,
dava due operazioni sul vocabolario delle descrizioni. Dividere una
classe quando una distinzione separa i casi. Fonderne due quando
niente le separa. Là il criterio era l'economia della descrizione. Qui
lo stesso criterio riceve un secondo addendo. Una classe si divide
anche quando il suo cassetto costa e una distinzione già nota separa i
suoi usi.

Se le classi si dividono così, e le divisioni sono abbastanza
equilibrate, la profondità della ricerca cresce col logaritmo della
conoscenza. Non c'è garanzia che accada. Alcune classi resistono a
ogni divisione. Le parole più frequenti sono il caso ovvio. Il
documento sulla [dinamica di crescita](../kb-growth-dynamics.md)
raccoglie le specie di costo che il progetto ha incontrato.

## 2. Tre assenze diverse

Una ricerca entro una risorsa può finire in tre modi quando non trova.

| Che cosa è successo | Che cosa si può sostenere |
|---|---|
| Ho cercato dappertutto e non c'è | In ciò che so, non vale |
| Ho cercato fino a esaurire la risorsa | Non l'ho trovato fin dove ho guardato |
| Non ho cercato | Niente |

Una risposta che poggia su un'assenza eredita la specie di
quell'assenza. Il capitolo 29, §4, osservava che una dipendenza da un
fatto assente è un uso a credito. Qui il credito ha due gradi. Con la
prima assenza il debito si paga solo con conoscenza nuova. Con la
seconda si paga anche con altra ricerca.

Questo secondo debito ha una proprietà che gli altri non hanno. **Si
può pagare senza nessuno.** Non richiede il mondo né l'interlocutore.
Richiede tempo.

### 2.1 Il residuo di una ricerca

Perché sia pagabile bisogna aver conservato dove la ricerca si è
fermata. Quale cassetto, fino a quale punto, con quale ordine. È il
residuo della stazione 4, e ha una forma come tutti gli altri.

Senza questo residuo la seconda assenza e la prima diventano
indistinguibili. Una risposta trovata in fretta sembra una risposta
completa. Il capitolo 27 chiedeva che, quando il tempo finisce, resti
riconoscibile la parte irrisolta. La richiesta si traduce così.
**Ogni ricerca interrotta lascia un luogo aperto che dice da dove
riprendere.**

## 3. L'ordine può costare poco, l'esclusione no

Entro una risorsa fissa si esaminano i primi candidati di un cassetto.
Tutto dipende dall'ordine. Il
[capitolo 31](2026-12-13-correggere-il-modo-di-imparare.md) mostrava
che l'ordine si impara da un registro degli esiti. Lo stesso registro
si può tenere per ogni specie di luogo. Quali candidati lo hanno
riempito in passato.

Quanto aiuta dipende da come l'utilità si concentra. Supponiamo che,
in un cassetto di n candidati ordinati per utilità passata, il
candidato di posto k sia quello giusto con frequenza proporzionale a
1/k^s. Con una risorsa di trenta candidati, la quota dei casi in cui
quello giusto viene esaminato è questa.

| Concentrazione s | n = 1.000 | n = 10.000 | n = 100.000 | n = 1.000.000 |
|---|---:|---:|---:|---:|
| 0, nessun ordine utile | 3,0% | 0,3% | 0,03% | 0,003% |
| 1 | 53% | 41% | 33% | 28% |
| 1,5 | 88% | 87% | 86% | 86% |
| 2 | 98% | 98% | 98% | 98% |

Senza ordine la risorsa fissa perde in proporzione alla crescita. Con
una concentrazione pari a uno perde lentamente, e per tenere la metà
dei casi la risorsa deve crescere circa come la radice di n. Sopra uno
la quota non dipende più dalla grandezza del cassetto.

La tabella è un conto su una forma ipotetica. Dice però dove sta la
condizione. **Una risorsa costante basta se, dentro ogni indirizzo,
l'utilità è abbastanza concentrata.** E la concentrazione non è un
dato del mondo. Dipende da quanto è preciso l'indirizzo. Un'attesa
generica apre un cassetto in cui quasi tutto è ugualmente plausibile.
Un'attesa specifica ne apre uno in cui pochi candidati coprono quasi
tutti gli usi. Dividere le classi alza la concentrazione.

### 3.1 L'asimmetria

Il [ventesimo testo](2026-12-13-pertinenza-e-scelta.md), §9, fissava
una regola che qui diventa operativa.

> Una regolarità di successo può decidere dove guardare prima. Per
> dichiarare superfluo guardare altrove occorre una ragione di
> copertura relativa all'impegno assunto.

L'ordine imparato sposta in fondo i candidati poco usati. Non li
cancella. La risorsa taglia la coda, e il residuo del §2.1 registra
il taglio. Ciò che era stato trascurato resta raggiungibile in due
modi. Con più risorsa, quando c'è. Oppure quando un controesempio
arriva a dire che la risposta era sbagliata, e il residuo dice
esattamente quale parte del cassetto non era stata vista.

Un ordine che può solo ritardare non può accecare. Un filtro sì. Ne
segue un vincolo sugli altri capitoli. Ogni decadimento, delle voci di
un campo, delle colonne o delle attese, deve essere uno spostamento
nell'ordine. Una cancellazione è un filtro, e va registrata come
perdita. Il capitolo 30 è stato corretto in questo senso. Il
progetto ha una regola con la stessa forma. Una proposta è nella
direzione sbagliata se riduce ciò che un pezzo vede per avere ragione
per costruzione.

## 4. Il lavoro che si può fare senza nessuno

Il [quindicesimo testo](2026-11-15-apprendimento-come-lettura.md) dava
un posto al sogno, la lettura del secondo piano senza interlocutore.
Con gli oggetti dei capitoli 28–31 si può dire che cosa fa, voce per
voce. Sono tutti luoghi aperti che non hanno titolo nel turno e che si
riempiono da sorgenti interne.

| Lavoro | Da quale capitolo viene | Che cosa lascia |
|---|---|---|
| Riprendere le ricerche interrotte | §2 di questo | Un'assenza del primo tipo, o una risposta da rivedere |
| Cercare in memoria i contrasti dei debiti aperti | 28, §4 | Debiti pagati, o quasi-contrasti pronti per quando ci sarà un titolo |
| Confrontare i profili di ciò che una fusione identifica | 28, §3.1 | Ragioni di forma annotate sui debiti |
| Ricalcolare i genitori prudenti dopo nuovi episodi | 30, §2 | Debiti più corti |
| Intersecare i campi delle eccezioni | 30, §3 | Caratteristiche candidate |
| Cercare origini comuni fra i sostegni | 31, §3 | La robustezza di ciò che si crede |
| Aggiornare il registro degli esiti | 31, §5 | Un ordine migliore |
| Rileggere episodi alla luce di ciò che si è imparato dopo | I testi sulla memoria profonda | Letture riviste, tenute distinte da quelle di allora |

Il sogno riceve così un programma che non dipende dal contenuto. Ha
anche un ordine naturale. Prima i luoghi che una decisione ha lasciato
a credito, poi gli altri.

Un esito del sogno può smentire qualcosa di già detto. La stazione 11
rivede le dipendenze. Resta da decidere se dirlo. Il titolo è quello
del capitolo 28. Se la persona può aver agito su quella risposta, la
correzione le è dovuta al prossimo contatto. Se la risposta non ha
lasciato decisioni aperte, basta che la prossima volta sia giusta.

## 5. Due modi di formare, uno solo contrae debiti

Una risposta derivata più volte si può conservare già pronta. Il
[ventesimo testo](2026-12-13-pertinenza-e-scelta.md) chiedeva di più.
Conservare la derivazione con le sue condizioni ancora aperte, in modo
da poterla riattivare con ruoli diversi. Una derivazione generalizzata
è uno schema nuovo. È una formazione. Che debito contrae?

Nessuno di proprio.

**Proposizione.** Sia data una derivazione che usa soltanto regole e
fatti positivi. Lo schema ottenuto generalizzandola, lasciando aperti
i ruoli che non vincolava e chiedendo le condizioni che ha usato, vale
in ogni caso in cui valgono le regole usate. Non dichiara irrilevante
nessuna differenza che quelle regole non avessero già dichiarato
irrilevante.

*Dimostrazione.* Lo schema è una conseguenza delle regole usate. In un
caso che soddisfa le sue condizioni, la stessa derivazione si ripete
passo per passo. Se la conclusione fallisse, fallirebbe una delle
regole. □

**La restrizione conta.** Il capitolo 29, §4, ricorda che una prova
può dipendere da assenze e da aggregati. Una derivazione che ha usato
«non risulta che» vale finché niente viene aggiunto. Compilata, congela
quell'assenza. Se l'assenza era del secondo tipo del §2, non trovato
fin dove ho guardato, congela anche il punto in cui la ricerca si era
fermata. Lo stesso vale quando la derivazione ha usato una regola
generale perché non ce n'era una più specifica, e quando è stata
scelta fra più derivazioni possibili per ordine o per risorsa.

In questi casi la forma compilata ha un debito proprio. È un debito di
ricerca, e cade in un modo che la tabella sotto deve dichiarare.
Quando qualcosa viene aggiunto.

Ci sono dunque due formazioni di natura diversa.

| | Formazione empirica | Compilazione di una derivazione |
|---|---|---|
| Da che cosa parte | Episodi | Una prova |
| Che cosa aggiunge | Una pretesa sul mondo | Velocità |
| Debito proprio | Sì, le differenze mai viste da sole | No, se la prova usa solo regole e fatti positivi. Altrimenti le assenze su cui poggia |
| Criterio per tenerla | Economia della descrizione, e debiti pagati | Lavoro risparmiato contro lavoro aggiunto |
| Quando cade | Con un controesempio | Quando cade una regola da cui dipende. Se poggia su assenze, anche quando si aggiunge o si specializza una regola |

La seconda colonna è la forma derivata
del [settimo testo](2026-11-15-illeggibilita-dei-pesi.md), con la sua
legge. Nessuna disposizione orfana. Tutto ciò che è veloce si rigenera
da una sorgente e decade quando la sorgente cambia.

La conseguenza pratica è che la compilazione di prove positive si può
fare liberamente dal punto di vista della verità. Non introduce errori
che non ci fossero. Ha due rischi.

Il primo riguarda ciò che il sistema vede. Una forma compilata
conserva una derivazione sola. Il controllo d'uso a credito del
capitolo 28 confronta le regole compatibili. Se la forma veloce
risponde senza passare da quel confronto, il sistema ha smesso di
vedere le alternative. La forma compilata deve dunque portare con sé
gli schemi formati da cui dipende, e il controllo va fatto su quelli.

Il secondo è noto. Ogni schema conservato
allunga il lavoro di chi deve decidere quali schemi si applicano. Una
compilazione che fa risparmiare cento passi una volta al mese e ne
aggiunge uno a ogni turno è una perdita.

Il criterio è misurabile dall'interno, con una cautela. Il
[nono testo](2026-11-15-dinamica-discreta.md) definiva il merito di
uno schema come l'allungamento della lettura quando lo si toglie. Il
[decimo](2026-11-15-paesaggio.md), §6.2, ha corretto la definizione.
Togliere una voce alla volta sottovaluta le voci che si sostituiscono
a vicenda. Due forme compilate che coprono gli stessi casi
risulterebbero entrambe inutili e verrebbero tolte tutte e due. Il
merito va mediato sugli insiemi in cui la voce può trovarsi. Per le
forme derivate la stessa prova si fa sul lavoro, con la stessa
correzione.

### 5.1 I quanti di razionalità, da questo lato

Il [tredicesimo testo](2026-11-15-inferenza-macroscopica.md)
descriveva l'inferenza di un modello linguistico come una successione
di passi larghi, ciascuno chiuso su se stesso. Una derivazione
compilata è la controparte articolata di uno di quei passi. Porta in
un colpo solo da certe condizioni a una conclusione.

La differenza sta in ciò che resta attaccato. Il passo compilato
conserva le condizioni da cui dipende e la prova da cui viene. Può
essere riaperto quando una condizione cambia. Può essere ritirato
quando cade una regola. Ha un costo di mantenimento che il passo di un
modello non ha, e una proprietà che quello non ha. Sa quando non vale
più.

## 6. Il filo a distanza

Una conversazione lunga accumula luoghi che restano aperti per molti
turni. Obblighi verso l'altro, attese di un esito, debiti, impegni
presi. Il capitolo 27 chiedeva di recuperare l'impegno giusto dopo
digressioni e correzioni, senza confondere persone, tempi, fonti e
ipotesi.

Con gli oggetti che abbiamo, il problema si divide in due parti che
hanno già una risposta e una che non l'ha.

**Riconoscere che un turno chiude qualcosa di aperto.** Ogni turno in
arrivo andrebbe confrontato con tutti i luoghi aperti. Il costo
crescerebbe con la lunghezza della conversazione. La soluzione è
quella del §1 rovesciata. I luoghi aperti si ordinano per la specie di
cosa che attendono. Le cose che il turno porta cercano il proprio
indirizzo. Il lavoro dipende dal turno.

**Non confondere.** Persone, tempi, fonti e ipotesi sono le coordinate
del capitolo 31. Un ricordo che le conserva non si confonde con un
altro che ne ha di diverse. La supposizione di ieri e il fatto di oggi
hanno lo stesso contenuto e mondi differenti. La confusione a distanza
è una perdita di coordinate. La cura è non perderle, e costa spazio.

**Sapere quando un luogo ha smesso di contare.** Un obbligo si chiude
perché è soddisfatto, perché chi lo aveva aperto lo ritira, perché una
domanda nuova lo sostituisce, o perché il mondo lo ha superato. Il
treno è partito. Le prime tre chiusure sono atti che la lettura
incontra. La quarta è un'inferenza sul tempo e sul fine della persona.
Richiede di sapere a che cosa serviva la domanda. È
l'[origine del compito](2026-12-13-origine-del-compito.md), e quel
testo lasciava indeterminato proprio il valore relativo delle mosse.

Un luogo che non si chiude e non decade resta un'attesa. Il capitolo
28, §7.2, mostrava perché conviene. Trasforma la prosa successiva in
prova. Il costo è che la popolazione dei luoghi aperti cresce. Vale
per loro la stessa economia delle voci del campo. Un'attesa che per
molto tempo niente ha sfiorato può decadere, sapendo che ciò che
decade non sarà più riconosciuto quando arriva.

## 7. Che cosa resta aperto

**La concentrazione è un'ipotesi.** Tutto il §3 poggia sul fatto che,
dentro un indirizzo preciso, pochi candidati coprano quasi tutti gli
usi. Per la lingua ci sono ragioni di crederlo. Per il ragionamento su
problemi nuovi molte meno. Un problema nuovo è, quasi per definizione,
uno in cui il candidato giusto non è fra i più usati.

**La profondità.** Il lavoro proporzionale al turno vale per un
passo. Una catena di dieci passi, ciascuno con tre candidati
plausibili, ha decine di migliaia di percorsi. Risalire dall'obbligo
taglia molto. Le derivazioni compilate accorciano le catene. Nessuna
delle due cose dà una garanzia. Qui il sistema articolato e il modello
linguistico hanno lo stesso problema e lo trattano allo stesso modo.
Passi larghi, e ripresa quando un percorso si arresta.

**Il costo del mantenimento.** Le dipendenze, i campi e i residui di
ricerca sono memoria in più per ogni cosa conservata. Il
[quarto testo](2026-11-15-soglia-nel-mezzo-discreto.md) lasciava
aperto il costo della contabilità dei sostegni. Resta aperto. Questo
capitolo lo ha reso più pesante e ha indicato dove si recupera. Nel
lavoro che il mantenimento evita di rifare.

**Quando sognare.** Il §4 dà un programma e un ordine. Non dà una
misura di quanto lavoro senza interlocutore valga la pena. Un sistema
potrebbe passare il tempo a pagare debiti che nessuna decisione
chiederà mai.

### 7.1 Che cosa è cambiato rispetto alla prima stesura

- Si diceva che il numero dei luoghi aperti da un turno non cresce con
  la conoscenza. I luoghi derivati crescono. Il principio ha ora due
  condizioni.
- La proposizione sulla compilazione era enunciata per ogni
  derivazione. Vale per quelle che usano solo regole e fatti positivi.
- La prova di merito per le forme compilate era l'ablazione di una
  voce, che il decimo testo aveva già corretto.
- Non si diceva che una forma compilata può nascondere le alternative
  al controllo d'uso a credito.
- L'attesa come indirizzo era presentata come sufficiente anche per le
  richieste per combinazione.

## 8. Precedenti e debiti

- Dean e Boddy, *An Analysis of Time-Dependent Planning*, AAAI, 1988.
  Algoritmi che si possono interrompere in ogni momento con una
  risposta che migliora col tempo. Il §2 chiede in più che
  l'interruzione lasci scritto dove si era.
- Mitchell, Keller e Kedar-Cabelli, *Explanation-Based
  Generalization: A Unifying View*, Machine Learning, 1986. La
  generalizzazione di una prova alle sole condizioni che la prova ha
  usato. La Proposizione del §5 ne è la lettura in termini di debito.
- Minton, *Quantitative Results Concerning the Utility of
  Explanation-Based Learning*, Artificial Intelligence, 1990. Il costo
  di ciò che si è imparato può superare il risparmio.
- Anderson e Schooler, *Reflections of the Environment in Memory*,
  Psychological Science, 1991. La probabilità che un ricordo serva
  segue leggi regolari di frequenza e recenza, e la memoria umana
  sembra ordinata di conseguenza. È il sostegno empirico più vicino
  all'ipotesi di concentrazione del §3.
- McClelland, McNaughton e O'Reilly, *Why There Are Complementary
  Learning Systems in the Hippocampus and Neocortex*, Psychological
  Review, 1995. Il consolidamento fuori linea per ripetizione
  intercalata. Il §4 gli dà un elenco di lavori.
