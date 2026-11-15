# La dinamica discreta

> **Statuto.** Teoria, nono documento. Percorre la prima delle due strade che
> l'ottavo ([`2026-11-15-ipotesi-scomoda.md`](2026-11-15-ipotesi-scomoda.md),
> «O») lasciava aperte (O§7.2): *trovare una dinamica discreta in cui ciò che
> conta come simile sia plasmato dall'utilità, e in cui i piani si aggiustino
> insieme.* Nessun codice, nessuna misura, nessun piano. «T» è la teoria dei
> flussi, «A» gli autoproblemi, «S» ancoraggio-accoppiamento-scala, «D» la
> soglia nel mezzo discreto, «C» la chiusura sotto astrazione, «F» il formato
> unico, «I» l'illeggibilità dei pesi.
>
> **Perché questo documento è diverso dai precedenti.** O§7 riconosceva che la
> serie aveva sviluppato la *forma* della conoscenza e quasi niente il *modo
> in cui ci si arriva* — l'ordine sbagliato per un autoproblema. Qui il
> soggetto è solo la dinamica: che cosa si muove a ogni passo, in che
> direzione, e che cosa garantisce che i passi si accordino.
>
> **Livelli.** §2 e §6 riportano risultati riletti in questa sessione. §3–§5
> sono la proposta: congettura, ma costruita su due meccanismi che esistono e
> sono dimostrati, ciascuno per metà del problema. §7 dice che cosa resta
> scoperto, ed è una cosa sola.

---

## 1. Che cosa si chiede a una dinamica

O§4 lasciava tre differenze fra il continuo e la teoria. Riscritte come
requisiti:

- **R1 — direzione.** Ogni passo deve muovere verso *ciò che serve*, non solo
  verso *ciò che ricorre*.
- **R2 — coerenza fra i piani.** Un solo segnale deve aggiustare ciò che sta
  in basso alla luce di ciò che serve in alto, nello stesso passo.
- **R3 — discesa.** Il segnale deve *indicare* la mossa, non lasciarla a una
  ricerca fra mosse non indicate.

E, da A§2, una che la serie non aveva ancora enunciato:

- **R0 — una sola quantità.** Deve esistere una grandezza che *ogni* specie di
  passo fa calare. Senza, i passi di specie diversa non hanno modo di
  accordarsi, e l'iterazione non ha una direzione di cui si possa dire che
  converge.

---

## 2. Due dinamiche discrete che esistono

Prima della proposta, due fatti. Ciascuno mostra che **metà** di ciò che si
chiede esiste già, in forma discreta e dimostrata.

### 2.1 Discendere aggiungendo regole

Esiste una famiglia di metodi d'apprendimento in cui il modello è una **somma
di regole discrete**, e si impara aggiungendone una alla volta. Il risultato
che conta è che questo procedimento *è una discesa*: la stima viene trattata
come ottimizzazione numerica **nello spazio delle funzioni** invece che in
quello dei parametri, e a ogni passo la regola nuova viene adattata al
gradiente negativo della perdita rispetto alle previsioni correnti — a *ciò
che il modello non spiega ancora* (Friedman 2001; riletto in questa sessione).
Per l'errore quadratico quel gradiente è semplicemente il residuo.

È R3 soddisfatto in un mezzo discreto: non si cerca fra regole non indicate;
**il residuo dice quale regola aggiungere**. Ed è R1: la regola entra perché
riduce l'errore, non perché ricorre.

Ciò che questa famiglia *non* fa è R2. Le regole si sommano in piano; non c'è
una torre, non c'è riuso fra piani.

### 2.2 Riassegnare il merito a tutti i piani insieme

