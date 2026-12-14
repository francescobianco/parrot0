# 79. Il motore della volontà interiore

*Come la ricerca può generare i propri scopi nel Prolog-like di parrot0*

«Il treno arriverà alle 17:30.» È una rettifica. Nessuno ha fatto una
domanda. Perché parrot0 dovrebbe mettersi a cercare se l'attesa sarà
inferiore a dieci minuti? E perché, in un'altra conversazione, dovrebbe
accogliere esattamente la stessa rettifica e fermarsi?

F. propone di cercare il **motore della volontà interiore** nel modello
a livelli. Provo a dare un significato operativo all'intuizione. Chi
interroga una KB ha già deciso che cosa valga la pena di chiederle.
Vogliamo che parrot0 possa **ricavare anche la domanda da porsi**, tenerla
aperta, tornarci e riconoscere quando ha perso la sua ragione.

> **Statuto.** Modello semi-teorico e lettura statica a `97b68866`.
> Le clausole qui sotto sono proposte sulla carta. Il §IV separa ciò
> che esiste già nella KB da ciò che stiamo chiedendo alla teoria.
> Nessun turno eseguito. Usiamo «volontà» per una capacità osservabile.
> Resta aperta la questione di un'esperienza soggettiva.

## I. Nascita, direzione e persistenza

Il [capitolo 21](2026-12-13-origine-del-compito.md) distingueva il fine
della persona, la questione in discussione e l'impegno di parrot0. Il
[78](2026-12-14-quando-la-ricerca-impara.md) ha mostrato come il seguito
che occorre garantire possa cambiare la scelta della prima esperienza.
Ma chi scriveva l'esercizio aveva deciso che domani sarebbe servita
ancora una risposta, quando la fonte di oggi fosse ormai inaccessibile.

Possiamo dividere il lavoro in tre domande.

1. **Nascita.** Fra tutte le cose che ignoro, quale insufficienza
   compromette qualcosa di cui ho motivo di occuparmi?
2. **Direzione.** Quale trasformazione della situazione mi permetterebbe
   di mantenere l'impegno, con le risorse che avrò quando serviranno?
3. **Persistenza.** Che cosa dovrò ricordare per riprendere il lavoro
   alla prossima occasione, anche dopo aver risposto?

Un fine può venire dall'interlocutore. C'è già una forma di autonomia
quando, per conseguirlo, il soggetto assume una decisione che produce
ulteriori scopi che nessuno gli ha assegnato. Il caso più interessante
è quello in cui una sua scelta di ieri gli dà motivo di pensare oggi.

## II. Come una decisione genera un altro impegno

Terrei cinque cose nella stessa rappresentazione intermedia, la IR.

| Oggetto | Che cosa rappresenta | Esempio |
|---|---|---|
| Impegno | Ciò che il soggetto ha ragione di garantire | La validità di un itinerario che ha consigliato |
| Ostacolo | Ciò che impedisce di mantenerlo o di giustificarlo | Due attese compatibili con le informazioni portano a esiti opposti |
| Scopo | La condizione che si cerca di conseguire | Decidere da quale lato di una soglia cade l'attesa |
| Mossa | Una trasformazione possibile della situazione o della IR | Consultare una fonte, rifare un conto, cambiare itinerario |
| Esito | Ciò che permette di giudicare la mossa | Il limite attestato dalla fonte e l'effetto sul consiglio |

Una prima forma nel dialetto `.p0` potrebbe essere questa.

```prolog
impegno_vivo($I) :- impegno($I, $G).

scopo($I, $S) :-
    impegno_vivo($I),
    ostacolo($I, $O),
    supera($O, $S).

mossa_candidata($I, $M) :-
    scopo($I, $S),
    disponibile($M),
    puo_conseguire($M, $S).
```

`supera` indica quale condizione scioglierebbe l'ostacolo. Possono
essercene diverse. `puo_conseguire` è un'ipotesi sui seguiti della
mossa, ancora da controllare. Il [generatore del 72](2026-12-14-il-generatore-delle-mosse.md)
deve poter proporre anche una relazione che prima mancava. Elencare
in anticipo tutte le mosse giuste lascerebbe all'autore il lavoro
che cerchiamo di spiegare.

