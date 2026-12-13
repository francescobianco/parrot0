# 27. Stop and go — Dalla conoscenza viva a un interlocutore di frontiera

> **Punto di ripresa del 13 dicembre 2026.** Il lavoro si può riprendere
> dal [primo incarico](#7-da-dove-ripartire-domani). Il quadro di partenza
> è il repository a `86494b69`. Le fasi che seguono sono una proposta di
> lavoro. Le prove indicate sono ancora da sostenere.
>
> **Seguito.** Il primo incarico è svolto nel
> [capitolo 28](2026-12-13-quale-esperienza-cercare.md), che risponde
> in parte alla domanda finale di questa pagina. I capitoli 29–43
> percorrono le sei fasi sulla carta. Lo stato di ciascuna è nel
> [capitolo 41](2026-12-13-la-teoria-in-una-pagina.md), §4.

La missione è portare parrot0 a reggere il confronto con un LLM di
frontiera nella conversazione e nel ragionamento, con la propria
conoscenza viva, senza un LLM che risolva il turno per lui. Vogliamo
che possa leggere qualcosa di nuovo, capire che cosa cambia, farne
uso in una situazione lontana e correggersi quando viene meno una
ragione che aveva per crederci.

**Il prossimo risultato da cercare è un ragionamento che parrot0
impari a costruire senza che gli abbiamo indicato il passaggio
decisivo.** Per ora, nei momenti migliori di questa serie, quel
passaggio lo abbiamo trovato noi. Siamo stati noi a scegliere le due
storie da accostare, il particolare da variare, la conseguenza da
guardare. Quanto di questa regia sappiamo ormai affidare alla
conoscenza che parrot0 possiede?

## 1. Il piano in una pagina

| Fase | Lavoro da fare | Che cosa deve rimanere alla fine |
|---|---|---|
| **1 · Scoprire il dubbio utile** | Ricavare da due spiegazioni ancora compatibili la differenza che merita di essere cercata. | Un procedimento che dica quale prova cercare, perché serva adesso e quando sia lecito fermarsi. |
| **2 · Descrivere il ciclo completo** | Seguire quella differenza dalle parole alla rappresentazione intermedia (IR), alla memoria, alla decisione e di nuovo alle parole. | Una descrizione eseguibile sulla carta. Per ogni passaggio si sa chi lo avvia, quali conoscenze usa e che cosa lascia se fallisce. |
| **3 · Far compiere il ciclo a parrot0** | Collegare i meccanismi già presenti nella KB lungo una conversazione reale. | Una trascrizione riproducibile in cui parrot0 trova il contrasto, acquisisce l'informazione mancante, rivede una conclusione e sa motivare la revisione. |
| **4 · Far crescere il modo di imparare** | Riutilizzare l'esperienza su un problema di struttura diversa e correggere anche il criterio che ha guidato la ricerca. | Un secondo apprendimento che richiede meno regia esterna. Si può indicare che cosa il primo ha reso possibile e che cosa accade ritirandolo. |
| **5 · Sostenere la crescita e la conversazione aperta** | Far lavorare insieme lettura di prosa, memoria a distanza, ricerca selettiva e produzione naturale mentre aumentano conoscenze e alternative. | Conversazioni lunghe e compiti nuovi affrontati entro risorse dichiarate, con prove distinte di pertinenza, qualità espressiva e affidabilità. |
| **6 · Verificare la missione generale** | Confrontare parrot0 con un riferimento di frontiera su richieste riservate alla valutazione, fissando prima condizioni e criteri. | Un giudizio motivato di comparabilità per ambiti e limiti espliciti, oppure la precisa capacità generale che ancora impedisce di sostenerlo. |

**Adesso siamo fra 1 e 2 sul piano teorico.** Nel repository esistono
già esempi parziali delle fasi 3 e 4. Vanno usati per correggere la
teoria fin dall'inizio. La fase 5 ha due lavori che devono cominciare
subito. Ogni ricerca deve poter terminare e ogni turno deve poter dire
qualcosa di utile anche se la ricerca rimane incompleta.

La prima decisione importante cade alla fine della fase 2. Quando
riusciamo a descrivere un giro intero senza lasciare all'autore una
scelta decisiva, conviene passare alla costruzione. Se un passaggio
richiede ancora che qualcuno sappia già dove guardare, quello è il
prossimo problema teorico. Questo criterio dà un termine alla fase
di studio anche se restano molte domande interessanti.

### In quale ordine aprire i lavori

- **Alla ripresa** si scrive il procedimento della fase 1 e lo si
  ricostruisce sulla carta nella fase 2. In parallelo si separano le
  conversazioni da usare nello sviluppo da quelle che rimarranno
  inedite fino alla valutazione.
- **Al primo giro completo** si segue un turno reale fino alla scelta
  che manca. Si conserva la trascrizione prima e dopo aver reso quella
  scelta possibile. La fase 3 termina quando il giro arriva fino alla
  revisione di una risposta precedente.
- **Prima di estendere il lavoro ad altri ambiti** si chiede alla
  fase 4 di mostrare quale lavoro sia stato risparmiato nel secondo
  apprendimento. Se occorre ancora suggerire tutti i passaggi, si
  torna a quello che il sistema non ha saputo proporre.
- **Quando il trasferimento regge** si amplia gradualmente la distanza
  fra i casi, la durata dei dialoghi e la quantità di memoria in gioco.
  Si fissa il confronto della fase 6 e si pubblicano anche gli ambiti
  in cui il risultato rimane insufficiente.

## 2. Che cosa ci hanno lasciato i primi ventisei testi

Ripercorrendo la serie, si vede uno spostamento del problema.

| Testi | Che cosa possiamo riusare | Che cosa abbiamo ancora fornito noi |
|---|---|---|
| 1–8 · [Flussi](2026-11-15-teoria-dei-flussi.md) e [formato](2026-11-15-formato-unico.md) | Luoghi aperti, attese, schemi che si possono specificare e generalizzare. Una forma veloce conserva il legame con la sua sorgente. | La scelta di quali oggetti mettere in rapporto quando il loro legame è ancora ignoto. |
| 9–12 · [Dinamica](2026-11-15-dinamica-discreta.md) e [giudizio graduato](2026-11-15-esatto-e-graduato.md) | Un arresto o un'ambiguità può suggerire lungo quale dimensione imparare. | Una parte delle dimensioni su cui giudicare plausibilità, misura e naturalezza, soprattutto quando nulla si arresta. |
| 13–18 · [Circuiti](2026-11-16-definire-e-isolare-un-circuito.md) e [formazione](2026-11-15-schemi-di-formazione.md) | Si possono leggere episodi come si leggono frasi e correggere la maniera in cui se ne ricava una regola. Gli interventi distinguono una dipendenza da una coincidenza. | Gran parte del lavoro del supervisore che decide quali episodi rileggere, quale intervento provare e che cosa consolidare. |
| 19–23 · [Stato](2026-12-13-conoscenza-viva-e-stato.md), [compito](2026-12-13-origine-del-compito.md) e [interlocutore](2026-12-13-prospettiva-altrui.md) | Una differenza merita di restare accessibile se può cambiare un seguito. Si può decidere anche lasciando questioni aperte. | Il repertorio dei seguiti rilevanti e parte delle ipotesi su ciò che l'altro sa o vuole fare. |
| 24–26 · [Composizione](2026-12-13-formazione-della-composizione.md), [variazioni](2026-12-13-variazioni-legittime.md) e [alternative](2026-12-13-mondi-alternativi.md) | In modelli espliciti si possono ricavare le parti di una soluzione, trasportarla e controllare insieme più mondi possibili. | Le variazioni da considerare, i primi legami causali e le condizioni entro cui trattare una legge come stabile. |

I risultati finiti degli ultimi testi ci dicono che cosa segue **se
certi oggetti sono già disponibili**. Il lavoro che li collega è
mostrare come l'uso di una conoscenza produca il prossimo oggetto di
cui il ragionamento ha bisogno. Qui si gioca l'ipotesi che la
conoscenza viva sia il nucleo generativo di parrot0.

## 3. Fase 1 — Un caso in cui nessuno ha ancora sbagliato

Nel [resoconto dell'apprendimento per contatto, §22.1](../plans/l3-upgrade.md)
c'è un episodio che vale la pena di riaprire. Una frase vera, «Roma è
in Italia e ne è la capitale», aveva suggerito a parrot0 che
«capitale» potesse esprimere la relazione «si trova in». Una correzione
su Milano permetteva di separarle. Il [caso conservato nel laboratorio](../labs/l3/I2/generalizzazione.p0t)
contiene già la correzione.

Fermiamo la storia **prima che il maestro nomini Milano**.

Parrot0 può incontrare anche Parigi e la Francia. Ogni coincidenza
ulteriore può rafforzare la lettura sbagliata. Nessuna domanda sulle
sole coppie favorevoli lo costringe ad accorgersene. In piccolo è la
questione lasciata aperta dal capitolo 26. Due spiegazioni continuano
a funzionare sulle esperienze che si sta scegliendo di guardare.

Alle due letture si può chiedere che cosa autorizzerebbero a fare in
un turno futuro. Se fossero intercambiabili, ogni città situata in
un Paese sarebbe per ciò stesso una sua capitale. Nasce
così una richiesta alla memoria. Cercare una città situata nel Paese
per la quale ci sia una ragione indipendente di contestare l'altra
conclusione.

La KB contiene già [Roma e Milano in Italia](../../kb/core/world-facts.p0)
e [Roma come capitale italiana](../../kb/facts/geography-world.p0).
Questo rende Milano una candidata. Per escluderla occorre ancora una
negazione sostenuta o una regola di unicità valida per l'Italia nel
periodo considerato. Il silenzio della KB su Milano capitale lascia
aperta la questione. Se manca proprio quel sostegno, parrot0 ha trovato
che cosa chiedere.

Il guadagno decisivo sarebbe che **Milano entrasse nel ragionamento
perché una delle due letture rischia qualcosa su Milano**. L'episodio
è già noto a chi sviluppa parrot0. Serve a ricostruire il procedimento.
Per dimostrarne il trasferimento occorrerà una situazione che chi lo
costruisce non abbia usato per scegliere la soluzione.

La ripartenza teorica deve affrontare tre difficoltà in quest'ordine.

1. **Origine delle alternative.** Quale uso già presente nella KB
   propone una seconda spiegazione quando la prima basta a rispondere?
   Occorre ammettere anche che una relazione implichi l'altra in un
   solo verso. Scartare l'equivalenza può lasciare intatta un'inferenza
   utile.
2. **Scelta del contrasto.** Da quale conseguenza diversa si risale
   alla forma dell'episodio da cercare? Per due ipotesi causali può
   servire un caso in cui è variato un fattore mentre l'altro è rimasto
   fermo. Va stabilito se quel caso sia possibile e riconoscibile.
3. **Titolo a proseguire.** Se la differenza cambia una decisione
   dovuta ora, può valere la pena di chiedere. Se serve solo a
   migliorare una lettura futura, può bastare conservarla per la
   rilettura. Il desiderio di imparare di parrot0 da solo non dà
   diritto a interrompere l'utente.

## 4. Fase 2 — Scrivere il giro che oggi compiamo noi

Il prodotto di questa fase dovrebbe stare in un'unica descrizione
leggibile dall'inizio alla fine. Per ogni passaggio dovremmo poter
indicare quali oggetti sono già presenti, quale operazione li mette
in rapporto e quale nuova conoscenza cambierebbe la scelta.

| Passaggio | Materiale da cui partire | Lavoro ancora da rendere esplicito |
|---|---|---|
| Dal turno al bisogno | [Frame](../../kb/core/turn-frames.p0), [questioni aperte](../../kb/core/issues.p0) | Conservare nella IR chi ha detto cosa, in quale mondo e che cosa resta da decidere anche dopo una risposta corretta. |
| Dal bisogno alle alternative | [Contatto](../../kb/core/contact.p0), [ponti fra relazioni](../../kb/core/bridges.p0) | Ottenere interpretazioni concorrenti e distinguere una conseguenza propria di ciascuna. |
| Dalle alternative alla memoria profonda | [Episodi](../../kb/core/episodes.p0), [derivazioni](../../kb/core/derivation.p0) | Richiamare il precedente per la differenza che può risolvere oggi, salvando l'atto originario e la lettura di allora. |
| Dalla memoria alla mossa | [Indagine](../../kb/core/inquiry.p0), [decisioni](../../kb/core/decisions.p0) | Decidere se rispondere, cercare, chiedere o lasciare il dubbio aperto. Esporre all'altro solo ciò che gli serve per proseguire. |
| Dall'esito alla prossima lettura | [Arresti](../../kb/core/arrests.p0), [apprendimento come lettura](2026-11-15-apprendimento-come-lettura.md) | Stabilire se cambiare un fatto, una lettura, una procedura o il criterio con cui si era imparato. Ritrovare le conclusioni coinvolte. |

I riferimenti indicano dove iniziare l'ispezione. L'esistenza di un
predicato in ciascuna riga lascia da dimostrare che l'uscita di una
riga diventi effettivamente l'ingresso della successiva.

**La verifica decisiva sulla carta** consiste nel togliere dal racconto
le istruzioni che vengono da chi conosce già il finale. Se rimane
«a questo punto recupera Milano», manca la formazione della richiesta
di memoria. Se rimane «scegli l'ipotesi più plausibile», mancano le
ragioni del confronto. Se rimane «riprova finché riesci», manca il
criterio di arresto. Ciascuna frase del genere identifica un lavoro
teorico circoscritto.

## 5. Fasi 3 e 4 — Dove deve passare la responsabilità

Una volta descritta la sequenza, il primo lavoro nel motore sarà
seguirla sulla KB completa del profilo `agi` fino al primo passaggio
che parrot0 lascia a chi lo assiste. Lì soltanto si decide se manca
conoscenza insegnabile, una rappresentazione condivisa o un'operazione
generale del motore. I [mantra](../../MANTRA.md) danno l'ordine in cui
cercare il rimedio.

Per riconoscere il progresso terrei affiancate tre conversazioni.

- **La prima mostra la nascita.** Parrot0 incontra una coincidenza,
  produce il dubbio e cerca da sé un caso discriminante. L'interlocutore
  può dare un'informazione che manca. Si registra chi ha avuto l'idea
  di cercarla e chi ha stabilito che cosa ne seguisse.
- **La seconda mostra il trasferimento.** Cambiano dominio, lessico
  e struttura del problema. Una nuova via può confermare una conclusione
  che prima dipendeva da una sola fonte. Si osserva se parrot0 sa
  rimettere in discussione la dipendenza anche quando la risposta finale
  resta identica. La famiglia concreta va tenuta fuori dalla costruzione.
- **La terza mostra la revisione.** A distanza si ritira una lezione
  precisa. Cadono le conseguenze che ne dipendevano esclusivamente,
  restano quelle con sostegni indipendenti. Parrot0 distingue che cosa
  aveva detto allora da ciò che avrebbe ragione di dire oggi.

La fase 4 aggiunge una richiesta più forte. Una persona deve poter
correggere il modo in cui parrot0 ha tratto la lezione.

> «Prima di prendere due racconti come conferme separate, controlla
> se uno sta ripetendo l'altro.»

La prossima volta quella lezione dovrebbe cambiare **quale informazione
parrot0 cerca**, per esempio la provenienza di due resoconti concordi.
Ritirarla dovrebbe togliere il contributo di quel criterio, lasciando
intatti gli eventuali legami di dipendenza già accertati. E il passo
ulteriore è vedere se parrot0, rileggendo propri errori di attribuzione,
riesca a proporre una cautela analoga prima che gli venga dettata.

Se per ogni nuova famiglia continuiamo a fornire noi il contrasto, la
domanda e l'interpretazione dell'esito, abbiamo identificato esattamente
dove la crescita resta esterna. È lì che si torna a lavorare.

## 6. Fasi 5 e 6 — Che cosa conterà come completamento

Un primo ciclo autonomo sarebbe una svolta per la teoria. Potrebbe
ancora produrre un interlocutore lento, povero di conoscenze implicite
e rigido nel parlare. Per arrivare alla missione generale servono
quattro verifiche ulteriori, già riconoscibili nei
[problemi aperti dell'interlocutore di frontiera](../plans/interlocutore-di-frontiera.md).

| Lavoro | Segnale di avanzamento | Se manca, dove tornare |
|---|---|---|
| Imparare dalla prosa ordinaria | Un testo letto per un altro scopo cambia una futura comprensione e parrot0 sa indicare da dove viene il cambiamento. | Come si formano ruoli e ipotesi quando il testo non ha la forma di una lezione. |
| Mantenere il filo a distanza | Dopo digressioni e correzioni si recupera l'impegno giusto, senza confondere persone, tempi, fonti e ipotesi. | Quali distinzioni la memoria ha perso e quale bisogno ne avrebbe dovuto provocare il richiamo. |
| Controllare il costo della ricerca | Al crescere della KB si raggiungono le alternative decisive entro risorse fissate. Se il tempo finisce, resta riconoscibile la parte irrisolta. | Come si impara a dare precedenza a una ricerca e come si recuperano le vie inizialmente trascurate. |
| Generare risposte aperte | A parità di fatti, la spiegazione cambia con l'interlocutore. Il testo rimane naturale anche quando sono possibili molte formulazioni corrette. | La formazione delle alternative espressive e il [giudizio graduato](2026-12-13-giudizio-graduato.md) su che cosa conviene dire. |

Per il confronto finale bisognerà scegliere e datare il modello di
riferimento, fissare gli strumenti e le fonti accessibili a entrambi,
le risorse, le famiglie di richieste e quali scarti siamo disposti ad
accettare per ciascuna. Queste scelte vanno dichiarate prima di aprire
le conversazioni riservate al confronto. Oggi non abbiamo una base
per dare una percentuale di completamento.

Includerei dialoghi lunghi, problemi nuovi con vincoli impliciti,
scrittura aperta, correzioni e casi in cui la scelta migliore è
chiedere o sospendere il giudizio. Per i risultati verificabili
contano gli esiti e la tenuta delle ragioni sotto variazione. Per la
qualità del dialogo servono anche lettori che giudichino le risposte
senza sapere quale sistema le abbia prodotte. Vanno resi visibili
gli errori gravi, il lavoro del maestro e il costo di ogni risultato.

**La missione ha due condizioni di riuscita.** La prima è che parrot0
raggiunga una qualità comparabile sull'insieme di usi dichiarato. La
seconda è che sappia estendere e correggere quella capacità, attraverso
la propria conoscenza viva, anche dove nessuno ha preparato la strada
caso per caso. Possiamo riuscire in una e mancare l'altra. La
[scommessa del progetto](../../PRINCIPLES.md) richiede di tenerle entrambe
in vista.

## 7. Da dove ripartire domani

**Il prossimo lavoro proposto è il capitolo 28, “Quale esperienza
andare a cercare”.** Riprenderei due storie già sul tavolo.

1. Roma e Milano, fermandosi prima della correzione del maestro.
2. L'apertura prolungata e la squadra di rinforzo del
   [capitolo 26, §3.1](2026-12-13-mondi-alternativi.md), fermandosi
   prima che qualcuno suggerisca di cercare il caso in cui una sola
   delle due condizioni era presente.

Il capitolo dovrà ricavare da entrambe le storie una richiesta di
informazione, indicare come cercarne la risposta nella memoria e
dire quando è giustificato coinvolgere l'interlocutore. Dovrà anche
mostrare un caso in cui convenga **lasciare il dubbio aperto** perché
nessuna decisione in corso ne dipende.

Se lo stesso procedimento regge nei due casi, il lavoro successivo
è seguirlo dentro la IR, passaggio per passaggio, come descritto
nel §4. Se si spezza, avremo una domanda più precisa da cui ripartire.
Al prossimo punto di sosta torneremo alla prima pagina di questo
capitolo per rispondere a una domanda.

**Quale scelta che il 13 dicembre facevamo ancora noi è diventata
una scelta di parrot0?**