Per le grammatiche con regole pesate esiste un procedimento che, data una
frase, calcola per ogni regola a ogni livello due quantità: quanto quel
costituente **spiega bene il proprio tratto** (dall'interno, dal basso), e
quanto **il resto della frase ha bisogno** di un costituente così in quel
punto (dall'esterno, dall'alto). Il credito di una regola è il prodotto delle
due, e tutti i pesi vengono riassegnati insieme, in un passo che non peggiora
mai la verosimiglianza. *(La meccanica è a memoria; il comportamento che segue
è stato riletto.)*

È R2 soddisfatto in un mezzo discreto: il bisogno dell'alto arriva al basso
nello stesso passo. Ed è R1 in una forma precisa: la quantità «dall'esterno» è
**l'utilità** — quanto il tutto vuole quella parte lì.

Ciò che questo procedimento non fa è cambiare l'insieme delle regole. E ha un
fallimento celebre: applicato a una grammatica di dipendenze su categorie
grammaticali, partendo da **trecento** vettori di pesi casuali, ogni partenza
convergeva a una grammatica localmente ottima **diversa**, e nessuna era
quella giusta (Carroll e Charniak 1992; riletto in questa sessione da fonti
secondarie). Il procedimento garantisce di arrivare a un estremo locale, e le
stime iniziali decidono quale.

### 2.3 Che cosa dicono insieme

**R3 e R2 non sono proprietà del continuo.** Ciascuna ha una realizzazione
discreta dimostrata. Quello che non esiste, a mia conoscenza, è un sistema che
le abbia **entrambe**, con un insieme di regole che cresce e una torre di
piani.

E il §2.2 dice dov'è il pericolo, con una precisione che i documenti
precedenti non avevano: non nella mancanza di un segnale, ma nel **paesaggio**.
Il segnale c'era, era quello giusto, attraversava tutti i piani — e portava in
trecento posti diversi.

---

## 3. La quantità unica

R0 per primo, perché da esso dipendono gli altri.

La serie ha già la grandezza, e l'aveva introdotta per un altro uso. C§6.2:
*un'astrazione si tiene se, usandola, tutto ciò che si è visto si descrive in
meno.* Lì era un criterio di permanenza — quali schemi tenere. Qui diventa
**la quantità che la dinamica fa calare**:

> **La lunghezza.** Quanto costa descrivere tutto ciò che si è visto, usando
> gli schemi che si hanno, più quanto costa descrivere gli schemi stessi.

Ogni specie di passo che la teoria ammette si può giudicare con essa:

| passo | quando è ammesso |
|---|---|
| leggere un caso in un certo modo | se è la lettura più corta disponibile |
| aumentare o diminuire un sostegno | se rende più corte le letture in cui lo schema entra |
| creare uno schema | se ciò che fa risparmiare supera ciò che costa scriverlo |
| togliere uno schema | se toglierlo non allunga più di quanto costava tenerlo |
| ritirare un assestamento | se la lettura senza di esso è più corta |
| consolidare un percorso | non cambia la lunghezza: cambia il tempo (I§7) |

Tre conseguenze, tutte necessarie.

**I passi di specie diversa hanno una moneta comune.** Una classe formata in
basso e una cornice formata in alto si confrontano sulla stessa grandezza. È
ciò che a O§4.2 mancava: l'economia era «globale per definizione» e non si
sapeva come farne una procedura. La procedura è: *ogni passo, di qualunque
specie, deve farla calare.*

**L'iterazione ha una direzione.** Una quantità che non può scendere sotto
zero e che ogni passo ammesso fa calare **converge**. È la condizione che A§2
non enunciava, e va aggiunta alle quattro:

> **C5 — direzione.** Esiste una sola quantità che ogni passo fa calare.

**È la stessa quantità che un LLM fa calare.** Descrivere in meno e prevedere
meglio sono la stessa cosa (C§6.2): l'errore di previsione che l'addestramento
riduce *è* la lunghezza di ciò che si è visto. Questo precisa O§7. Lì si
diceva che gli LLM potrebbero aver risolto «il modo di arrivarci». Il modo ha
due parti: **verso che cosa** si scende, e **come** si scende. Sul *verso che
cosa* la dinamica qui proposta e quella di un LLM coincidono. Differiscono
solo sul *come* — e tutto ciò che resta scoperto sta lì (§7).

---

## 4. Il merito: l'ablazione è la derivata

R1 e R2 chiedono un segnale che dica, per ogni schema che ha preso parte a una
lettura, *quanto è servito* — e che lo dica a ogni piano insieme.

Nel continuo quel segnale è la derivata: di quanto cambierebbe l'errore se
questo parametro cambiasse di pochissimo. È una domanda controfattuale posta
su una variazione infinitesima.

In un sistema articolato la stessa domanda si pone su una variazione finita, e
ha una risposta esatta:

> **Il merito di uno schema in una lettura è di quanto si allungherebbe la
> lettura se quello schema non ci fosse.**

Si toglie lo schema, si guarda quale residuo compare (P9), si misura quanto
costa. È un'**ablazione**. E l'ablazione è, per un sistema fatto di voci, ciò
che la derivata è per un sistema fatto di grandezze: la risposta alla domanda
*che cosa dipendeva da questo?*

Quattro proprietà di questo merito, che sono ciò che R1 e R2 chiedevano.

**È utilità, non frequenza.** Uno schema che combacia sempre ma la cui assenza
non cambierebbe niente — perché un altro schema spiega le stesse cose — ha
merito nullo. Uno schema raro la cui assenza lascerebbe un tratto inspiegato
ha merito alto. È la distinzione di O§4.1, risolta nel segnale.

**Attraversa i piani da sé.** Togliere una classe che sta in basso fa cadere
le cornici che la usavano in alto; il residuo che compare è *in alto*, e
viene addebitato alla classe in basso. Il bisogno dell'alto arriva al basso
non per un meccanismo di propagazione, ma perché la lettura è una sola e la
sua lunghezza è una sola. È la quantità «dall'esterno» del §2.2, ottenuta per
controfattuale.

**Fa emergere l'esclusione senza una regola.** Se una cosa è già spiegata da
uno schema assestato, un secondo schema che la spiegherebbe anch'esso non
accorcia niente: il suo merito è nullo. È la mossa di S§2.2 («ciò che ha già
un nome non è il candidato») e la mutua esclusività dei bambini, che i modelli
associativi riproducono senza un principio dedicato (S§3). Qui si vede perché:
è il merito conteso.

**È possibile solo perché il sistema è articolato.** In un mezzo in cui le
voci non sono separate non c'è niente da togliere. La tracciabilità che I§1
chiamava L4, e che un LLM non ha, è ciò che rende disponibile questo segnale.

Vale la pena fermarsi su un fatto che riguarda il progetto. Il gesto con cui
parrot0 è sempre stato *verificato* — insegnare una cosa, ritirarla, vedere se
il comportamento torna indietro — è questo stesso gesto. Era usato come prova
che la conoscenza fosse conoscenza. È, più profondamente, **il segnale
d'apprendimento di un sistema articolato**: ciò che il progetto faceva da
fuori per controllare è ciò che il sistema dovrebbe fare da dentro per
imparare.

---

## 5. Da dove vengono le mosse: la ricorrenza e l'arresto

Resta R3: il segnale deve *indicare* la mossa. Il merito dice quali schemi
esistenti rinforzare. Chi propone quelli nuovi?

Ci sono due sorgenti, e la serie ne aveva sviluppata una sola.

**La ricorrenza.** Ciò che compare insieme abbastanza spesso si generalizza in
uno schema (D§5.4, F§5). È l'accumulo di O§5: non richiede ricerca, non ha
minimi locali, e propone *ciò che ricorre*. È la sorgente che O§4.1 trovava
insufficiente.

**L'arresto.** Una lettura che non si assesta lascia un residuo, e il residuo
ha la forma di ciò che è mancato (P9): uno schema con un luogo rimasto aperto
(F§7). Quel residuo **è la proposta**. Lo schema da aggiungere è quello che
spiega ciò che è rimasto inspiegato — esattamente come, nel §2.1, la regola
da aggiungere è quella che si adatta a ciò che il modello non spiega ancora.

> **Il residuo è il gradiente.** In un sistema che impara aggiungendo voci,
> ciò che resta inspiegato indica quale voce aggiungere.

Con questo la distinzione rara e decisiva di O§4.1 ha una via d'ingresso che
la frequenza non le dava. Non deve ricorrere: deve **mancare**. Una
distinzione che nessuna soglia di frequenza farebbe emergere compare lo stesso
la prima volta che la sua assenza lascia qualcosa di inspiegato, e resta se
tenerla accorcia.

Le due sorgenti hanno compiti diversi, e dicono qualcosa sui regimi di
apprendimento della scala del progetto:

| | la ricorrenza | l'arresto |
|---|---|---|
| propone | ciò che c'è spesso | ciò che manca |
| richiede | molto materiale | un caso che non si legge |
| garanzia | converge sempre | dipende da dove ci si è fermati |
| nella scala | L6: nessun polo noto | L0–L5: qualcosa si è fermato, qualcuno o qualcosa lo colma |

Una **lezione** è il terzo modo, ed è il più economico: qualcuno consegna lo
schema già fatto. Salta la proposta. Non salta il resto: anche uno schema
insegnato vive per il suo merito, e se non accorcia niente decade. È ciò che
la scala chiamava L4 — «la coerenza dell'apprendimento con la comprensione» —
detto sulla dinamica.

---

## 6. La dinamica, intera

Messi insieme, tre cicli a tre velocità, con una sola quantità.

- **Rapido — leggere.** Dato un caso, il campo si assesta sulla lettura più
  corta che gli schemi consentono (T§3.7). Ciò che non si spiega resta come
  residuo.
- **Medio — attribuire.** Per ogni schema della lettura, il merito per
  ablazione. I sostegni si aggiustano: tutti quelli che hanno preso parte,
  a ogni piano, nello stesso passo.
- **Lento — proporre e scegliere.** Dalla ricorrenza e dal residuo nascono
  schemi candidati; restano quelli che accorciano; decadono quelli il cui
  merito resta nullo; ciò che ricorre come percorso si consolida.

Contro i quattro requisiti:

| requisito | come è soddisfatto | sostegno |
|---|---|---|
| R0 una quantità | la lunghezza, che ogni passo fa calare | §3 |
| R1 direzione | il merito è utilità; il residuo propone ciò che manca | §4, §5 |
| R2 coerenza fra piani | l'ablazione addebita in basso il residuo che compare in alto | §4; forma dimostrata in §2.2 |
| R3 discesa | il residuo indica lo schema da aggiungere | §5; forma dimostrata in §2.1 |

### 6.1 Il rapporto con l'accoppiamento

Il circuito di accoppiamento (S§2.2) era descritto con quattro mosse. Riletto
qui: *co-presenza* e *accumulo* sono la sorgente per ricorrenza; *esclusione*
è il merito conteso; *cascata* è ciò che accade quando uno schema assestato
accorcia le letture degli altri casi. Non è un meccanismo accanto a questa
dinamica: **è questa dinamica, nel regime in cui c'è solo ricorrenza.** S lo
descriveva senza la quantità che lo orienta e senza la seconda sorgente.

### 6.2 Come non potare

Dal fallimento del §2.2 e da un risultato già citato viene un'indicazione
sulla *forma* del percorso, non solo sulla sua direzione.

Nei modelli continui, sopprimere per un tratto la soluzione semplice che
compare per prima **migliora** l'esito finale (A§3): la via più corta subito
non è la via migliore. E il fallimento delle trecento partenze si attenua,
nello stesso tipo di grammatica, cambiando **solo la parametrizzazione** dei
pesi — dando loro una forma più ricca e condivisa — senza toccare la struttura
discreta (Kim, Dyer, Rush 2019; riletto in questa sessione da una recensione).

Lette insieme: il paesaggio è più percorribile quando ci sono **molte più
voci di quante ne servirebbero**. Con poche voci, ogni mossa è decisiva e si
resta dove si è caduti; con molte e ridondanti ci sono molte vie per scendere.
Per la dinamica discreta questo dà una regola di condotta:

> **Crescere abbondante, scegliere per merito, potare tardi.**

È, parola per parola, un principio che il progetto ha da sempre —
`PRINCIPLES.md`: *«non combattere la ridondanza … tutto è secondario e
attivabile … si consolida solo sull'evidenza»*. Lì era giustificato come
prudenza evolutiva. Qui ha una ragione diversa e più stretta: **la ridondanza
è ciò che rende percorribile il paesaggio**. E crea una tensione dichiarata
con l'economia del §3, che spinge a tenere poco: la tensione si scioglie nel
tempo — l'economia decide *che cosa vale*, non *quando togliere* — ma non
sparisce.

Un secondo aiuto, dello stesso tipo: partire da casi piccoli. Con poche
incognite per caso il paesaggio è semplice e la prima discesa è quasi
obbligata; ciò che vi si assesta orienta i casi più grandi. È la condizione
delle «situazioni piccole» di D§7.2, che lì abbassava la soglia e qui sceglie
il bacino. *(A memoria: l'addestramento per lunghezze crescenti nelle
grammatiche non supervisionate.)*

---

## 7. Che cosa resta scoperto: una cosa

Dopo tutto questo, il punto esposto è uno, ed è netto.

La quantità cala a ogni passo, quindi la dinamica **converge**. Ma converge a
*un* minimo, e il §2.2 mostra che, in un problema molto vicino a questo, i
minimi sono tanti, lontani fra loro, e quasi tutti sbagliati. Tutto ciò che il
§6.2 offre — abbondanza, potatura tardiva, casi piccoli — sono *aiuti*, non
garanzie.

Detto con esattezza, alla luce del §3:

> La dinamica discreta e quella di un LLM scendono **la stessa quantità**. Non
> è dimostrato, e non so se sia vero, che scendano **nello stesso posto**.

Questa è la forma finale del punto che D§7.1 chiamava «il più esposto», I§8.3
«l'ipotesi scomoda», O§7 «il modo di arrivarci». Si è ristretto, documento
dopo documento, fino a questa frase: non riguarda più né il mezzo, né il
formato, né il segnale, né l'obiettivo. Riguarda **il paesaggio** — se la
lunghezza, come funzione di un insieme di schemi discreti e sovrabbondanti,
abbia la stessa proprietà benigna che ha l'errore come funzione di molti
parametri continui.

Tre cose rendono la domanda non disperata, e nessuna la chiude.

1. Il fallimento delle trecento partenze riguardava un sistema **senza**
   proposte dal residuo e **senza** crescita: i pesi si muovevano, le regole
   no. Una dinamica che aggiunge voci dove qualcosa resta inspiegato ha
   un'uscita da un cattivo minimo che quella non aveva.
2. Lo stesso problema migliora cambiando solo come i pesi sono condivisi: il
   difetto non stava nella discretezza della struttura.
3. Una parte della dinamica — la ricorrenza — non ha paesaggio affatto (O§5).

E due cose la rendono seria.

1. Tutti gli aiuti noti per il paesaggio vengono dal continuo. Per il discreto
   ho un'analogia (l'abbondanza), non un risultato.
