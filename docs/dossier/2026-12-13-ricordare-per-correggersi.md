# 63. Che cosa occorre ricordare per potersi correggere

> **Statuto.** Un limite alla compressione della memoria, una legge di
> aggiornamento e una ricostruzione statica di una parte del circuito
> di apprendimento di parrot0 a `d6233757`. Le variazioni descritte sono
> conseguenze condizionali delle clausole. Nessuna prova sul motore.

Il [capitolo 62](2026-12-13-scoprire-che-cosa-contare.md) si chiedeva come
ottenere la stessa capacità di previsione con meno lavoro. Ora aggiungiamo
un vincolo. Dopo aver imparato una rappresentazione economica, il soggetto
deve sapersi correggere. **Può usare per correggersi la stessa informazione
che gli bastava per decidere?**

## I. Tre cambiamenti visibili a chi osserva il soggetto

Consideriamo l'acquisizione di una relazione a partire da più episodi.
Una smentita può cambiare almeno tre cose.

1. Quale relazione il soggetto attribuisce a un segno già incontrato.
2. Quali conoscenze acquisite attraverso quella lettura considera
   ancora utilizzabili.
3. Quali indizi terrà in conto per imparare la prossima relazione.

Si possono distinguere facendo variare gli impegni. Un soggetto può
rifiutare la vecchia lettura e continuare a sostenere un fatto perché lo
sa anche per altra via. Può inoltre conservare il metodo che aveva usato
per proporla, se quel metodo ha ancora ragioni indipendenti per essere
considerato. Oppure può rivedere il metodo senza perdere alcun fatto
confermato altrimenti.

Qui ci interessa soprattutto il terzo cambiamento. È una proprietà del
modo in cui il sistema acquisirà conoscenza in futuro. Si può cercarne
la struttura anche dove il repertorio iniziale è molto piccolo.

## II. Quando una memoria breve può aggiornarsi da sola

Sia s lo stato completo, Q(s) la parte che leggiamo per decidere e
T(s,e) lo stato dopo una revisione e. Per semplicità gli eventi hanno
un significato su tutti gli stati. Un ritiro di qualcosa che manca
lascia lo stato invariato. Se l'applicabilità dipende dallo stato,
la includiamo fra i giudizi da conservare.

**Criterio.** Esiste una legge di aggiornamento che usa soltanto Q ed e
esattamente quando, per ogni revisione ammessa,

    Q(s) = Q(t)  implica  Q(T(s,e)) = Q(T(t,e)).

**Dimostrazione.** Una legge che vede gli stessi due ingressi deve
produrre lo stesso risultato. Viceversa, per aggiornare un valore di Q
si può prendere qualunque stato che lo rappresenta, applicare la
revisione e leggerne il nuovo Q. La condizione rende il risultato
indipendente dal rappresentante. Per induzione la garanzia si conserva
lungo ogni sequenza finita di revisioni.

È il criterio di continuazione del
[capitolo 19](2026-12-13-conoscenza-viva-e-stato.md) applicato a un
riassunto candidato. La dimostrazione di esistenza lascia aperti il
costo e la possibilità di trovare un rappresentante. Il suo uso
costruttivo più immediato è trovare quale informazione manca.

### Un limite esatto

Ci sono m origini distinte, ognuna sufficiente da sola a sostenere una
conclusione. Qualunque sottoinsieme S può essere presente. Il solo
giudizio richiesto è se rimanga almeno un sostegno. Oggi basta un bit.

Se domani si può ritirare qualunque origine per nome, una memoria
autonoma esatta per tutti i seguiti deve distinguere **2ᵐ stati**.

Prendiamo due insiemi diversi S e T. Scambiandoli se necessario,
c'è un elemento in S che manca in T. Ritiriamo per nome tutti gli
elementi di T in entrambi gli stati. In uno resta almeno quel sostegno,
nell'altro nessuno. Se la memoria iniziale avesse confuso i due stati,
la stessa sequenza non potrebbe distinguerli. D'altra parte m bit, uno
per origine, bastano. Il limite è raggiunto.

