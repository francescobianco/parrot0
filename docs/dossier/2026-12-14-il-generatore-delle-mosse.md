# 72. Il generatore delle mosse sulla IR borderless

> **Come modelliamo il generatore delle mosse sulla IR borderless, affinché possa enumerare anche le trasformazioni capaci di produrre strutture cognitive ancora inesistenti?**

**La mia proposta è rendere modificabile, dentro un'ipotesi, il legame
fra due usi dello stesso dato.** Dove oggi un circuito passa direttamente
un valore a un altro, la ricerca può aprire un posto e costruire ciò che
va in mezzo. Se una parte della costruzione serve ancora, il suo confine
dice quali argomenti deve avere la nuova relazione. La relazione entra
fra le mosse disponibili nel seguito del ramo. Può farlo prima di avere
un nome nella lingua di chi insegna.

F. ha precisato che **la scelta è l'uscita della ricerca**. Nella stessa
lista ordinata possono apparire passi che modificano punti diversi della
IR e passi che modificano il modo di formare le mosse successive.

Il caso guida è *A sundial consists of a flat plate and a gnomon*.
Il circuito che cerca ai due lati del verbo si ferma davanti a *of*.

| Lettura | Da dove cerco il soggetto | Da dove cerco l'oggetto |
|---|---|---|
| Diretta | *consists* | *consists* |
| Una variante generata | *consists* | *of* |

Se si spostasse tutto su *of*, si perderebbe il soggetto. La ricerca
deve poter provare entrambe le cose separatamente. La stessa libertà,
applicata al connettivo, permette poi di passare da una parola come
*and* a un'espressione con due estremi come *as well as*.

> **Statuto.** Proposta teorica e lettura statica a `cf85f59d`, sul
> profilo completo `agi`. Il risultato del §IV vale per quattro
> alternative con premesse esplicite. Il §VII precisa la famiglia di
> costruzioni enumerabile. Nessun turno eseguito. Le lettere nelle
> formule abbreviano relazioni e variabili. Le varianti delle frasi
> sono mie, salvo quando indico la fonte.

## I. Un posto che ancora non c'è