2. Un minimo sbagliato di questa dinamica è **coerente**: è un insieme di
   schemi che descrive bene ciò che ha visto, nel modo sbagliato. È il punto
   fisso sbagliato di A§2.5 e la «regione di mezzo» di D§2.3. Dall'interno non
   si distingue da quello giusto. Lo distingue solo ciò che viene da fuori:
   materiale nuovo, o un interlocutore.

L'ultima osservazione riporta a ciò che un sistema simbolico ha e un LLM no.
Un LLM esce dai cattivi minimi con la quantità. Un sistema articolato può
uscirne **perché qualcuno glielo dice**: una contraddizione detta è un caso
che allunga di colpo la lettura sbagliata, e — poiché la lettura è tracciata —
dice anche *quale* schema era di troppo. Può darsi che il corrispondente
discreto della scala non sia più materiale, ma **un interlocutore al momento
giusto**. È un'ipotesi; ma è l'unica risposta, fra quelle che ho, che non
chiede al discreto di avere ciò che ha il continuo.

---

## 8. Che cosa deciderebbe

In termini di concetti.

*A favore:* che in un dominio chiuso e ridondante una dinamica di questa forma
— lettura più corta, merito per ablazione, proposte dal residuo, crescita
abbondante — arrivi allo stesso insieme di schemi da partenze diverse; che la
proposta dal residuo basti a far uscire da un minimo in cui il solo
aggiustamento dei sostegni resterebbe.

