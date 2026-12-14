# Appunti · Campionare gli LLM per ricavare la funzione di valutazione

> **Statuto.** Appunti conservati su richiesta di F. il 14 dicembre 2026.
> Il testo sotto la riga è riportato come F. lo ha fornito, da una
> conversazione esterna. Non è un capitolo e non è stato verificato.
> I numeri del §6 sono una proposta di dimensionamento. I due rimandi
> alla letteratura non sono stati controllati. Riguarda la questione
> lasciata aperta dal [71](2026-12-14-il-confine-mobile.md) e dalla
> [ricerca profonda](2026-12-14-ricerca-profonda.md): chi valuta i
> seguiti di una mossa quando la partita non si può giocare fino in fondo.

---

Questa impostazione mi convince più della costruzione a priori di una
funzione di valutazione cognitiva. Invece di decidere noi che cosa renda
una macchina più intelligente, potremmo cercare di **ricavare
empiricamente i criteri di valutazione da macchine che manifestano già
capacità intelligenti**.

L'LLM diventerebbe uno strumento di misura sperimentale, da utilizzare
durante la ricerca e la calibrazione di Parrot0, ma non necessariamente
durante la sua esecuzione.

L'analogia scacchistica è particolarmente pertinente: non stiamo cercando
di imitare le mosse di un grande maestro, ma di estrarre i principi
attraverso i quali valuta una posizione, anche senza calcolare tutte le
varianti fino alla conclusione della partita.

Chiamerei provvisoriamente questo programma di ricerca **Cognitive
Position Evaluation (CPE)**.

## 1. Non chiederei agli LLM di definire l'intelligenza: li sottoporrei a esperimenti

Costruirei un laboratorio nel quale presentare agli LLM migliaia di
configurazioni cognitive artificiali, opportunamente perturbate.

Per esempio:

| Configurazione A | Configurazione B |
|---|---|
| 1.000 fatti | 100 regole generative |
| 100 circuiti indipendenti | 20 circuiti componibili |
| 1.000 risposte memorizzate | 10 principi generalizzabili |
| 90% di accuratezza, nessuna autocritica | 80% di accuratezza, rilevamento degli errori |
| Grande conoscenza, inferenza lenta | Poca conoscenza, inferenza efficiente |
| Molte primitive specializzate | Poche primitive ricombinabili |

Cercherei di comprendere quale valore gli LLM attribuiscano alle diverse
configurazioni, a parità di obiettivi e risorse disponibili.

Ma soprattutto cercherei di capire se esistano **invarianti di
valutazione trasversali alle diverse architetture neurali**.

Se GPT, Claude, Gemini, Qwen e DeepSeek attribuissero sistematicamente
valore alle stesse proprietà, avremmo individuato un candidato principio
cognitivo da sottoporre a verifica sperimentale.

## 2. Il laboratorio di campionamento

Gli LLM vengono utilizzati nel laboratorio. Il motore finale rimane
interamente non neurale.

## 3. Cercare i centipawn cognitivi

Negli scacchi abbiamo imparato ad attribuire un valore non soltanto al
materiale, ma anche alla mobilità, alla struttura pedonale, al controllo
del centro e alla sicurezza del re.

Potremmo scoprire qualcosa di analogo per l'intelligenza.

| Parametro candidato | Significato |
|---|---|
| Mobility | Numero di trasformazioni cognitive disponibili |
| Composability | Capacità di combinare circuiti |
| Compression | Conoscenza rappresentata attraverso poche regole |
| Reachability | Stati cognitivi raggiungibili |
| Consistency | Assenza di contraddizioni |
| Robustness | Resistenza a problemi inattesi |
| Plasticity | Capacità di riorganizzare i circuiti |
| Frontier | Estensione della frontiera esplorabile |
| Inferential depth | Profondità inferenziale raggiungibile |
| Efficiency | Costo computazionale del ragionamento |

Questi, però, sarebbero soltanto i parametri iniziali. Non imporrei che
siano necessariamente quelli giusti.

Il laboratorio dovrebbe poter scoprire nuove variabili, relazioni non
lineari e interazioni tra proprietà.