Nel [testo sulla meridiana](../../tests/fixtures/prose/ladder/r150.txt)
si legge *it consists of a flat plate and a gnomon*. Nel
[resoconto](../plans/lettura-della-prosa.md#L2746) alla domanda sulle
parti arriva soltanto «Flat plate». Il [capitolo 70](2026-12-14-dove-si-perde-lo-gnomone.md)
ha individuato più vie capaci di perdere una parte. Qui seguo la via
della coordinazione nella IR.

Prendo due ingressi di lavoro. Nel primo ho risolto *it*, separato la
relativa e lasciato alla fonte il limite «nel senso più stretto». Nel
secondo vario solo la coda.

- *A sundial consists of a flat plate and a gnomon.*
- *A sundial consists of a flat plate in the museum.*

In [`input_binary_assertion`](../../kb/core/input-structure.p0#L597)
il nodo del verbo si chiama `$RId`. Lo stesso valore identifica
l'operatore, serve a cercare il soggetto a sinistra e serve a cercare
il primo oggetto a destra. In una frase diretta il verbo è un punto
di partenza adatto per entrambe le ricerche.

```text
A float switch   controls   the sump pump
                     ↑
            cerca ai due lati
```

Nella meridiana, fra il verbo e il nome c'è *of*. La
[ricerca a destra](../../kb/core/input-structure.p0#L338) esclude
espressamente un'entità oltre una preposizione. Ha buone ragioni per
farlo. Se togliessimo quella condizione, considereremmo oggetti diretti
anche i nomi di molti complementi.

**Il limite della sola unificazione.** Finché si istanzia quella
clausola, due occorrenze della stessa variabile ricevono lo stesso
valore. Si può cambiare il valore mille volte. Il punto da cui cercare
a destra coinciderà sempre con quello da cui cercare a sinistra.
Per separare le due funzioni occorre poter variare **la condivisione**
fra le occorrenze. È una proprietà del circuito, prima ancora che della
frase. Altre clausole della KB fanno già distinzioni diverse. Il
problema è renderle disponibili qui.

## II. Come si forma una lista senza conoscere la mossa risolutiva

Una posizione contiene la IR del caso, l'impegno della domanda, le
letture con i loro sostegni, le ipotesi e le risorse residue. Vi si
possono consultare anche le regole della KB. Per ogni applicazione di
una regola si tengono distinte le sue variabili da quelle delle altre
applicazioni. Un indirizzo indica un'applicazione, la testa o una
premessa, e il cammino fino all'argomento. Due indirizzi possono così
riferirsi allo stesso valore e restare separatamente modificabili.

C'è un appiglio nei sorgenti. [`kb_clause` e `kb_clause_arg`](../../kb/core/clause-content.p0#L10)
espongono le strutture e le ripetizioni delle variabili. La
[forma canonica](../../src/kb.c#L2624) distingue una variabile da un dato
che le somiglia. [`effect_law`](../../kb/core/isolation.p0#L67) già
ricava il nome di una relazione leggendo una premessa in quella forma.
[`kb_derivation`](../../kb/core/derivation.p0#L9) espone dipendenze di
prove riuscite. Il [risolutore](../../src/kb.c#L3113) toglie dalla
pila i passi dei rami falliti. Per trovare anche il passo che **non
è riuscito** occorre leggere le premesse delle clausole, conservare i
legami parziali e registrare quali condizioni restano da soddisfare.
Una lista delle sole prove complete perderebbe proprio il caso di *of*.

Nel §I lo [stesso numero di variabile](../../src/kb.c#L3019)
si ritrova, fra gli altri, in questi tre indirizzi di una clausola.
`D` indica la sua identità. La numerazione delle variabili parte da
zero, quella dei posti da uno.

```text
kb_clause_arg(D, premise(4), cons(4,nil), var(3))    operatore
kb_clause_arg(D, premise(6), cons(3,nil), var(3))    cerca a sinistra
kb_clause_arg(D, premise(7), cons(3,nil), var(3))    cerca a destra
```

L'identità dell'applicazione si aggiunge a `D` quando si lavora su
un episodio. Si può così provare una variazione sulla settima premessa
di questa lettura senza estenderla a tutti gli usi della regola.

Propongo queste operazioni. Sono la parte del modello che fornisco io.

| Passo | Che cosa si enumera | Che cosa cambia nel ramo |
|---|---|---|
| Aprire | Ogni uso di un dato in una premessa positiva e ogni richiesta di un risultato | Si conserva la via attuale e si crea una variante con un posto libero per quell'uso |
| Collegare | Le relazioni leggibili nella KB e nella IR del ramo, provando gli argomenti che possono condividere un valore con il frammento | Ogni argomento può riprendere una variabile disponibile o introdurne una nuova. Rimangono visibili le condizioni da verificare |
| Richiudere | I modi di fornire al posto aperto un risultato compatibile per forma e contesto | Si possono proseguire le premesse rimaste in attesa, conservando l'ipotesi da cui dipendono |
| Rendere riusabile | I frammenti connessi della costruzione e i legami che attraversano il loro confine | Nasce una relazione locale che può partecipare a un'altra mossa |

**Come si trovano i punti di partenza.** Per ogni richiesta si prendono
le teste compatibili e si aprono le loro premesse, anche quando una
di esse rimane senza risposta. Nell'altro verso, ogni risultato della
IR può incontrare le premesse che lo accettano. Una nuova ipotesi
torna in questo secondo elenco con il proprio indirizzo. Si può così
arrivare a un uso che nessuno aveva chiesto di riesaminare. La
compatibilità della forma apre un ramo. Per sostenerlo occorrono
ancora gli altri legami, nello stesso caso.

Si può aprire anche il risultato di un gruppo di premesse positive.
Se si conserva il gruppo e si aggiunge una condizione, si ottiene
una lettura più stretta. Se si cerca una seconda via che fornisca
quei risultati, nasce un'ipotesi distinta, da giudicare con prove
proprie. Un posto usato altrove deve rimanere accessibile. È la
differenza fra controllare meglio una parola già riconosciuta e
provare a leggere un'intera espressione al suo posto.

**Come enumerare davvero.** Per ogni forma di relazione osservabile si
prende una copia con variabili fresche. Si provano tutte le
identificazioni fra i suoi posti e i posti già esposti, comprese le
ripetizioni. Almeno un legame deve raggiungere il frammento in crescita.
Si conservano anche i passi che lasciano un posto in attesa. Un nuovo
indirizzo locale basta per il posto ancora senza nome. I nomi delle
variabili si numerano per prima apparizione, così inventarne uno diverso
non produce un'altra mossa.

Per esempio, con `T` e `V` disponibili, una relazione a tre posti può
comparire come `(T,V,Z)`, `(T,Z,V)`, `(V,T,Z)` e nelle altre disposizioni.
`Z` può essere ancora libero. Quando il primo schema incontra il fatto
che un certo token segue `V` nel turno `T`, quel token dà un valore a
`Z`. Al passo successivo **ogni relazione che possa usare quel nodo**
ha una nuova occasione di entrare nella lista.

Quante disposizioni ci sono per quella sola forma? Tengo distinti
`T` e `V`, senza costanti e prima dei controlli di tipo. Otto usano
solo i due posti noti. Dodici hanno un unico posto nuovo, perché
scelgo quale dei tre è nuovo e ho due scelte per ciascuno degli
altri. Altre dodici hanno un solo posto noto, perché scelgo la sua
posizione, il suo valore e se i due posti nuovi coincidano. Tre
posti tutti nuovi non toccherebbero il frammento. **Sono già 32
disposizioni per una relazione.** Qui si capisce l'utilità di un
ordine ricavato dalle clausole.

Per il conto del §VII basta ordinare per costo cumulato crescente,
poi per una preferenza appresa e infine per indirizzo. Ogni passo
costa almeno un'unità, anche dare un altro nome a qualcosa. A pari
costo si possono visitare prima i legami delle prove parziali e i
frammenti già incontrati. L'ordine di visita si può insegnare.
Per escludere una via serve una ragione ulteriore. È possibile
assegnare un solo passo al richiamo di un frammento già disponibile,
contando separatamente quanto costa verificarlo sul caso. Quella
preferenza cambia con la conoscenza.

**Che cosa resta protetto.** Si esplorano descrizioni di letture.
Una variante porta una propria identità. Il fatto che possa fornire
gli argomenti attesi da una regola autorizza a costruire una copia
ipotetica del seguito. Le asserzioni, i ritiri e le azioni restano
fuori da questa enumerazione di letture. Ogni impiego reale richiede
i suoi titoli. Le condizioni negative e i vincoli di condotta non si
cancellano per far riuscire una prova.

## III. Una relazione nuova, argomento per argomento

Riparto dalla clausola del §I. `T` è lo scope, `L` la lingua, `R` la
relazione, `V` il nodo dell'operatore. Lingua, ordine consentito, forza
dell'enunciato, operatore e controllo sul passivo restano quelli delle
[prime cinque premesse](../../kb/core/input-structure.p0#L600).
Nel ramo in esame la relazione è `consist` e `V` è l'occorrenza di
*consists*. Sono valori della lettura ipotizzata. Il generatore
considera anche gli altri operatori offerti dalla IR.

Apro un uso di `V`. Mostro una sequenza generata e alcune rivali.
Gli ingressi di questa sequenza si trovano già nella KB.

| Frammento aggiunto | Che cosa diventa disponibile | Un'alternativa che resta in gara |
|---|---|---|
| [`input_node_next(T,V,Z)`](../../src/code.c#L284) | `Z` è l'occorrenza di *of* | Usare il vicino precedente. Oppure lasciare `V` al suo posto |
| [`input_node_atom(T,Z,P)`](../../kb/core/input-structure.p0#L110) | `P` vale `of` | Si può già provare `Z` senza esaminare la parola |
| [`preposition(P)`](../../kb/core/grammar.p0#L204) | Una classe a cui appartiene la parola | Altre classi possono valere sullo stesso token |
| [`verb_particle(R,P)`](../../kb/core/english-grammar/predication.p0#L580) | C'è un sostegno che lega proprio quel verbo a quella parola | La sola appartenenza alle preposizioni darebbe una regola più larga |

Perché fra tante relazioni entra proprio l'ultima? `R` e `P` sono
entrambi disponibili. Fra i predicati a due posti si incontrano quelli
che hanno una riga con quei due valori. La KB contiene anche
[`verb_particle(consist,in)`](../../kb/core/english-grammar/predication.p0#L621).
Nel secondo ingresso *in* è davvero presente. Se si cercassero le
parole nell'intera frase, perfino la coppia verbo e particella
ammetterebbe l'aggancio sbagliato. Qui `P` deve provenire dallo
**stesso** `Z` trovato subito dopo `V`. Questo esclude quell'aggancio.

### Una via breve che si ricava dalle clausole

Come poteva apparire fra le prime proposte una sequenza di quattro
passi? Propongo una preferenza generica. Si raccolgano le coppie di
premesse positive consecutive che ricorrono con gli stessi legami
fra le variabili, anche se cambiano i nomi. Quando la terza premessa
esamina gli stessi posti, si provino i predicati incontrati in quella
posizione, mantenendo il seguito di ciascun frammento. Si possono
enumerare tutte le coppie senza aver scelto un verbo o una parola.

Ecco un gruppo. Abbrevio le prime due premesse con `N` e `A`.

```text
N(T,V,Z) ∧ A(T,Z,P) ∧ adverbial_particle(P) ∧ verb_particle(R,P)
N(T,V,Z) ∧ A(T,Z,P) ∧ preposition(P)        ∧ input_nearest_entity_after(T,L,Z,E)
```

La [prima sequenza](../../kb/core/input-structure.p0#L490) entra
nel riconoscimento di un operatore composto. La seconda compare nella
[domanda](../../kb/core/input-structure.p0#L826) e
nell'[asserzione](../../kb/core/input-structure.p0#L1470).
Qui `N` è `input_node_next` e `A` è `input_node_atom`. Nei sorgenti
`.p0` versionati sotto `kb/` conto dodici occorrenze consecutive di
`N(T,V,Z), A(T,Z,P), K(P)`, a meno dei nomi delle variabili e
ignorando i commenti. Ne risultano otto scelte per `K`.

| Controllo sul valore di `P` | Occorrenze nei sorgenti |
|---|---|
| `passive_agent_marker` | [3](../../kb/core/input-structure.p0#L752) |
| `adverbial_particle`, `preposition` | [2](../../kb/core/input-structure.p0#L492) e [2](../../kb/core/input-structure.p0#L826) |
| `definite_article`, `passive_auxiliary` | [1](../../kb/core/input-structure.p0#L453) e [1](../../kb/core/input-structure.p0#L768) |
| `clause_inverter`, `question_word`, `gap_np_word` | [1](../../kb/core/grammar.p0#L4087), [1](../../kb/core/grammar.p0#L4124) e [1](../../kb/core/grammar.p0#L4182) |

Con il seguito della prima riga, una delle sette sostituzioni dà
esattamente le quattro premesse cercate. `T,V` si collegano al nodo
dell'operatore e `R` alla radice che la
[lettura semplice](../../kb/core/input-structure.p0#L478) riceve
dalla forma. Anche questi abbinamenti sono fra quelli del §II.
Il controllo su *of* riesce per la voce `preposition(of)`.
Il conto riguarda questo gruppo nei testi, non l'intera lista di
mosse in una posizione. Ho scelto io la preferenza per i frammenti
ripetuti. Il semplice conteggio metterebbe al primo posto un
marcatore del passivo.

Si trasferisce un pezzo di descrizione, senza attribuirgli le
conclusioni delle due regole di origine. Per esempio, da *consists of*
non abbiamo ricavato un operatore composto come *steps down*. La
vecchia regola e le sue protezioni restano in vigore.

### Come si ricava la firma della nuova relazione

Suppongo ora che il resto della lettura riceva `Z` e conservi `V` per
identificare il verbo. Traccio un confine intorno alle quattro righe.
`T`, `V`, `R` e `Z` sono usati sia dentro sia fuori. `P` è usato solo
dentro. Si ottiene la definizione seguente.

```text
u(T,V,R,Z)  ⇔  esiste P tale che
               input_node_next(T,V,Z)
             ∧ input_node_atom(T,Z,P)
             ∧ preposition(P)
             ∧ verb_particle(R,P)
```

`u` è un indirizzo provvisorio. Per un frammento `F` si espongono le
variabili di `F` che compaiono anche nel resto della costruzione o
fra gli ingressi e i risultati richiesti. Le altre sono esistenziali.
Nessuno ha dovuto riservare una cella
«fine del verbo con particella» né fissarne l'arietà. Se un altro
seguito dovesse leggere anche `P`, a quel confine andrebbe esposto
anch'esso, eventualmente dentro un termine composto.

**Perché la sostituzione conserva le soluzioni.** In una congiunzione
positiva, una soluzione del frammento intero fornisce i valori al
confine e un testimone per le variabili interne. Viceversa ogni riga
della relazione ottenuta ha un testimone interno. Se il resto usa
quella stessa riga, il testimone completa la soluzione perché nessuna
altra variabile interna è usata fuori. Questo vale per l'insieme dei
risultati. Per spiegare o ritirare una lettura occorre conservare anche
i sostegni alternativi della riga. Non segue che la prima modifica a
`V` fosse corretta. È il riuso della costruzione che abbiamo giustificato.
Riordinare effetti, negazioni o conteggi attraverso un taglio simile
richiederebbe una dimostrazione ulteriore.

## IV. Quale dei due usi si deve spostare?

La nuova relazione fornisce `Z`. I due usi nelle
[ricerche di vicinanza](../../kb/core/input-structure.p0#L329) possono
ora ricevere ciascuno `V` oppure `Z`. Si ottengono quattro disposizioni.
Tengo fermi il nodo dell'operatore e le altre premesse. Chiedo per
ora **un soggetto e un primo oggetto sostenuti insieme**.

Fisso le condizioni del conto. *A sundial* finisce subito prima di
*consists*. La prima entità dopo *of* comincia con *a* ed è
*a flat plate*. Suppongo una sola lettura per ciascun gruppo,
senza entità interposte né sovrapposte. Il verbo
è una parola piena che [`unread_word_between`](../../kb/core/input-structure.p0#L356)
rileva se cade nell'intervallo. Sono disponibili le letture nominali
indicate. Le due code non cambiano queste premesse.

| Visita | Cercare a sinistra di | Cercare a destra di | Soggetto | Primo oggetto |
|---|---|---|---|---|
| 1 | `V` | `V` | meridiana | bloccato da *of* |
| 2 | `Z` | `V` | bloccato da *consists* | bloccato da *of* |
| 3 | `Z` | `Z` | bloccato da *consists* | piastra |
| 4 | `V` | `Z` | meridiana | piastra |

A sinistra di `Z` si attraversa il verbo. A destra di `V` si attraversa
la preposizione. Solo la quarta disposizione evita entrambi gli ostacoli.
**Entro queste quattro possibilità la ricerca determina quale uso
cambiare.** Ho mostrato la variante utile per ultima. Invertendo
l'ordine, la prima prova basta se l'impegno è trovarne una. Per
affermare che è unica occorre ancora escludere le altre tre.

Per confrontare gli ordini parto da `u` già disponibile. Assegno
entrambi i posti in ogni riga e conto una visita per riga completa.
Se il bilancio consente di esaminare due righe intere, nell'ordine
scritto la risposta rimane aperta, in quello inverso si trova una
soluzione. Se si è già fissato `Z` a sinistra e la prova di blocco
vale per ogni prosecuzione ammessa, si possono potare insieme le righe
2 e 3. Se un nuovo ramo cambia l'analisi di *consists*, quella prova
va riesaminata. Il costo in righe qui non comprende il lavoro per
generare `u`.

**Che cosa accade allargando la lista?** Nel secondo ingresso ammetto
come terzo punto di partenza `J`, il nodo di *in*. Suppongo che
*the museum* sia la sola entità successiva e che la piastra finisca
subito prima di *in*. Da `J` si trovano a sinistra la piastra e a
destra il museo. Nelle nove coppie possibili, quattro riempiono
entrambi i posti.

| Sinistra e destra | Risultato delle due ricerche di vicinanza |
|---|---|
| `V,Z` | meridiana, piastra |
| `V,J` | meridiana, museo |
| `J,Z` | piastra, piastra |
| `J,J` | piastra, museo |

Perfino imponendo il soggetto della domanda ed escludendo coppie
ripetute resterebbero le prime due. La prova di adiacenza del §III
esclude la seconda, dove neppure `verb_particle` bastava. La prova
di unicità sulle quattro righe iniziali dipendeva dal modo in cui
erano state generate.

**Di chi è la distinzione?** Nella KB c'è già una
[lettura preposizionale](../../kb/core/input-structure.p0#L1462)
che cerca a destra della preposizione. Restituisce una coppia di
`entity` dentro `input_semantic_frame`. La coordinazione attende invece
`input_binary_assertion` con lingua e nodo del verbo. Inoltre quella
via controlla la presenza di altri operatori. Anche
[*plate*](../../kb/core/english-grammar/verbs.p0#L1520) può essere
verbo, oltre a *casts* nella relativa originale. La tabella non
presuppone il successo di quella via. Parte dalla clausola diretta
e ne conserva i vincoli. La novità locale è poter fornire alla
coordinazione **una variante collegata alla particella che conserva
l'identità del verbo**. La lettura preposizionale esistente rimane
una rivale da confrontare, con le sue cautele.

## V. La mossa successiva sa usare ciò che è appena nato?

La quarta riga rende disponibile nel ramo una relazione fra lo scope,
la lingua, l'operatore con il suo nodo e i due ruoli con i loro nodi.
Chiamo `b` questa variante. Il risultato ha la forma attesa dalla prima
premessa di [`input_binary_object_coordination`](../../kb/core/input-structure.p0#L610)
e dalla [proiezione sui ruoli](../../kb/core/input-structure.p0#L623).
È sufficiente confrontare la forma prodotta con le premesse leggibili
nella KB per enumerare **entrambe** le continuazioni. In ciascuna copia
il posto della premessa diretta è coperto dall'ipotesi `b`. Il seguito
ne eredita la dipendenza.

1. La prima continuazione cerca una [congiunzione](../../kb/core/input-structure.p0#L516)
   dopo la piastra e un'entità diversa dopo la congiunzione. Nella
   prima variante trova *and* e *a gnomon*. Conservo il nodo della
   congiunzione. La [proiezione della coppia](../../kb/core/input-structure.p0#L976)
   offre due proposizioni candidate con lo stesso soggetto e la
   stessa relazione.
2. La seconda continuazione offre la piastra come oggetto. Con questo
   valore si può già interrogare [`input_complement_of`](../../kb/core/input-structure.p0#L1241).
   Suppongo gli intervalli indicati, uno spazio dopo *plate* e la
   prima entità seguente con il suo articolo. Nella seconda variante
   si ottiene `pp(in,museum)`. La KB classifica
   [*in* fra le preposizioni di luogo](../../kb/core/grammar.p0#L826).
   L'aggancio alla piastra, all'esemplare o all'intera descrizione
   resta da giustificare.

### Risalire dalla domanda

Per stabilire **quale richiesta riaprire**, confronto le proiezioni
della lettura prima e dopo la coda. Una proiezione si può ricavare
dalla [domanda storica](../../tests/fixtures/prose/ladder/r150.q#L2),
*What does a sundial consist of?* Suppongo disponibili il nodo di
*what*, il soggetto e l'operatore nell'ordine indicato, con i controlli
della [clausola `qsr`](../../kb/core/input-structure.p0#L636)
soddisfatti. [`what` ammette il ruolo di oggetto](../../kb/core/grammar.p0#L4437).
Dopo *consist* resta *of*, senza entità. La clausola lascia
`object(missing)`. La [lettura del quadro](../../kb/core/input-structure.p0#L1266)
cerca allora `semantic_binding(binary(consist),sundial,object(X))`.
`X` indica che cosa confrontare fra le due letture. Per la copia
ipotetica considero i valori che le proposte potrebbero offrire a
quella richiesta. Nessun legame viene scritto in memoria.

Si può percorrere il collegamento anche a ritroso. Fra le clausole
che descrivono una [scrittura di `semantic_binding`](../../kb/core/input-structure.p0#L1182)
si incontra `input_assertion_store`. La sua
[prima premessa](../../kb/core/input-structure.p0#L1165) ritrova
una proposizione con `roles(subject(sundial),object(X))`. Cercando
chi fornisce proposizioni di quella forma si torna alla coppia
della riga 976 e alla [lettura del secondo oggetto](../../kb/core/input-structure.p0#L629).
Da entrambe si arriva alla coordinazione e di lì alla clausola del
§I. Così una domanda sul posto `X` può condurre alla premessa
che lo rende irraggiungibile. Le descrizioni delle scritture si
usano qui soltanto per ricavare le forme da cercare.

Il quadro non conserva *of*. Richiamando `u` anche sul verbo della
domanda si ritrova il nodo di *of*. Per confrontare le particelle
dei due turni si possono **riaprire le due definizioni** e far
coincidere i loro `P`, tenendo distinti i nodi e gli scope.
È esattamente il caso del §III in cui un posto interno diventa
necessario fuori. Il confronto scarta *in* come corrispondenza
letterale. Un'eventuale parafrasi avrebbe bisogno di un'altra prova.

L'ordine delle parole da solo non dà la richiesta di **tutte** le
parti. Questo impegno viene da me. Per il luogo assumo la domanda
«Quale luogo è nominato?» e guardo i complementi candidati di luogo.
La KB distingue anche la [lettura di un complemento](../../kb/core/input-structure.p0#L1359)
legato a un determinato soggetto e oggetto.

| Coda aggiunta | Variazione degli oggetti candidati | Variazione dei complementi candidati |
|---|---|---|
| *and a gnomon* | Compare `gnomon` | Nessuna su questa via |
| *in the museum* | Nessuna su questa via | Compare `pp(in,museum)` |

Le quattro caselle della [nota sulla ricerca profonda](2026-12-14-ricerca-profonda.md)
si ottengono ora confrontando due letture. Lì avevo dato io la tabella.
Qui la differenza fra le code viene dalle premesse. «Quale luogo è
nominato?» e «Dov'è la meridiana?» rimangono richieste diverse.

### Un secondo spostamento del confine

Sostituisco *and* con *or*. La
[classe usata dalla regola](../../kb/core/lexicon.p0#L1009) comprende
entrambe le parole. Il circuito appena costruito proporrebbe ancora
la coppia. La [proiezione](../../kb/core/input-structure.p0#L976)
riceve `cue($CId)` e lascia cadere quell'identificatore. Ridotta ai
due nomi, la rappresentazione delle due frasi sarebbe la stessa.

Il generatore può fare un'altra cosa **prima** della proiezione. Fra
le relazioni che toccano lo stesso nodo `C` della coordinazione
c'è [`grammatical_cue`](../../kb/core/english-grammar/reading.p0#L190).
Il suo primo argomento è `input(T)`. Per un connettivo di una parola
l'intervallo è `span(C,C)`. Si possono enumerare il tipo di indizio e il
suo valore. Le [letture inglesi](../../kb/core/english-grammar/constructions.p0#L116)
e le [loro proprietà](../../kb/core/english-grammar/function-words.p0#L1209)
danno fra gli altri questi risultati.

| Occorrenza in `C` | Tipo | Valore `K` | Un seguito disponibile |
|---|---|---|---|
| *and* | `coordination` | `conjunction` | Confrontare l'ipotesi distributiva con quella collettiva |
| *or* | `coordination` | `alternative` | [`construction_commitment(alternative,disjunctive)`](../../kb/core/english-grammar/constructions.p0#L570) |

Il legame aggiunto è fra **quella coppia e la forza del suo connettivo**.
Nella descrizione nuova anche `K` attraversa il confine. Se l'impegno
è disgiuntivo, l'ignoto può opporre il caso in cui vale solo la prima
parte o solo la seconda. Concluderle entrambe sarebbe ingiustificato.
La disgiunzione da sola non esclude che valgano entrambe. Per *and*
assumo qui che ciascun nome sia una voce dell'elenco delle parti.
La frase «la meridiana è costituita dalla sola piastra» non ne segue.
Conviene conservare il gruppo anche quando si risponde per voci.
La KB stessa segnala
[relazioni collettive](../../kb/core/input-structure.p0#L987) per cui
quella conclusione sarebbe azzardata.

La composizione è una proposta. La [via che cerca una costruzione](../../kb/core/english-grammar/reading.p0#L279)
ammette tre tipi di indizio, fra cui non c'è `coordination`. E
[`commitment_at`](../../kb/core/english-grammar/reading.p0#L266)
interroga `commitment_policy`, distinto da `construction_commitment`.
Sono gli argomenti esposti dalla prima mossa a rendere enumerabile
la nuova combinazione. Stabilire che l'indizio abbia portata proprio
sulla coppia richiede ancora un controllo. In *or rather* la KB
riconosce anche [una riformulazione](../../kb/core/english-grammar/constructions.p0#L144)
che comincia nello stesso punto e finisce più avanti.

### Quali sono davvero i due termini?

Nell'originale, dopo *and a gnomon* c'è *which casts a shadow onto
the dial*. La [condizione d'ordine](../../kb/core/input-structure.p0#L620)
ammetterebbe anche *a shadow* se fosse disponibile come entità nello
stesso scope. Fra le relazioni con posti collegabili a `T,L,C`
si ritrova `input_nearest_entity_after(T,L,C,entity(Y,B))`. Facendo
coincidere `Y,B` con il nodo e il nome del secondo oggetto, il
generatore ottiene un controllo in più. Con le due entità lette,
[l'entità interposta](../../kb/core/input-structure.p0#L326) basta
a escludere l'ombra. Lo gnomone supera il controllo se comincia
subito dopo la congiunzione.

Questo ragionamento dipende da come è stata letta la relativa.
Il [lettore di prosa](../../src/brain/99-registry.c#L7589) può
averla già separata. Se la ricevuta dello gnomone cade, cade anche
questa ragione di escludere l'ombra. Altri ostacoli possono ancora
escluderla. E in *a flat plate and a gnomon and a dial* la vicinanza
al primo *and* trova soltanto lo gnomone. Resta da capire se e come
proseguire l'elenco. Il criterio ha risolto un confronto locale.

**Una rivale che merita di essere seguita.** Anche
[`coord_proposition`](../../kb/core/input-structure.p0#L1027) usa
`V` due volte. Provo `Z` nel posto da cui
[`coord_object`](../../kb/core/input-structure.p0#L996) cerca
l'elenco. La [costruzione aggettivale](../../kb/core/input-structure.p0#L842)
fa già partire quella ricerca da una preposizione. Il vincolo di
raggiungibilità può ora includere lo gnomone. Ma nel tragitto da
*of* allo gnomone il controllo `unread_word_between` incontra
*plate*. Se vale la [lettura verbale della forma base](../../kb/core/grammar.p0#L2201)
e la parola non è funzionale, fallisce `bare_noun_candidate` e
l'elenco si ferma, anche se la piastra figura fra le entità lette.
Il controllo dal nodo della congiunzione, invece, comincia oltre
*plate*. Due mosse che sembravano fare lo stesso lavoro hanno
conseguenze diverse per una ragione leggibile nella KB.

### Se si trovano due valori, quanti arrivano alla memoria?

La compatibilità delle forme appena ricostruita non basta a dire
che i due valori percorrano insieme la via di ritorno. Ci sono due
passaggi distinti nei sorgenti.

- Nel [lettore di `current_prose`](../../src/brain/30-generation-reading.c#L3181)
  si chiede un risultato di `input_assertion_bundle`. Fra le
  [clausole ammesse](../../kb/core/input-structure.p0#L1152) c'è
  la coppia di `input_assertion_coordinated`. **Un risultato può
  essere una lista di due proposizioni.**
- Nel [turno di dialogo](../../src/brain/99-registry.c#L6035)
  [l'osservazione](../../kb/core/input-structure.p0#L886) può
  [registrare entrambe le letture](../../kb/core/input-structure.p0#L915)
  se differiscono solo nell'oggetto e soddisfano i
  [controlli sull'insieme](../../kb/core/input-structure.p0#L923).
  [Dopo la risposta](../../kb/core/input-structure.p0#L1218) si
  chiede `input_recorded_bundle`. La [regola per l'elenco](../../kb/core/input-structure.p0#L1034)
  cerca di nuovo gli oggetti da `V` con `coord_proposition`. In
  questa ricerca *of* è ancora in mezzo.

Suppongo che nel secondo percorso siano stati registrati soltanto
quei due quadri, che nessuna regola per gruppi riesca, che la
[registrazione semantica sia ammessa](../../kb/core/input-structure.p0#L1206)
e che il primo tentativo di scrittura riesca.
La [clausola rimasta](../../kb/core/input-structure.p0#L1145)
offre **due soluzioni, ciascuna con una sola proposizione**. Il
[registro](../../src/brain/99-registry.c#L4121) fa una domanda
booleana per quel compito. [`kb_query`](../../src/kb.c#L6432)
[si ferma al primo successo](../../src/kb.c#L3566). In questa
chiamata arriva alla scrittura una sola delle due. Il conto non
stabilisce quale arrivi né esclude che altre vie scrivano entrambe.
Non attribuisce a questa causa la risposta storica.

Qui il generatore ha un altro posto da aprire. La KB sa già
[rileggere le proposizioni registrate](../../kb/core/input-structure.p0#L1033)
e per [l'aggettivo](../../kb/core/input-structure.p0#L1040) le
raccoglie per predicato. Fra le composizioni candidate c'è chiedere
le proposizioni registrate con lo stesso operatore e soggetto,
conservando il legame della coppia al connettivo prima che vada perso.
Una disgiunzione e due letture rivali dello stesso sintagma potrebbero
dare gli stessi due valori. Senza la prova di appartenenza a un unico
elenco, raccoglierli e affermarli insieme sarebbe arbitrario.
La costruzione del frammento che riconosce le due righe è positiva.
Giustificare la completezza della raccolta richiede anche il controllo
dei [risultati troncati](../../kb/core/derivation.p0#L54).

## VI. Lo stesso generatore su una parola rimasta nell'archivio

Nel [banco su *sump pump*](../../tests/p0t/language/l2_reading_choices.p0t#L12)
il maestro corregge una lettura precedente. Qui la relazione cercata
nel §III non si attiva. Dopo *controls* c'è *the*, che non soddisfa
la condizione di preposizione. La via diretta può quindi restare in
gara. Il [capitolo 71](2026-12-14-il-confine-mobile.md) ricavava cinque
mosse date due ricevute e i token. **Che cosa resta di quei dati al
turno della correzione?**

All'[inizio del turno seguente](../../src/brain/99-registry.c#L8407)
il [registro](../../src/brain/99-registry.c#L8219) copia le righe
dichiarate di turno sostituendo [il primo argomento](../../src/brain/99-registry.c#L8145).
Considero un turno ancora conservato e una copia entro i limiti del
registro.

| Informazione | Titolo per ritrovarla sotto `turn_N` |
|---|---|
| Nodo, superficie, adiacenza e quadro registrato | [`turn_scoped`](../../kb/core/discourse.p0#L436) |
| Confine scelto e revisione, se presenti | [`reading_choice` e `reading_revision`](../../kb/core/reading-choices.p0#L12) |
| Entità osservate, se presenti | [`input_entity_cached`](../../kb/core/input-structure.p0#L319) |
| Parola del token usata da [`input_node_atom`](../../kb/core/input-structure.p0#L110) | [`input_node_word(Id,Scope,Word)`](../../src/code.c#L255) ha lo scope al secondo posto e non figura nella lista di copia |

Questo spiega perché [dire che cosa si è letto](../../kb/core/reading-choices.p0#L289)
può ancora avere un sostegno mentre la
[proposta di estensione](../../kb/core/reading-choices.p0#L102)
chiede un dato che questa copia non porta. Nella via esaminata, se
manca la parola sotto `turn_N`, `reading_word_token` non produce il
candidato. È una previsione sulla via. Il banco descrive il risultato
atteso, e da questa lettura non si deduce l'esito di un'esecuzione.

### Ricostruire un risultato mancante

Apro la richiesta di una parola per uno scope e un nodo. Un indizio
per l'ordine di visita viene dalle due clausole di
[`ir_token`](../../kb/core/english-grammar/reading.p0#L177).
Entrambe restituiscono nodo, parola e intervallo. La prima, per un
ingresso, domanda la parola che qui manca. La seconda, per un
documento, [la ricava](../../kb/core/document-structure.p0#L88)
da un testo quotato mediante `span_atom`. Dunque fra le produzioni
dello **stesso posto** compare già il passaggio da testo a parola.
Si può tentare il passaggio sul nodo di ingresso, lasciando intatta
la provenienza dei due testi.

Come per `u`, considero le relazioni con posti collegabili. La
[superficie del nodo](../../src/code.c#L238) dà un testo quotato
`Q`. [`span_atom`](../../kb/core/conditional-plans.p0#L77) ne dà
l'atomo `W`. Il nodo permette di restringere la proposta ai token.
Il confine lascia esposti `T,I,W` e rende locali gli altri valori.

```text
w(T,I,W)  ⇔  esistono Q, Parent, Range tali che
             input_node(T,I,node(token,token,Parent),Range)
           ∧ input_node_surface(T,I,Q)
           ∧ span_atom(Q,W)
```

Anche una frase intera ha una superficie. Senza il controllo sul
tipo di nodo, il generatore potrebbe trattarla come una parola.
Una prova che separa le due varianti è un nodo di sintagma con
superficie convertibile, per esempio un sintagma di una sola parola.
Solo quella senza il controllo restituisce una riga per quel nodo.
C'è qui un criterio indipendente per controllare `w`. Sul turno
corrente il [produttore](../../src/code.c#L249) usa proprio il livello
token e la conversione `span_atom` sulla stessa superficie. Per i
token pubblicati una volta con successo e copiati fedelmente, con
conversione univoca e invariata, `w` restituisce la parola originaria.
La novità è il percorso di recupero nell'archivio. Il contenuto
recuperato era già presente nella superficie.

### Come ritrovare anche le due operazioni del capitolo 71

[`input_node_range`](../../kb/core/input-structure.p0#L78) legge una
`reading_revision` se presente. Cercando nelle clausole le descrizioni
di effetti con quella forma si incontrano
[`before`](../../kb/core/reading-choices.p0#L132) e
[`through`](../../kb/core/reading-choices.p0#L148). Le loro premesse
contengono rispettivamente `reading_boundary_proposal` e
`reading_extension_proposal`. Si possono leggere quei termini come
dati senza eseguire le scritture. Ciò suggerisce quali risultati
provare a produrre e conserva il vincolo che una revisione reale
richiederebbe una decisione ulteriore.

In entrambe le proposte [`reading_unique_token`](../../kb/core/reading-choices.p0#L77)
conta le occorrenze della parola. La relazione sotto il conto,
`reading_word_token`, può anche fornirla prima del conto. Nella copia
ipotetica alimento con `w` sia l'enumerazione sia il controllo di
unicità. Lasciando libera la ricevuta, nelle condizioni del §III
del 71 si ritrovano le tre chiusure e le due estensioni. Sulla lettura
`the sump` l'estensione candidata termina a 37, subito dopo *pump*.

Usando la stessa ricostruzione anche in
[`token_in_span`](../../kb/core/input-structure.p0#L226), si può
[formare il nome dal nuovo intervallo](../../kb/core/reading-choices.p0#L107)
e confrontare `sump_pump`, quando la coda viene conservata, con la
[voce già letta](../../kb/wiki/deep-memory.p0#L29). L'esistenza di un
composto in un'altra fonte è un indizio. Il fatto che sia proprio
l'oggetto di *controls* in questa occorrenza richiede altro sostegno.
Una ripetizione di *pump* nello stesso scope farebbe cadere l'unicità
anche dopo il recupero. I due impedimenti bloccano entrambi
l'estensione fino a *pump*. Solo la mancanza di tutte le parole
bloccherebbe per la stessa ragione anche le altre quattro proposte.

## VII. Fin dove arriva la garanzia di enumerazione

**Proposizione.** Fissati una posizione finita e un insieme finito di
forme di relazioni consultabili, si può enumerare ogni frammento finito
di relazioni positive collegate per variabili a uno dei posti di
partenza. Si ammettono più usi della stessa relazione. La forma dei
termini utilizzabili in un singolo passo è limitata a una famiglia
finita. Le costanti vengono dalla posizione o dalla conoscenza
consultabile a quella posizione. Qui si conta la generazione delle
descrizioni, a conoscenza fissata per la durata del conto.

**Costruzione.** Per ciascun posto si conserva la variante invariata e
si apre una variante da completare. A ogni profondità si aggiunge una
relazione che abbia almeno un posto in comune con quanto costruito.
Con `n` variabili disponibili e `k` posti variabili nella nuova forma,
bastano al più `(n + k)ᵏ` assegnazioni prima dei controlli, perché
nessuna applicazione può richiedere più di `k` nuove variabili.
Le costanti e i termini fissi sono già nella forma scelta. La lista è
finita a ogni passo. Si può anche richiudere sui valori esposti,
oppure raccogliere un sottoinsieme connesso e farne una relazione
accessibile per il seguito. Anche queste scelte sono finite.

Preso un frammento della famiglia, si parte da un suo punto di
contatto. Finché rimangono relazioni da aggiungere, la connessione
garantisce che almeno una tocchi la parte già percorsa. Fra le
assegnazioni ci sarà quella che mantiene le condivisioni e introduce
le variabili ancora assenti. Ripetendo il passo si ottiene il
frammento, a meno dei nomi locali. La stessa costruzione si applica
a una sequenza finita di definizioni che usano quelle precedenti.
Ogni passo costa almeno uno e ha un numero finito di successori.
Entro un costo fissato c'è quindi un numero finito di cammini.
Se il bilancio continua a crescere, l'ordine per costo raggiunge
ogni descrizione di costo finito. Occorre che una verifica che
non termina possa cedere il passo alle altre.

**Il risultato è relativo.** L'enumerazione può costruire un percorso
nuovo fra osservazioni disponibili. Se due situazioni danno gli stessi
dati a ogni osservazione accessibile e differiscono nella risposta
richiesta, ciascun passo riceve gli stessi ingressi nelle due. Per
induzione anche il nuovo circuito dà lo stesso risultato. Occorre
poter incontrare un'evidenza ulteriore o dichiarare l'incertezza.
Il §VI funziona perché la superficie era rimasta. Se fossero sparite
anche tutte le fonti che distinguono due parole, la nuova relazione
non potrebbe recuperare quella giusta.

La proposizione non dà un tempo praticabile, la correttezza semantica
delle varianti o la completezza per programmi arbitrari. Le negazioni
già presenti nei lettori sono controlli da rivalutare nel loro contesto.
Un controllo interrotto rimane aperto. Il conto positivo non garantisce
che tutte le regole della KB abbiano un unico stato fermo.

## VIII. Che cosa cambia per la prossima ricerca?

Il [formato unico](2026-11-15-formato-unico.md) consentiva di
specificare e generalizzare. Qui aggiungo una libertà esplicita nella
ricerca. Si può **mettere in discussione una condivisione** anche prima
di aver visto due esempi che suggeriscano come sostituirla. Il prezzo
è aumentare il numero di alternative. Il [capitolo 65](2026-12-13-la-dimensione-che-mancava.md)
enumerava singole relazioni e il [66](2026-12-13-la-fila.md) proponeva
due composizioni. Il criterio del §VII ammette anche frammenti con più
connessioni simultanee, come il vincolo che lega `Z` alla posizione e
la sua parola alla relazione `R`.

È importante distinguere tre risultati.

- **Una nuova disposizione.** Nel §IV si separano due funzioni prima
  svolte dalla stessa occorrenza. La scelta vale nelle quattro
  alternative considerate.
- **Una nuova operazione disponibile.** Dopo il §III, `u` si può
  richiamare con altri argomenti. Nella [frase sulle mangrovie](../../tests/fixtures/prose/ladder/r140.txt)
  *Mangroves grow in an equatorial climate*, la riga
  [`verb_particle(grow,in)`](../../kb/core/english-grammar/predication.p0#L585)
  rende accessibile il nodo di *in* partendo da *grow*. Il seguito
  deve ancora stabilire quale ruolo abbia il clima. La scorciatoia
  che accetta soltanto *of* fallisce già al primo passo.
- **Una regolarità appresa.** Per riusare stabilmente `u` occorre
  valutare che cosa predice su altri episodi, con riscontri indipendenti
  dalla sua stessa produzione. Ritirare il sostegno alla coppia
  `grow,in` deve riaprire quella derivazione e lasciare intatta quella
  di `consist,of`. Anche una lezione futura su una nuova coppia con
  particella già nota può entrare per la [via della KB](../../kb/core/grammar.p0#L2168).
  Qui non è dimostrato che parrot0 apprenda o promuova da sé `u`.

Finché ogni definizione richiama solo le precedenti, si può
sostituire ciascun nome con il suo corpo fino a ritrovare le
relazioni di partenza. **Dare un nome da solo non aumenta quel che
si può esprimere.** La libertà nuova rispetto alla clausola del §I
è variare quali posti coincidono e quali controlli li legano.
Il nome rende una composizione raggiungibile in un passo e le dà
un'identità per discuterla, riaprirla o ritirarla.

### Quando la mossa nuova diventa a sua volta modificabile

Nella prima frase dello [stesso brano sulle mangrovie](../../tests/fixtures/prose/ladder/r140.txt)
c'è *grows mainly in*. `u` si ferma già sul vicino di *grows*.
Lo stesso passo che ha separato i due usi di `V` può ora separare
il nodo del verbo dal punto da cui **`u`** comincia a cercare.
Fra le estensioni legate a `V` e alle classi del nuovo vicino c'è
la seguente, dove `M` è il nodo di *mainly*.

```text
v(T,V,R,Z,M)  ⇔  esiste D tale che
                 input_node_next(T,V,M)
               ∧ input_node_atom(T,M,D)
               ∧ subordinator_modifier(D)
               ∧ u(T,M,R,Z)
```

Resta fuori, insieme al soggetto, la prova che `R` è la radice
del verbo in `V`. Dentro `u` ora si parte da `M` e si trova *in*.
È lecito perché nella definizione del §III il secondo argomento
compare solo nell'adiacenza. Chi avesse fissato una volta per tutte
il suo significato come «verbo» avrebbe escluso la composizione.
La firma a cinque posti è matematica. Nella rappresentazione
[a quattro argomenti](../../src/kb.h#L20) si può esporre la coppia
`span(M,Z)` in un posto.

Perché conservare `M`? Sia [*mainly*](../../kb/core/grammar.p0#L2488)
sia [*only*](../../kb/core/english-grammar/function-words.p0#L1001)
superano quel controllo. Provo *grows only in* come variante. In
entrambi i casi si trova *in*. Alla domanda «Il testo esclude altri
ambienti?» le due frasi possono dare risposte diverse. Per *only*
la [KB chiede anche la portata](../../kb/core/english-grammar/discourse.p0#L403).
Se il seguito la esamina, `M` attraversa il nuovo confine. La
classe condivisa suggerisce una mossa. Non giustifica cancellare
il modificatore né prova che qualunque suo membro possa intervenire
qui. Il ramo che conserva il modificatore può ancora essere discusso.

**La prima lacuna del motore su questa via.** La KB sa descrivere le
occorrenze nelle clausole e registrare alcune scelte nella IR. Nelle
vie lette non ho trovato il passaggio generale che, data una richiesta
anche fallita, ne esponga gli usi separabili, costruisca queste varianti
in ipotesi e le rimetta in concorrenza con la lettura iniziale. Questa
è la parte proposta dal capitolo. Le operazioni elementari, il limite
delle forme e l'esame più dettagliato del ramo utile sono miei.
La ricerca qui descritta **include** quel ramo. Resta da dimostrare
quanto presto lo trovi e con quale criterio lo preferisca alle altre
costruzioni che soddisfano gli stessi vincoli.

### Da dove riprendere su un turno

**Quale prova fa preferire alla ricerca una struttura appena nata
quando una scorciatoia dà la stessa risposta?** Riprendere la
seconda frase della meridiana lasciando *it*, *plate* e *which casts*
al loro posto. La [domanda storica](../../tests/fixtures/prose/ladder/r150.q#L2)
accetta una sola delle due parole. Una regola che tratti ogni
congiunzione come elenco può ottenere lo stesso punto di una che
conserva il legame, la portata e il valore del connettivo. Con
*or a gnomon* quel giudizio non basta. Occorre ricavare dalla
richiesta e dalle prove quale seguito distingua le due regole e
quanto valga cercarlo, anche se la risposta corrente è già accettata.

Il [capitolo 73](2026-12-14-la-contromossa-dell-ignoto.md) riprende
il problema lasciando libera anche la scelta di *or*.