*Contro:* che il paesaggio della lunghezza su insiemi di schemi abbia minimi
coerenti e sbagliati **anche** con abbondanza e con proposte dal residuo — che
le trecento partenze restino trecento; che il merito per ablazione, quando
molti schemi contribuiscono poco ciascuno (P3), risulti quasi nullo per tutti
e quindi non indichi niente.

L'ultimo punto è un pericolo specifico, e va detto. L'ablazione di *una* voce
in un sistema in cui molte voci fanno poco ciascuna può non cambiare quasi
niente: le altre compensano. Il merito di ognuna sarebbe piccolo, e la somma
dei meriti non renderebbe conto del tutto. La derivata non ha questo
problema, perché la somma delle variazioni infinitesime ricostruisce la
variazione. Per un sistema articolato servirebbe ablare **insiemi** di voci —
e gli insiemi sono troppi. È una difficoltà reale del §4, e non ne ho una
soluzione.

---

## 9. Che cosa questo documento cambia nei precedenti

- **A§2.2** (le quattro condizioni di risolvibilità): se ne aggiunge una,
  **C5 — direzione**: una sola quantità che ogni passo fa calare (§3).
- **C§6.2** (l'economia come criterio di permanenza): è promossa a **quantità
  della dinamica**. Non decide solo che cosa tenere: orienta ogni passo.
- **P9** (il residuo informativo): era la condizione perché il fallimento
  fosse utile. È di più: **il residuo è ciò che indica la mossa** (§5).
- **T§7.1** («merito lungo il percorso», lasciato in sospeso; ripreso in
  O§4.2 come «la traccia dà il percorso, non la ripartizione»): la
  ripartizione è l'ablazione (§4) — con la riserva del §8.
- **S§2.2** (il circuito di accoppiamento): è questa dinamica nel regime di
  sola ricorrenza (§6.1). Non è «il circuito di base» senza qualificazioni: è
  la sua metà che non ha paesaggio.
- **O§4.1** (ricorrere contro servire): la seconda sorgente, l'arresto, è la
  via d'ingresso di ciò che serve senza ricorrere (§5).
- **O§7** («il modo di arrivarci»): scomposto in *verso che cosa* e *come*.
  Sul primo la dinamica discreta e quella di un LLM coincidono; tutto ciò che
  resta è sul secondo, ed è una domanda sul paesaggio (§7).
- **`PRINCIPLES.md`**, il corollario sulle strutture secondarie, riceve una
  seconda ragione (§6.2).
- **D§7.1 → I§8.3 → O§7**: lo stesso punto esposto, ora ridotto a una frase
  (§7).

---

## 10. Fonti

Rilette in questa sessione:
- Friedman, *Greedy Function Approximation: A Gradient Boosting Machine*,
  Annals of Statistics 2001 — la stima come ottimizzazione nello spazio delle
  funzioni; ogni passo adattato al gradiente negativo.
  [projecteuclid.org/euclid.aos/1013203451](https://projecteuclid.org/euclid.aos/1013203451)
- Carroll e Charniak 1992, sull'induzione di grammatiche con trecento
  partenze casuali — da Klein e Manning 2002.
  [nlp.stanford.edu/pubs/klein2002induction.pdf](https://www-nlp.stanford.edu/pubs/klein2002induction.pdf)
- Kim, Dyer, Rush, *Compound Probabilistic Context-Free Grammars for Grammar
  Induction*, 2019 — da una recensione: l'unico cambiamento sostanziale è
  nella parametrizzazione.
  [recensione](https://medium.com/@ryancotterell/a-review-of-compound-probabilistic-context-free-grammars-for-grammar-induction-2cd24ad060cf)
- Chen et al. 2024 (A§9), sulla soppressione temporanea della soluzione
  semplice.

A memoria, non riverificate (per le prime due la ricerca non ha restituito
fonti): la lettura dei metodi additivi come discesa del gradiente in altri
autori; l'addestramento per lunghezze crescenti; la meccanica delle due
quantità, dall'interno e dall'esterno, nella riassegnazione dei pesi di una
grammatica; l'alternanza che non peggiora mai la verosimiglianza; i modelli
che conservano come unità i frammenti usati spesso; la fusione di categorie
guidata dalla probabilità a posteriori.

Dal progetto: `PRINCIPLES.md` (il corollario sulle strutture secondarie);
`MANTRA.md` (l'ablazione come prova: «togliere una condizione e vedere tornare
il difetto»); `docs/autocorrezione.md` §14 (CADRE: la riparazione come insieme
causale minimo, che è il merito per ablazione applicato alle riparazioni).