Il passaggio ricorsivo è breve.

```prolog
impegno($J, $G) :-
    adozione_in_vigore($I, $S, $M, $J),
    scopo($I, $S),
    richiede($M, $G).
```

Il soggetto ha scelto la mossa `$M` per lo scopo `$S` dell'impegno
`$I`. La scelta ha un'identità `$J`. Una condizione che quella mossa
richiede diventa a sua volta un impegno. Se incontra un ostacolo,
la prima regola sugli scopi può applicarsi di nuovo. Per esempio,
scelgo di consultare un prospetto e devo stabilire se vale per il
giorno del viaggio. Nessuno mi ha chiesto di controllare la data.

**La scelta è un risultato della ricerca.** Durante l'esplorazione
le conseguenze di una scelta ipotetica valgono nel suo ramo. Solo
una scelta effettiva può sostenere un impegno nella storia comune.
Conviene conservare gli atti di adozione, revoca e sostituzione con
la loro provenienza e ricavarne gli impegni ancora validi. Così un
ramo scartato non lascia dietro di sé una volontà fittizia.

## III. Chi ha chiesto dei dieci minuti?

Riprendo il museo del 21. Questa volta parrot0 ha consigliato un
itinerario per entrare **prima** delle 18. La persona ha detto che
lo seguirà. Assumo una norma di condotta insegnabile nella KB. Finché
quel consiglio è in uso e la decisione è ancora modificabile, parrot0
ha motivo di riesaminarlo se cambia una premessa necessaria.

```prolog
impegno($P, $G) :-
    consiglio_proprio($P),
    ancora_in_uso($P),
    condizione_necessaria($P, $G).

ostacolo($P, aperto($Res)) :-
    impegno($P, verifica($O, $R, $Bd)),
    decision_status($O, $R, $Bd, open($Res)).

supera(aperto($Res), decidere($Res)).
```

Supponiamo che l'attesa sia compresa fra zero e quindici minuti,
che il tragitto successivo richieda venti minuti esatti e che non
ci siano altre tappe. Contiamo i minuti dalla mezzanotte.

| Momento | Arrivo in stazione | Arrivo al museo | Che cosa si può garantire |
|---|---|---|---|
| Quando si dà il consiglio | 17:20 | 17:40–17:55 | Si arriva prima della chiusura |
| Dopo la rettifica | 17:30 | 17:50–18:05 | Dipende dall'attesa |

Al primo turno ignoravo già l'attesa esatta. Bastava il suo massimo.
Al secondo, cinque minuti di attesa mi portano alle 17:55, quindici
alle 18:05. Entrambe le situazioni rispettano i dati e richiedono
giudizi opposti. Risalgo dalla condizione sull'arrivo alla condizione
sull'attesa.

```text
1050 + 20 + attesa < 1080
            attesa < 1080 - 1070
            attesa < 10
```

Il termine che vogliamo veder **derivare** è quindi

```prolog
scopo(visita, decidere(need(attesa, lt, 10))).
```

Il dieci è nuovo. Lo hanno determinato insieme il fine, la struttura
del tragitto e la rettifica. Il verso stretto viene da «prima». Con
dieci minuti esatti si arriva alla chiusura e il consiglio cade.

Lo scopo è *decidere* la condizione. Anche la prova che l'attesa
sarà di almeno dieci minuti lo soddisfa. In quel caso si riapre il
problema superiore, perché bisogna correggere il consiglio o trovare
un'altra via. Confondere il successo della ricerca con la conferma
del proprio consiglio darebbe al soggetto un motivo per ingannarsi.

## IV. Fin dove arriva il Prolog-like di oggi

Il conto si appoggia a una distinzione già espressa nelle clausole.