La conclusione cambia se la revisione ci dice «è stato tolto esattamente
un sostegno attivo» e l'unico giudizio futuro riguarda quanti ne restano.
Allora basta un contatore. Qualcuno ha però già verificato che il
sostegno fosse attivo. Se è la memoria profonda a farlo, occorre
includerne l'accesso nel costo. La dimostrazione riguarda il sistema
che deve poter rispondere da solo, comprese le memorie che può rileggere.

## III. Ricavare dal difetto di aggiornamento una nuova caratteristica

Consideriamo più episodi per ogni interpretazione di un segno. Vogliamo
sapere se vi sia una sola interpretazione ammessa, e quale. Le due
situazioni seguenti hanno lo stesso insieme di interpretazioni disponibili.

| Stato | Episodi per R | Episodi per S | Dopo il ritiro di e₁ |
|---|---|---|---|
| a | e₁ | e₃ | Resta solo S |
| b | e₁, e₂ | e₃ | Restano R e S |

Il ritiro è effettivo in entrambi gli stati. Conservare perfino i nomi
di tutte le interpretazioni disponibili lascia ancora incerto l'esito.
La differenza da recuperare è **se e₁ fosse l'ultimo sostegno di R**.
Si ottiene sostituendo il cambiamento nella definizione di ammissibilità.

Se una via è ammessa quando esiste un suo episodio, dopo il ritiro di e
sarà ammessa quando esisterà un episodio diverso da e. Per aggiornare il
solo caso odierno questo è già sufficiente. Se vogliamo imparare una
regola per ritiri ripetuti, dobbiamo saper riconoscere anche il passaggio
da tre a due, da due a uno e così via. Da qui emerge la molteplicità
per interpretazione. Se i ritiri possono essere ripetuti a vuoto, emerge
anche l'appartenenza dell'episodio alla popolazione attiva.

È un modo per produrre una caratteristica prima assente dal riassunto.
Si parte dall'uscita da conservare, si fa passare una modifica attraverso
la sua definizione e si raccoglie la condizione che rimane da decidere
sullo stato precedente. Si ripete lo stesso lavoro sulle nuove condizioni.
Il procedimento può tornare fino ai dati originali. Una riduzione utile
si ha quando si chiude prima, oppure quando bastano pochi accessi mirati
ai dati che si erano mantenuti disponibili.

## IV. Come si compone il cambiamento fra circuiti

Distinguiamo il numero di episodi che sostengono una lettura, il numero
di letture ammissibili per lo stesso segno e il numero di vie in forza
per lo stesso fatto. Sono tre popolazioni diverse.

Per ogni coppia segno–relazione consideriamo tre giudizi. Esiste almeno
un episodio, esiste almeno un controesempio, è stato ritirato il legame.
In questa famiglia una candidata è ammessa quando il primo giudizio è
vero e gli altri due sono falsi. Un segno autorizza la relazione se
questa è l'unica candidata ammessa.

Sia a(R) uguale a 1 quando R è ammessa per il segno considerato e a 0
altrimenti. Se cambia la valutazione di una sola candidata, il numero
delle candidate si aggiorna con

    nuovo numero = vecchio numero + a_nuova(R) − a_vecchia(R).

L'arrivo di un episodio ulteriore per una candidata già ammessa lascia
fermo il numero. L'arrivo del primo controesempio per una candidata
ammessa lo diminuisce di uno anche se rimangono molti episodi. Per più
cambiamenti simultanei si sommano le differenze per **candidata distinta**
fra lo stato iniziale e quello finale. Le fasi interne della revisione
non sono nuovi giudizi da comunicare.

Il passo decisivo è quello successivo. Se il numero passa da due a uno,
**può acquistare forza una relazione che non ha ricevuto nessuna nuova
conferma**. Per identificarla occorre ritrovare il membro superstite. I
fatti che usavano quella via possono tornare sostenuti. Se una via perde
forza, un fatto può invece continuare a esserlo per un'altra via.
La propagazione dipende sia dalle vie perdute sia dalle vie riattivate.