## 4. Come estrarre matematicamente la funzione

Partirei da un modello elementare:

```text
V(S) = Σ_{i=1..n} w_i · f_i(S)
```

Dove `S` è lo stato cognitivo, `f_i` sono proprietà misurabili dell'IR e
`w_i` sono coefficienti da apprendere sperimentalmente.

Successivamente utilizzerei la regressione simbolica per ricercare
funzioni più complesse.

Ad esempio, potremmo scoprire che la conoscenza ha un valore marginale
decrescente, oppure che la composizionalità e la plasticità si
amplificano reciprocamente.

Esiste anche un lavoro scientifico dell'aprile 2026,
[Interpretable knowledge distillation via symbolic regression for feedforward neural networks](https://link.springer.com/article/10.1007/s00521-026-12067-2),
che affronta proprio la distillazione di modelli neurali in
rappresentazioni matematiche interpretabili. Non risolve il tuo problema
specifico, ma offre una metodologia potenzialmente riutilizzabile.

## 5. Due tipi di campionamento profondamente diversi

Distinguerei due esperimenti.

**Campionamento dichiarativo:** chiedere direttamente agli LLM di
confrontare due stati cognitivi.

**Campionamento comportamentale:** fornire agli LLM le configurazioni
cognitive e osservare quali trasformazioni scelgono effettivamente quando
devono affrontare problemi, sotto vincoli computazionali definiti.

Il secondo è forse più interessante. Una macchina potrebbe dichiarare di
attribuire valore a una determinata proprietà, ma comportarsi
diversamente.

Inoltre, misurerei le prestazioni future effettive delle configurazioni
prodotte da Parrot0. Il consenso degli LLM non costituisce una verità
scientifica: potrebbero condividere gli stessi pregiudizi. La letteratura
recente documenta significative distorsioni anche nel semplice confronto
tra due alternative (rimando nell'originale ad aclanthology.org, senza
titolo).

## 6. Il primo esperimento che lancerei

### CPE-001

Cognitive Position Evaluation — proposta sperimentale

| Grandezza | Valore proposto |
|---|---:|
| Stati cognitivi | 1.000 |
| Famiglie di LLM | 5 |
| Confronti a coppie | 10.000 |
| Valutazioni, invertendo A e B | 100.000 |

**Risultati attesi da verificare**

- Matrice di correlazione tra i giudizi degli LLM.
- Individuazione di proprietà cognitive significative.
- Funzione matematica di valutazione.
- Implementazione deterministica in C.
- Verifica su stati e domini mai campionati.

I numeri sono una mia proposta di dimensionamento, non risultati già
ottenuti. Inizierei con un campione molto più piccolo per validare il
protocollo prima di investire risorse computazionali.

## 7. La proprietà più sottile: il valore del confine mobile

Se dovessi formulare un'ipotesi scientifica particolarmente importante,
sarebbe questa:

**Il valore di uno stato cognitivo non dipende soltanto da ciò che
permette di risolvere oggi, ma anche da ciò che permette di imparare
domani.**

Due configurazioni cognitive potrebbero avere esattamente la stessa
accuratezza su tutti i benchmark attuali, ma possedere un potenziale
evolutivo radicalmente differente.

La funzione di valutazione dovrebbe riuscire a distinguerle.

Formalmente, potremmo cercare di approssimare:

```text
V(S) = V_attuale(S) + λ · V_evolutivo(S)
```

Dove il secondo termine rappresenta il valore delle possibilità cognitive
future aperte dallo stato corrente.

Qui si ricongiungono le tue tre intuizioni:

- Il Negamax come motore della ricerca cognitiva.
- L'ignoto come antagonista.
- L'IR a confine mobile come spazio evolutivo.

A questo punto il programma di campionamento non avrebbe semplicemente lo
scopo di distillare l'intelligenza degli LLM.

Avrebbe lo scopo, ben più ambizioso, di **ricavare sperimentalmente una
metrica del potenziale cognitivo**.

E questo potrebbe diventare un progetto di ricerca scientifica autonomo,
persino indipendente da Parrot0.