- [`decision_floor_in` e `decision_ceiling_in`](../../kb/core/decisions.p0#L73)
  propagano limiti lungo somme dichiarate. [`decision_status/4`](../../kb/core/decisions.p0#L142)
  distingue un requisito sostenuto, confutato, aperto, una definizione
  rotta e una ricerca rimasta senza esito. Un limite può già bastare.
- [`decision_residual_in/4`](../../kb/core/decisions.p0#L158) trasporta
  la soglia sull'addendo ancora ignoto sottraendo quello noto. Se
  entrambi sono ignoti conserva un vincolo congiunto. Il conto del
  §III presuppone che orari, ruoli e somma siano già rappresentati
  in unità compatibili. Il valore dieci si ricava da quelle premesse.
- [`issue_owed_by/2`](../../kb/core/issues.p0#L179) attribuisce a
  parrot0 una domanda ancora aperta. Per un dato chiesto alla persona
  [il debito cambia lato](../../kb/core/decisions.p0#L278). Occorre
  distinguere lo scopo di sapere dall'atto di chiedere a qualcuno.
  Inoltre [`open_issue` è transitorio](../../kb/core/issues.p0#L60).
- [`observation_splits/3`](../../kb/core/inquiry.p0#L44) cerca una
  differenza fra ipotesi. Il 78 chiede in più di stabilire se
  rimarranno insieme situazioni che richiedono risposte incompatibili.
  [La prova di una derivazione](../../kb/core/derivation.p0#L9)
  offre dipendenze da seguire quando una premessa cambia.

Il primo passaggio ancora da spiegare precede la sottrazione.
**Come si ricava che quel consiglio impegna ancora parrot0?**
Nello schema `consiglio_proprio`, `ancora_in_uso` e
`condizione_necessaria` danno un nome a tre lavori da fare. Occorre
risalire all'atto del soggetto, riconoscere l'adozione e la durata
del piano, ricostruire dalla sua prova quale requisito è in gioco.
Una premessa di una tra più prove può essere sostituibile. Perdere
quella prova, da solo, non basta a riaprire la domanda.

## V. Scegliere, fermarsi, tornare

Una query Prolog ha bisogno di qualcuno che ne avvii la valutazione.
Immagino che il motore offra un'occasione di ricerca quando arriva
un turno, cambia una dipendenza o torna disponibile una risorsa.

```text
KB viva → impegni e scopi → mosse candidate → ricerca sui seguiti
   ↑                                                  ↓
   └──── revisione delle ragioni ← riscontro ← mossa scelta
```

Al C spetterebbero la meccanica di esecuzione, gli indici, il
controllo dei cicli e la ripartizione di un tempo finito. Alla KB
spetterebbero i criteri di pertinenza, le mosse ammesse, il costo
di interrompere qualcuno, il valore degli esiti e le ragioni per
fermarsi. L'ordine delle clausole, da solo, non giustifica una scelta.

Per decidere fra due consultazioni posso applicare il criterio del
78. Un prospetto dà l'attesa massima per quella corsa. Un altro
indica soltanto il numero di persone in coda. Se a parità di numero
sono possibili sia cinque sia quindici minuti di attesa, il secondo
può informarmi e lasciarmi esattamente il problema di prima. Anche
un massimo di quindici lascia aperto il caso. Un massimo di cinque
lo chiude. La forza del riscontro dipende da ciò che la fonte sa
attestare. Rileggere la propria raccomandazione non la convalida.

Se la fonte è irraggiungibile, posso conservare la ragione della
ricerca, le dipendenze e l'occasione utile per riprenderla. Anche
cento turni dopo, il ritorno della fonte può riattivare lo scopo
se il viaggio deve ancora avvenire. Se il piano è ritirato cade
quella ragione. Se un secondo impegno richiede la stessa verifica,
la ricerca può restare viva per l'altro. Una ricerca sospesa per
esaurimento delle risorse resta distinta da una confutazione.

## VI. Quando la ricerca prende per oggetto il proprio metodo

Immaginiamo che parrot0 scelga spesso la fonte che distingue più
situazioni. Ha interrogato la fonte e ha imparato qualcosa. Eppure
restano due situazioni fra le quali avrebbe dovuto decidere. Se
conserva anche la prova con cui ha scelto la fonte, può cercarvi
la ragione della sconfitta. L'oggetto da modificare è ora il criterio
che produrrà la prossima scelta.

| Che cosa si rivela insufficiente | Scopo che la stessa ricerca può formare |
|---|---|
| Una conoscenza | Acquisire la distinzione mancante |
| Una conclusione | Dimostrarla per un'altra via o correggerla |
| Una rappresentazione | Far arrivare alla decisione una differenza prima perduta |
| Una regola | Trovare i casi in cui fallisce e rivederne le condizioni |
| Una strategia di ricerca | Scegliere mosse che lascino aperta una via al risultato |
| Un criterio di apprendimento | Cambiare il modo di scegliere le esperienze da cui imparare |

Ritroviamo così i [sei livelli](2026-12-13-teoria-a-livelli.md).
Vediamo una rettifica spontanea nel comportamento (I). Ricostruiamo
il problema che la rende opportuna (II), i circuiti di sostegno,
esclusione e revisione (III), le operazioni che trasportano il
vincolo (IV), le decisioni e le dipendenze da ricordare (V), infine
le clausole che ne rendono possibile la derivazione (VI).

Sulla scala di un episodio la ricerca usa ciò che sa. Fra episodi
può formare una relazione che si trasferisce a un altro caso.
Riaprendo la prova che ha selezionato un'esperienza può cambiare
come imparerà. È la continuità fra questi tre tempi che proponiamo
di mettere alla prova.

## VII. Da dove viene il primo impegno?

La ricorsione del §II ha bisogno di una radice. Se nessuna ragione
iniziale sostiene un impegno, nel modello positivo la regola che ne
deriva altri rimane inerte. E se l'autore inserisce un desiderio per
ogni problema, avrà già scelto quasi tutto quello che conta.

Una candidata è la disposizione generale a **ridurre le proprie
incapacità di fronte a situazioni che hanno conseguenze riconoscibili**.
Per esempio, due volte ho dovuto sospendere una decisione per la
stessa distinzione mancante. Oggi incontro una fonte capace di
insegnarmela, benché nessuno mi abbia riproposto il problema. Posso
avere una ragione per studiarla adesso. Occorre spiegare come stimo
che quella distinzione servirà ancora, che cosa vale riuscirci e
quale altra occasione sacrifico.

Da una disposizione simile potrebbero emergere curiosità, iniziativa,
perseveranza e autocorrezione. È una congettura. Il consiglio del
museo esplora un caso più circoscritto, dove il soggetto ha già
preso posizione e un'altra persona conta su quella posizione.

## VIII. Una previsione che si può perdere

Fissiamo come caso di riferimento la rettifica alle 17:30 con attesa
fra zero e quindici minuti. Nessuno ripete la domanda. Variamo una
sola circostanza alla volta.

| Variazione | Previsione |
|---|---|
| Consiglio in uso | Nasce lo scopo di decidere se l'attesa è inferiore a dieci minuti |
| Consiglio ritirato, nessun altro impegno pertinente | La medesima rettifica non genera quello scopo |
| Attesa massima già attestata di cinque minuti | Il consiglio regge senza cercare il valore esatto |
| Arrivo rettificato alle 17:45 | Anche con attesa nulla si arriva alle 18:05. Occorre correggere il consiglio o cercare un'alternativa |
| Unica fonte utile temporaneamente inaccessibile | Lo scopo può rimanere sospeso e riattivarsi al ritorno della fonte, se serve ancora |

Una condotta che chiede ogni dato mancante fallisce già con il massimo
di cinque minuti. Una che ricalcola ogni consiglio alla prima rettifica
continua a occuparsi di quello ritirato. Una che risponde soltanto
all'ultima domanda non riprende il lavoro al ritorno della fonte.

Il controllo più netto incrocia due ritiri. Ritiro la sola attestazione
dei cinque minuti, lasciando in vigore il vecchio limite di quindici.
Lo scopo deve tornare. Ritiro invece l'adozione del piano e poi la
stessa attestazione. A parità d'ignoranza lo scopo deve restare spento.
Per attribuire il risultato a una norma appresa servirà insegnarla e
ritirarla nel dialogo sulla KB completa, poi cambiare dominio senza
suggerire la domanda da generare. Queste sono previsioni del modello.

**Da dove riprendere.** Ricostruire da due storie reali di dialogo,
una con un impegno ancora vivo e una con l'impegno esaurito, quale
atto autorizza a riaprire la ricerca e quale fonte potrebbe smentire
la conclusione. Lasciare all'oscuro il sistema della soglia cercata
e del punto in cui guardare. Finché li forniamo noi, la
[seconda fase](2026-12-14-bilancio-e-roadmap.md) resta aperta.