Una conseguenza economica si vede già sulla carta. Per i giudizi che
leggono soltanto la presenza di almeno un sostegno, quando si passa da
tre a due non occorre propagare il cambiamento oltre quella soglia.
Per un giudizio di robustezza può occorrere. La possibilità di fermarsi
dipende dal consumatore. Il calcolo per differenze è imparentato con il
[mantenimento incrementale delle viste di Gupta, Mumick e Subrahmanian](https://www.cs.columbia.edu/~gravano/Qual/Papers/13%20-%20Maintaining%20Views%20Incrementally.pdf).
Qui lo usiamo per dedurre quali identità e quali cambiamenti richieda
una capacità di correzione. I conti esposti valgono per queste dipendenze
a strati. In presenza di dipendenze circolari occorre escludere che due
vie si tengano in piedi soltanto l'una con l'altra.

## V. Che cosa la rappresentazione deve distinguere

| Giudizio richiesto | Riassunto utilizzabile adesso | Che cosa deve rimanere recuperabile |
|---|---|---|
| Esiste una lettura candidata | Presenza di episodi, controesempi e ritiro per coppia | Identità degli episodi e dei controesempi se si possono ritirare per nome |
| La lettura è univoca | Numero di candidate e identità del superstite quando è una | L'insieme da cui può emergere un'altra superstite |
| Un fatto dipende ancora da una lettura valida | Presenza di vie registrate e presenza di almeno una via valida | Quali vie arrivano al fatto, quali fatti dipendono da una via e come cambia la validità di ciascuna |
| Un modo di imparare merita ancora credito | Almeno una formazione che soddisfa il criterio di credito | Quali formazioni lo hanno usato, che cosa le smentirebbe e quali conferme hanno origine indipendente |

La tabella non prescrive quattro archivi. Un'unica conoscenza può
essere interrogata in più direzioni. I riassunti servono a prevedere
quali passaggi occorra rifare. Il limite del §II impedisce di usare
quel risparmio per giustificare la perdita delle origini.

## VI. Risalire da un circuito già descritto in parrot0

In [contact.p0](../../kb/core/contact.p0) il *contatto* è l'ipotesi
che una forma osservata possa esprimere una relazione accessibile alla
conoscenza. La ricostruzione sotto segue le variabili condivise nelle
clausole. Presuppone ingressi validi, ricerche complete e assenza di
interruzioni. Una catena dichiarata può richiedere più turni.

### 1. Dalle letture concorrenti ai fatti che dipendono da esse

- Alle righe 373–377 e 393–395, `contact_candidate` richiede un episodio,
  l'assenza di ritiro e l'assenza di controesempi per la coppia.
  `contact_competing` cerca un'altra relazione candidata per lo stesso
  segno. `contact_bridge` richiede che questa rivale manchi. Il numero di
  episodi esposto da `contact_support` non decide l'unicità.
- Alle righe 417–435 il legame entra, con ulteriori condizioni di forma,
  in `relation_noun`, `construction_frame` e `answer_frame`. Per
  `relation_noun` sono dichiarate anche dipendenze della vista in
  [grammar.p0, righe 3229–3234](../../kb/core/grammar.p0).
- Alle righe 517–552 del contatto, `read_support` può legare un fatto
  a un'ipotesi o a una via diretta. `fact_withheld` richiede almeno una
  registrazione e nessuna via in forza. La mancanza di registrazioni
  e la perdita di tutte le vie registrate hanno effetti diversi.
- Le vie da considerare comprendono anche `named` alle righe 978–980 e
  999–1002 e `said` in [derivation.p0, righe 141–153](../../kb/core/derivation.p0).
  Per quest'ultima via conta l'ordine temporale rispetto a un oblio o
  alla fine di uno stato. Un conteggio indifferenziato delle registrazioni
  darebbe risposte sbagliate.
- In [kb.c, righe 5213–5234 e 5258–5261](../../src/kb.c)
  `kb_fact_withheld` interroga quella vista nei casi previsti e
  `kb_view_fact_visible` ne usa il risultato per fatti non derivati.
  Il collegamento arriva dunque a una decisione sulla visibilità.

**Deduzione locale.** Se R e S sono le sole candidate per un segno e
un controesempio sospende R lasciando invariata S, la definizione
autorizza ora il ponte verso S. Un fatto con il solo sostegno registrato
di quell'ipotesi passa da sospeso a sostenuto. Questo segue dalle
condizioni delle viste a parità del resto. Il §IV descrive una modalità
equivalente di calcolo per questa parte. Non stiamo attribuendo al motore
un aggiornamento per contatori.

### 2. Un risultato più interessante per l'autoapprendimento

Seguendo le stesse dipendenze all'indietro si trova una condizione che
può cambiare **quali episodi saranno riconosciuti in futuro**.

| Passaggio | Conoscenza leggibile in [contact.p0](../../kb/core/contact.p0) |
|---|---|
| Una percezione è disponibile, il suo uso resta da acquisire | Righe 324–333. `contact_refers_by` distingue possessivo, pronome e due parole distinte ripetute. Le prime due vie sono dichiarate iniziali. La terza ha già una definizione percettiva |
| Un tentativo resta incompleto | Righe 224–239 e 862–887. In condizioni circoscritte `contact_way_near_here` considera una via percepita ma non ammessa, con un allineamento altrimenti disponibile e un solo residuo |
| Si forma un'ipotesi sul modo di leggere | Righe 888–901. `contact_way_pair` cerca la stessa via su relazioni diverse. `contact_way_learn_one` può registrarla con le origini e richiamare `contact_reread` per entrambi i casi |
| Gli episodi prodotti conservano il collegamento | Righe 788–791 e 799–811. Per un episodio nuovo la rilettura registra `contact_episode_via`. Una via può ricevere credito da un episodio associato a una coppia non smentita |
| Il risultato diventa una condizione di nuovi ingressi | Righe 904–912, 324–328 e 224–225. `contact_way_in_force` alimenta `contact_reference_way`, quindi `contact_refers_here`, che è una premessa di `contact_alignment_here` |

La risalita consente una distinzione precisa. Il circuito può cambiare
l'ammissione di un indizio nel processo che formerà altri episodi.
Il repertorio percettivo e la regola di promozione sono forniti
dall'autore. Nelle clausole citate delle tre percezioni esplicite
soltanto una è fuori dal seme iniziale.

C'è una seconda via, più generativa. Alle righe 727–746 e 761–780,
`contact_instrument_pair` confronta residui su relazioni diverse.
Cerca parole comuni la cui rimozione lasci un solo elemento per parte.
Il gruppo comune può essere registrato come strumento e gli episodi
riletti. Alle righe 335–346 e 807–811 l'appartenenza di una parola a uno
strumento in forza può cambiare il residuo calcolato in futuro. Qui il
contenuto del gruppo viene dalla combinazione dei casi. Il criterio
«parte comune e un residuo per lato» è scritto in anticipo.

### 3. Quale conoscenza decide che il metodo funzioni

Una distinzione passa inosservata se si parla genericamente di conferma.
`contact_instrument_credited` richiede una via registrata e l'assenza
di un controesempio per la coppia associata. `contact_bridge` richiede
anche unicità della candidata e assenza di ritiro. Ne segue che la
comparsa di una lettura rivale può sospendere il ponte **senza togliere
da sola il credito allo strumento**.

Questo separa il funzionamento dei due livelli. È ragionevole che uno
strumento utile a proporre letture sopravviva a un'ambiguità. Resta
una questione di giustificazione. Gli episodi riletti grazie alla
formazione possono già contribuire al suo credito. L'assenza di smentite
su quegli episodi non dimostra che la formazione migliori la lettura
di materiale nuovo. Il [capitolo 34, §5](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md)
chiedeva di separare l'origine dell'ipotesi dalla sua conferma. Ora
possiamo indicare a quale passaggio applicare quella domanda.

### 4. Una differenza fra ciò che agisce e ciò che viene ricordato

Prendiamo uno strumento appreso C formato da due parole distinte u e v.
Ci sono due ipotesi compatibili con gli episodi in cui sono sempre
comparse insieme. La prima attribuisce la funzione al gruppo completo.
La seconda la attribuisce a ciascuna parola separatamente. Le due ipotesi
predicono residui diversi proprio quando compare una parte del gruppo.

La lettura delle clausole mostra che i due criteri intervengono in punti
diversi dello stesso circuito.

| Domanda | Condizione nello stesso [contact.p0](../../kb/core/contact.p0) |
|---|---|
| Una parola può essere tolta dal residuo? | Righe 338–346 e 807–809. Per `contact_instrument_word` basta che la parola appartenga a uno strumento in forza |
| Lo strumento viene associato al nuovo episodio dalla via ordinaria? | Righe 576–577, 799–805 e 831–833. `contact_instrument_here` richiede che tutte le parole di C siano presenti. L'ordine e la contiguità non sono richiesti da `contact_tokens_all` |

Supponiamo che l'allineamento sia altrimenti valido, che C sia l'unico
strumento pertinente e che il residuo prima di questo filtro contenga
u e un nome n. La parola v manca dal turno. Supponiamo inoltre che
nessuna espressione nominale lunga intervenga alle righe 166–170.
Il filtro può lasciare il solo n, consentendo alla regola per il nome
singolo di riuscire. Senza il contributo di C rimarrebbero due parole.
Eppure la via ordinaria non attribuirebbe a C quell'uso perché v manca.
È una conseguenza condizionale delle due definizioni. La raggiungibilità
di tutte le premesse nel profilo completo resta da stabilire.

Anche il verso opposto è possibile sul piano delle condizioni. Se tutte
le parole di C erano già spiegate per altre ragioni, la loro presenza
può far nominare C senza che C abbia cambiato il residuo. Dunque la
presenza registrata non è un criterio esatto di influenza.

### 5. Una legge locale per attribuire l'effetto

Per ogni parola w che supererebbe gli altri filtri, raccogliamo gli
strumenti attivi che la escludono. Per una revisione che ne sospende
un insieme J, a parità delle altre condizioni, **w ritorna nel residuo
esattamente quando il suo insieme di strumenti era non vuoto ed è
contenuto in J**. Infatti deve perdere l'ultimo motivo di esclusione.
La legge presuppone che J descriva le sospensioni effettive e che non
si attivino nel frattempo altri filtri.

Si può ora risalire di un altro livello. Ricalcoliamo il giudizio
sul nome con le sole parole rientrate aggiunte al vecchio residuo,
rispettando il loro ordine originario. Se il giudizio resta identico,
è cambiata una condizione interna senza cambiare quella lettura. Se
cambia, abbiamo una ragione per attribuire al gruppo J un effetto sulla
lettura. Se J è minimo per inclusione, ogni suo membro è necessario a
quella particolare variazione. Due strumenti ridondanti possono avere
effetto insieme anche se nessuno dei due lo ha da solo.

Questa deduzione costruisce l'informazione richiesta dal §III in una
famiglia diversa. Nel primo caso serviva l'ultimo sostegno di una
lettura, qui l'ultimo motivo per escludere una parola. Il segno
dell'effetto è invertito e la struttura della revisione è la stessa.
Resta separato il giudizio sulla bontà della lettura. Sapere che un
metodo ha cambiato l'acquisizione non dice ancora se l'abbia migliorata.

## Dove si è ridotta l'incertezza

Il [capitolo 58](2026-12-13-teoria-a-livelli.md) distingueva esecuzione,
formazione di un percorso e apprendimento del modo di formarlo.
Possiamo precisare il terzo livello di autonomia. Nelle regole esaminate
esiste un ritorno dagli esiti di un'acquisizione alle condizioni delle
acquisizioni successive. Si può cambiare l'uso di una percezione già
definita e si può formare il contenuto di un filtro da residui condivisi.

La questione successiva è **come scegliere fra due modi di imparare
che spiegano ugualmente bene gli episodi da cui sono nati**. Nel §VI.4
abbiamo ricavato il caso discriminante. Serve ora un giudizio sul nome
o sulla relazione che abbia una via di sostegno indipendente da entrambe
le letture in competizione. Quando nessuna fonte accessibile le distingue,
la teoria deve spiegare come mantenerle entrambe senza contare due volte
la stessa esperienza.
