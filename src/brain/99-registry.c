/* gen189 (basic-chat cat.0): classify NON-LINGUISTIC input and answer at the
 * CHANNEL level instead of the topic-level "I don't understand that yet."
 *
 * The distinction is structural, taken before the reasoning core: "is this
 * language at all?" — not "do I know this topic?". Three shapes of noise:
 *   (1) punctuation/symbols only ("?", "!", "!@#$%^&*()")
 *   (2) a bare number with no operation ("1234567890")
 *   (3) keyboard-mash letters ("asdfghjkl", "aaaaaaaaaa")
 * This is NOT a phrasebook of the example strings: it keys purely on character
 * structure, so it generalizes to any such input. And because non-linguistic
 * input carries no language, the same path serves every language — the
 * bilingual ratchet holds by construction. It only ever REDIRECTS honestly; it
 * never feigns understanding (PRINCIPLES.md: no impostor printf of "knowledge").
 *
 * Placed right after mod_repair so a noise turn is recognized before any content
 * module can mis-claim it (mod_code used to read "!@#$%^&*()" as a code snippet;
 * mod_social used to greet "asdfghjkl"). It declines (returns 0) for anything
 * that looks like language, so normal turns reach the rest of the registry. */
static int mod_input(Brain *b, const char *norm, const char *raw,
                     char *out, size_t out_size) {
    (void)raw;
    size_t len = strlen(norm);
    if (len == 0) return 0;          /* empty turns are dropped by the I/O shell */

    size_t nalpha = 0, ndigit = 0, npunct = 0;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)norm[i];
        if (isalpha(c)) nalpha++;
        else if (isdigit(c)) ndigit++;
        else if (!isspace(c)) npunct++;
    }

    /* (1) Punctuation/symbols only — no letters, no digits, at least one mark.
     * Defer dot/dash/slash sequences: those are a *structured* code (Morse),
     * owned by mod_symbolic, not formless noise. The boundary is honest — this
     * module claims punctuation only when it is not a recognized symbolic form. */
    if (nalpha == 0 && ndigit == 0 && npunct > 0) {
        int morse_only = 1;
        for (size_t i = 0; i < len; i++) {
            char c = norm[i];
            if (c != '.' && c != '-' && c != '/' && !isspace((unsigned char)c)) {
                morse_only = 0; break;
            }
        }
        /* gen425 — SI CEDE AL MORSE SOLO SE IL MORSE LO PRENDE.
         *
         * «.», «-» e «/» sono l'alfabeto del morse, quindi questo ramo cedeva
         * loro il turno — ma il riconoscitore simbolico ne vuole almeno tre, e
         * uno o due simboli cadevano nel vuoto FRA I DUE, fino al muro cieco.
         * Erano esattamente i tre caratteri che la classe 1 delle classi
         * misurate segnalava da giorni, mentre gli altri ventinove ricevevano la
         * risposta giusta.
         *
         * Quanti simboli servano perche' un morse sia un morse e' conoscenza. */
        long morse_min = 3;
        if (b && b->kb) {
            const char *mq[1] = { NULL };
            char mv[1][KB_TERM_LEN];
            if (kb_match(b->kb, "morse_min_symbols", mq, 1, mv, 1) > 0) {
                char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mv[0]);
                long v = strtol(kb_dequote(mb), NULL, 10);
                if (v > 0) morse_min = v;
            }
        }
        /* gen427 — E CON ALMENO DUE SIMBOLI DIVERSI. «.....» ha la lunghezza di
         * un morse ma non ne ha la forma: un morse e' un'alternanza, una fila
         * di cinque punti e' un'ellissi. Anche quanti simboli DISTINTI servano
         * e' conoscenza, come la loro quantita' minima. */
        long morse_distinct = 1;
        if (b && b->kb) {
            const char *dq[1] = { NULL };
            char dv[1][KB_TERM_LEN];
            if (kb_match(b->kb, "morse_min_distinct_symbols", dq, 1, dv, 1) > 0) {
                char db[KB_TERM_LEN]; snprintf(db, sizeof db, "%s", dv[0]);
                long v = strtol(kb_dequote(db), NULL, 10);
                if (v > 0) morse_distinct = v;
            }
        }
        long seen_dot = 0, seen_dash = 0, seen_slash = 0;
        for (size_t i = 0; i < len; i++) {
            if (norm[i] == '.') seen_dot = 1;
            else if (norm[i] == '-') seen_dash = 1;
            else if (norm[i] == '/') seen_slash = 1;
        }
        long ndistinct = seen_dot + seen_dash + seen_slash;
        if (morse_only && (long)len >= morse_min && ndistinct >= morse_distinct)
            return 0;                                    /* lo nomina il simbolico */
        kb_term_say(b, "punctuation_only", NULL, 0, out, out_size);
        return 1;
    }

    /* (0) UN LETTERALE E BASTA — e QUALI forme siano letterali e' conoscenza.
     *
     * gen427 — «-12.5», «100.5», «14:30», «9:15», «$1000» finivano tutti nel
     * muro cieco, e il ramo (2) qui sotto ne prendeva solo una parte: sapeva
     * leggere le cifre e il segno, e nient'altro. La differenza fra «100» e
     * «100.5» non e' una capacita' in piu': e' UNA RIGA DI FORMA in piu', e
     * stava in C.
     *
     * Ora la forma sta in `kb/core/literals.p0`, scritta sui CARATTERI
     * (`chars/2`), e il motore fa tre cose sole: passa la superficie alla KB,
     * riceve il GENERE, e dice la frase che il genere dichiara. Una notazione
     * nuova — un'altra valuta, un altro formato di orario, una percentuale —
     * costa una riga di KB e nessuna ricompilazione.
     *
     * Il ramo (2) resta sotto come struttura secondaria: se la KB dei letterali
     * non c'e', i numeri interi si nominano lo stesso. */
    if (b && b->kb) {
        /* La superficie si prova come e' stata SCRITTA e come e' stata
         * canonicalizzata: «XVIII» e' un numerale romano solo in maiuscolo (in
         * minuscolo «mix» e «did» sarebbero numerali anche loro), e la forma
         * canonica perde le maiuscole. Due tentativi, nessuna conoscenza in C. */
        /* Un letterale e' CORTO per natura, e la domanda non si fa su una frase:
         * guardare i caratteri di un turno lungo costa e non puo' concludere
         * niente. Quanto corto e' un fatto (`lone_literal_max_length/1`). */
        long lit_max = 24;
        {
            const char *mq[1] = { NULL };
            char mv[1][KB_TERM_LEN];
            if (kb_match(b->kb, "lone_literal_max_length", mq, 1, mv, 1) > 0) {
                char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mv[0]);
                long v = strtol(kb_dequote(mb), NULL, 10);
                if (v > 0) lit_max = v;
            }
        }
        /* IL GREZZO SI GUARDA QUANDO E' DAVVERO QUESTO TURNO.
         *
         * La forma canonica perde informazione che alla FORMA serve: le
         * maiuscole («XVIII» diventa «xviii», e in minuscolo «mix» sarebbe un
         * numerale romano) e i simboli che la canonicalizzazione scioglie in
         * parole («50%» diventa «50 percent»). Un letterale va letto come e'
         * stato scritto.
         *
         * Ma il grezzo non e' sempre di questo turno: il ricovero della
         * riparazione ridispaccia «what is 21 plus 10» tenendo il grezzo «21»
         * del turno che ha riempito lo slot, e leggerlo faceva rispondere «e' il
         * numero 21» a una domanda che ormai era un'addizione (misurato:
         * repair.p0t). La prova che distingue i due casi e' esatta e non e' una
         * regola di pollice: SE IL GREZZO SI CANONICALIZZA IN QUESTO NORM,
         * allora e' questo turno scritto a modo suo; altrimenti e' un altro
         * turno e non va guardato. */
        const char *cased = NULL;
        if (raw && *raw && norm && (long)strlen(raw) <= lit_max) {
            if (strcasecmp(raw, norm) == 0) cased = raw;
            else {
                char cn[256];
                brain_canonical(b, raw, cn, sizeof cn);
                if (strcmp(cn, norm) == 0) cased = raw;
            }
        }
        const char *surf[2] = { cased, norm };
        for (size_t si = 0; si < 2; si++) {
            if (!surf[si] || !*surf[si]) continue;
            if ((long)strlen(surf[si]) > lit_max) continue;
            if (si == 1 && surf[0] && strcmp(surf[0], surf[1]) == 0) continue;
            char q[KB_TERM_LEN];
            if (snprintf(q, sizeof q, "\"%s\"", surf[si]) >= (int)sizeof q) continue;
            const char *lq[2] = { q, NULL };
            char kind[1][KB_TERM_LEN];
            if (kb_match(b->kb, "lone_literal_kind", lq, 2, kind, 1) != 1) continue;
            const char *sq[2] = { kind[0], NULL };
            char tmpl[1][KB_TERM_LEN];
            if (kb_match(b->kb, "lone_literal_say", sq, 2, tmpl, 1) != 1) continue;
            char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", tmpl[0]);
            /* Alcuni generi si NOMINANO e basta (un numero, un orario); altri si
             * TRADUCONO — un numerale romano vale un numero, una misura si dice
             * per esteso. Se la KB sa renderla, si dice la resa. */
            char shown[KB_TERM_LEN];
            snprintf(shown, sizeof shown, "%s", surf[si]);
            const char *rq[3] = { kind[0], q, NULL };
            char rendered[1][KB_TERM_LEN];
            if (kb_match(b->kb, "lone_literal_render", rq, 3, rendered, 1) == 1) {
                char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", rendered[0]);
                snprintf(shown, sizeof shown, "%s", kb_dequote(rb));
            }
            /* La superficie che si RIDICE e' quella che l'utente ha scritto: se
             * ha scritto «50PERC» e la forma ha combaciato sulla canonica
             * «50perc», rispondergli «50perc» sarebbe rinominare quello che ha
             * detto — lo stesso difetto di «u» letto «you». */
            const char *say_surface = cased ? cased : surf[si];
            const KbResponseSlot sl[] = { { "shown", shown }, { "surface", say_surface } };
            char msg[400];
            if (kb_response_slots(b, kb_dequote(tb), sl, 2, msg, sizeof msg)) {
                put(msg, out, out_size);
                return 1;
            }
        }
    }

    /* The remaining shapes are single tokens; multi-word input is linguistic. */
    char buf[256];
    if (len >= sizeof buf) return 0;
    memcpy(buf, norm, len + 1);
    char *w[64];
    size_t nw = split_words(buf, w, 64);
    if (nw != 1) return 0;
    char *tok = strip_edge_punct(w[0]);
    size_t tlen = strlen(tok);
    if (tlen == 0) return 0;

    /* (2) UN NUMERO NUDO, senza operatori: non c'e' niente da calcolare, e la
     * risposta onesta e' dirlo nominandolo.
     *
     * gen425 — LA SOGLIA ERA CABLATA A QUATTRO CIFRE, con un commento che la
     * giustificava «per moduli futuri» che non sono mai arrivati. L'effetto,
     * misurato dalle classi misurate:
     *
     *     5     ->  I don't understand that yet.
     *     42    ->  I don't understand that yet.
     *     123   ->  I don't understand that yet.
     *     1234  ->  That's just the number 1234 with nothing to do — …
     *
     * Un solo numero cablato spiegava i fallimenti di tre classi: le dieci cifre
     * della classe 1, i numeri della 2 e quelli della 3. Ora la soglia e' un
     * fatto (`bare_number_min_digits/1`) e vale UNO: ogni numero nudo si nomina.
     *
     * La precedenza fra moduli e' il modo giusto di riservarsi i numeri corti —
     * un modulo che li vuole si registra prima — e una soglia di lunghezza non
     * lo era: negava a tutti per riservare a nessuno.
     *
     * Il segno fa parte del numero: «-100» e' un numero quanto «100», e
     * lasciarlo fuori era la stessa svista in piccolo. */
    /* IL SEGNO E' PARTE DEL NUMERO, e va anche RIDETTO: `strip_edge_punct` lo
     * toglie, e la prima stesura rispondeva «the number 100» a «-100», cioe'
     * rinominava il numero mentre lo nominava. Si guarda il token com'era. */
    const char *shown = tok;
    if ((w[0][0] == '-' || w[0][0] == '+') && isdigit((unsigned char)w[0][1]))
        shown = w[0];
    const char *tnum = tok;
    if ((*tnum == '-' || *tnum == '+') && tnum[1]) tnum++;
    int all_digit = *tnum != '\0';
    for (const char *p = tnum; *p; p++)
        if (!isdigit((unsigned char)*p)) { all_digit = 0; break; }
    size_t ndig = strlen(tnum);
    long need = 1;
    if (b && b->kb) {
        const char *mq[1] = { NULL };
        char mv[1][KB_TERM_LEN];
        if (kb_match(b->kb, "bare_number_min_digits", mq, 1, mv, 1) > 0) {
            char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mv[0]);
            long v = strtol(kb_dequote(mb), NULL, 10);
            if (v > 0) need = v;
        }
    }
    if (all_digit && (long)ndig >= need) {
        char msg[160];
        {   const KbResponseSlot _rs[] = { { "shown", shown } };
          kb_term_say(b, "that_s_just_the_number_x_with_nothing_to_do", _rs, 1, msg, sizeof msg); }
        put(msg, out, out_size);
        return 1;
    }

    /* (3) Keyboard-mash letters: a single all-alphabetic token with the shape of
     * noise — no vowel at all, one character repeated, a run of >=4 identical
     * letters, or an implausibly long consonant run (>=6) — that the KB does not
     * recognize. Thresholds are conservative so real words never trip it
     * ("strengths" peaks at 5 consonants; "rhythm" is too short here). */
    if (tlen >= 6) {
        int all_alpha = 1;
        for (size_t i = 0; i < tlen; i++)
            if (!isalpha((unsigned char)tok[i])) { all_alpha = 0; break; }
        if (all_alpha) {
            size_t vowels = 0, distinct = 0;
            size_t run = 1, max_run = 1, cons = 0, max_cons = 0;
            int seen[26] = {0};
            for (size_t i = 0; i < tlen; i++) {
                char c = tok[i];
                /* 'y' counts as a vowel here so consonant-only words that lean
                 * on it ("rhythm", "syzygy") are not mistaken for noise. */
                int v = (c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='y');
                if (v) vowels++;
                if (c >= 'a' && c <= 'z' && !seen[c-'a']) { seen[c-'a']=1; distinct++; }
                if (i > 0 && c == tok[i-1]) { if (++run > max_run) max_run = run; }
                else run = 1;
                if (!v) { if (++cons > max_cons) max_cons = cons; } else cons = 0;
            }
            int known = 0;
            if (b && b->kb) {
                char desc[256];
                known = kb_knows_pred(b->kb, tok) ||
                        kb_describe_entity(b->kb, tok, desc, sizeof desc);
            }
            int noise = (vowels == 0) || (distinct == 1) ||
                        (max_run >= 4) || (max_cons >= 6);
            if (noise && !known && !is_stopword(b, tok)) {
                kb_term_say(b, "that_doesn_t_look_like_words_to_me_did_a_key", NULL, 0, out, out_size);
                return 1;
            }
        }
    }
    return 0;
}

/* The registry: an ordered list of cooperating parts. To add or remove a
 * behaviour, touch only this table — not brain_respond()'s control flow.
 * (This table is also reified into the KB as module(...) facts at birth, so
 * the agent's self-description cannot drift from its real structure.) */
static const Module registry[] = {
    /* gen335: FIRST — but gated strictly on the loop signal (input echoes parrot0's own
     * last reply), so it preempts a mirror loop with a fresh KB topic and passes every
     * normal turn straight through. */
    {"initiative", mod_initiative},
    /* gen495: un PIANO su strumenti corre prima delle azioni singole, perche'
     * «analizza tutti i sorgenti» contiene anche la superficie di una lettura
     * sola e verrebbe altrimenti soddisfatto a meta'. */
    {"toolplan",  mod_toolplan},
    {"piact",     mod_piact},
    {"compose",   mod_compose},
    /* gen510: le forme di lezione dichiarate prioritarie in KB
     * (`turn_form_priority(Forma, early)`) si leggono prima di ogni lettore
     * generico: una lezione deve raggiungere il proprio lettore.
     * gen512: e prima della RIPARAZIONE. Il modulo si dichiarava «in testa al
     * registro» ma stava dopo `repair`, che chiedeva «What number should I use
     * for «it»?» a «when you don't have the steps then say what problem it
     * solves»: il pronome sta dentro la superficie di una mossa nota, e non
     * c'e' niente da riparare. Ogni forma `early` apre con un'ancora letterale
     * o esige una situazione nota, quindi non puo' togliere un turno a chi
     * viene dopo (controllato sulle dodici forme `early` del gen512). */
    {"lessonform", mod_lesson_form},
    {"repair",    mod_repair},
    /* M2: la menzione corre PRIMA del lettore universale. Misurato in italiano:
     * «il termine sebbene è un marcatore» veniva letto come appartenenza con
     * soggetto `termine_sebbene`, cioe' la parola di cui si parla finiva
     * inglobata nel sintagma che la nomina. Chi dichiara di menzionare una
     * parola deve poterlo fare prima che la frase venga interpretata. */
    {"mention",   mod_mention},
    {"input",     mod_input},
    /* gen420: la MOSSA prima del contenuto. «forget that my name is franco»
     * contiene un'asserzione che piu' moduli sanno leggere, e ognuno se la
     * prendeva a turno; registrarsi qui e' l'unico modo di non inseguirli. */
    {"forget",    mod_forget},
    /* gen335+: moved earlier so riddle/story handlers claim before coref (174). */
    /* gen382c: l'atto di INSEGNARE una risposta corre prima del motore che le
     * consuma — altrimenti "quando ti chiedo di X rispondi Y" verrebbe letto
     * come una domanda su X invece che come l'istruzione che e'. */
    /* gen382h: insegnare una REGOLA con variabili corre prima di chi legge le
     * frasi come domande — "if someone is a X then they are a Y" ha la forma di
     * un condizionale e il contenuto di una quantificazione. */
    /* (gen512: `lessonform` e' salito davanti a `repair`, qui sopra.) */
    {"teachconstruction", mod_teach_construction},
    /* M1: cio' che una LEZIONE ha reso leggibile si legge prima che un modulo
     * generico risponda. Vale solo per i pattern nati da una lezione. */
    {"taughtframe", mod_taught_frame},
    {"teachrule",  mod_teach_rule},
    {"teachreply", mod_teach_reply},
    /* SC2-B: una domanda su cio' che un DOCUMENTO riporta corre prima dei
     * motori generici, che la leggevano come una domanda sul mondo e finivano
     * a muro sul primo sostantivo. Il cancello e' stretto — servono claim
     * osservate e una evidenza derivata da una cue viva — quindi un turno
     * ordinario passa oltre. Dopo gli atti didattici, perche' insegnare o
     * ritrattare una locuzione contiene la locuzione stessa. */
    {"claimq",    mod_claim_question},
    {"qa",        mod_qa},
    {"gen",       mod_gen},
    /* deep-reasoning M3: the budgeted multi-hop inference loop. Fires only on the
     * "think deeply" trigger (deep_reason_fresh), so it claims a deep-reason turn
     * before mod_knowledge sees the embedded question, and passes everything else. */
    {"deepreason", mod_deep_reason},
    {"count",     mod_count},
    {"namestart", mod_namestart},
    {"wordquery", mod_wordquery},
    {"sequence",  mod_sequence},
    {"spell",     mod_spell},
    {"world",     mod_world},
    {"translate", mod_translate},
    {"synth",     mod_synth},
    {"induce",    mod_induce},
    {"verify",    mod_verify},
    {"memory",    mod_memory},
    {"loop",      mod_loop},
    {"meta",      mod_meta},
    {"strategy",  mod_strategy},
    {"counterfactual", mod_counterfactual},
    {"whatifnot", mod_whatifnot},
    {"robust",    mod_robust},
    {"calibrate", mod_calibrate},
    {"abduce",    mod_abduce},
    {"role",      mod_role},
    {"self",      mod_self},
    {"archetype", mod_archetype},
    {"fewshot",   mod_fewshot},
    {"compare",   mod_compare},
    /* gen265: BEFORE the numeric modules — a rules spec is full of numbers and
     * sums, and arith/wordproblem would claim it ("6.") ahead of recognition.
     * The gate is strict (>=2 ordered rule markers + a KB request cue + length),
     * so genuine arithmetic never reaches it. */
    {"rulespec",  mod_rulespec},
    {"algebra",   mod_algebra},
    /* gen423: l'operatore DICHIARATO corre prima del calcolo cablato. Non lo
     * sostituisce — mod_arith resta per tutto il resto — ma la forma semplice
     * «A op B» passa dalla KB, cosi' un operatore nuovo costa due righe di
     * conoscenza e zero C. */
    /* gen427: VERIFICARE prima di CALCOLARE. «2+2=4» contiene un «+», e chi
     * calcola e basta risponde «4» a chi ha gia' scritto 4 — cioe' non risponde
     * alla domanda posta, che era «e' vero?». */
    {"claim",     mod_claim},
    {"operator",  mod_operator},
    {"arith",     mod_arith},
    {"plan",      mod_plan},
    {"wordproblem", mod_wordproblem},
    {"agent",     mod_agent},
    {"search",    mod_search},
    {"tool",      mod_tool},
    {"quantity",  mod_quantity},
    {"cause",     mod_cause},
    {"same",      mod_same},
    {"analogy",   mod_analogy},
    {"conj",      mod_conj},
    {"coref",     mod_coref},
    {"bench",     mod_bench},
    {"reader",    mod_reader},
    {"shell",     mod_shell},
    /* A closed code register plus a code question is stronger evidence than a
     * generic lexical answer frame. codeast has its own structural gate and
     * declines ordinary prose, so let it avoid an exhaustive relational scan
     * of mixed `statements; what is X` turns. */
    {"codeast",   mod_codeast},
    /* teach-comprehension: answer a question about a TAUGHT binary relation via a
     * teachable answer_frame(Cue, Pred) — before mod_knowledge, which would else
     * mis-claim the turn ("Hmm, I don't know about <first word>"). */
    {"answerframe", mod_answer_frame},
    /* gen309: superlative aggregation over a relation via a teachable
     * aggregate_frame(Cue, Pred, ReturnArg, Mode) — a fold (group+count+extremum),
     * before mod_knowledge which would else mis-claim "which river ...?". */
    {"aggregate", mod_aggregate},
    /* gen313: code modules must claim code queries before mod_knowledge's
     * describe_cue handler intercepts "define"/"defines" turns. All three
     * code entry points have tight gates (code-keyword + structure pattern)
     * so they never claim non-code queries. */
    {"code",      mod_code},
    {"knowledge", mod_knowledge},
    {"symbolic",  mod_symbolic},
    {"summary",   mod_summary},
    {"discourse", mod_discourse},
    {"pragma",    mod_pragma},
    {"family",    mod_family},
    {"personal",  mod_personal},   /* gen335: user self-facts; AFTER family so "my father
                                    * works in a bank" stays a family statement, not a job */
    /* gen426: un token solo si classifica PRIMA del sociale. La «mossa per
     * eliminazione» di mod_social — una parola sola al primo turno e' contatto
     * fatico — acchiappava «what», «dog» e «qzxv» insieme ai saluti veri, e le
     * classi misurate mostravano sei turni diversi con la stessa risposta E la
     * stessa firma. I saluti restano a lui: mod_lone li lascia passare. */
    {"lone",      mod_lone},
    {"social",    mod_social},
    {"chitchat",  mod_chitchat},
    {"reqgen",    mod_reqgen},
    {"learn",     mod_learn},
    /* Dopo `learn` di proposito: «learn "…" to ask what kind of gap» CONTIENE la
     * cue del referto, e messo prima il modulo si mangiava la frase che lo stava
     * insegnando. Resta comunque prima di `smalltalk`, che era chi rubava la
     * domanda quando il referto non esisteva. */
    {"gapreport", mod_gapreport},
    /* gen331: after every faculty that could genuinely serve the turn, and before
     * the conversational fallback — so a tool request in a tools-off mode hears
     * "I understood, I am not permitted" instead of "I don't understand". */
    {"toolpolicy", mod_toolpolicy},
    {"smalltalk", mod_smalltalk},   /* gen240: last-resort conversational continuity */
};
static const size_t registry_len = sizeof registry / sizeof registry[0];

/* gen128: true if `name` is a real module in the registry. */
static int is_registry_module(const char *name) {
    for (size_t i = 0; i < registry_len; i++)
        if (strcmp(registry[i].name, name) == 0) return 1;
    return 0;
}

/* gen208: dispatch one planner clause through the registry (defn for the prototype
 * above compose_plan). Canonicalizes the clause exactly like brain_respond, then walks
 * the registry first-match-wins, SKIPPING compose so the planner cannot re-enter
 * itself, and also skipping repair (a sub-goal must not open a clarification). Returns
 * 1 with the claiming module's reply in `out`, else 0. Bounded: one pass, no recursion
 * into compose_plan. */
/* gen382s: la stessa coppia normalize+canonicalize_lang che ogni turno subisce
 * prima del dispatch, esposta perche' sia ispezionabile. Vedi brain.h. */
size_t brain_canonical(Brain *b, const char *input, char *out, size_t out_size) {
    if (!b || !input || !out || out_size == 0) return 0;
    char norm[256];
    normalize(input, norm, sizeof norm);
    /* gen511: dentro un turno il testo e' un frammento (un'ancora, un valore,
     * la clausola di un replay): ha la sua lingua ma non sposta quella del
     * discorso — vedi `canonicalize_fragment`. */
    if (b->respond_depth > 0) {
        canonicalize_fragment(b, norm, out, out_size);
        return strlen(out);
    }
    /* La lingua del turno si rileva PRIMA di canonicalizzare, esattamente come in
     * brain_respond: le parole funzione sono scoped per lingua, quindi ispezionare
     * senza rilevare mostrerebbe una forma che il turno vero non produce mai. */
    detect_set_language(b, norm);
    canonicalize_lang(b, norm, out, out_size);
    return strlen(out);
}

/* ⛔ gen502 — UN FRAMMENTO PERDEVA LA LETTURA GLOBALE **E** LA POLITICA.
 *
 * Questo dispatch non passava dal cancello di cessione ne' dalle due passate del
 * titolo: dentro un frammento una facolta' governata parlava lo stesso, e una
 * facolta' retrocessa poteva vincere. Erano due buchi nella stessa apertura —
 * la decomposizione e' una VISTA, e una vista non e' un'esenzione dalle regole
 * del turno che l'ha prodotta. La lettura globale la porta `active_turn_norm`
 * (vedi brain_respond); qui si rimette la condotta. */
/* gen513 — la misura di un PARAGRAFO, non di una riga di chat: un lead di
 * enciclopedia sta fra 600 e 3000 byte — un lead di 500 parole ne fa quasi
 * tremila. I tre buffer del turno la seguono. */
#define P0_TURN_MAX 4096

static int dispatch_one(Brain *b, const char *clause, char *out, size_t out_size) {
    if (!b || !clause || !*clause || out_size == 0) return 0;
    char norm[P0_TURN_MAX];
    normalize(clause, norm, sizeof norm);
    char canon[P0_TURN_MAX];
    canonicalize_lang(b, norm, canon, sizeof canon);
    char (*demoted)[KB_TERM_LEN] = NULL;
    size_t ndemoted = 0;
    if (b->kb) {
        const char *dq[2] = { NULL, "fallback" };
        if (!kb_match_all(b->kb, "module_claim_right", dq, 2, &demoted, &ndemoted))
            ndemoted = 0;
    }
    int claimed = 0;
    for (int pass = 0; !claimed && pass < 2; pass++)
    for (size_t i = 0; i < registry_len; i++) {
        if (strcmp(registry[i].name, "compose") == 0) continue; /* no re-entry */
        if (strcmp(registry[i].name, "repair") == 0) continue;  /* no clarification */
        int is_demoted = 0;
        for (size_t g = 0; g < ndemoted && !is_demoted; g++)
            if (strcmp(demoted[g], registry[i].name) == 0) is_demoted = 1;
        if ((pass == 0) == (is_demoted != 0)) continue;
        if (p0_faculty_yields(b, registry[i].name, "open", canon, clause)) continue;
        if (registry[i].handle(b, canon, clause, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            claimed = 1;
            break;
        }
    }
    free(demoted);
    return claimed;
}

/* gen128: re-run the first-match-wins dispatch over a stored turn with module
 * `suppress` skipped. Writes the claiming module's name into `who` and its reply
 * into `out`; returns 1 if some module claimed it, 0 if it fell through to the
 * honest fallback (out then holds that fallback line). This is parrot0
 * simulating its own counterfactual self, so we protect the live conversation
 * state: the volatile last_reply/last_module are snapshotted and restored, and
 * the trace is left untouched (the candidate handlers write only to `out`; any
 * KB assertion they repeat for this same turn is idempotent). */
/* gen141: dispatch a (possibly reconstructed) turn through the registry, skipping
 * the repair module itself so a resumed turn cannot re-open a clarification. Unlike
 * replay_dispatch this is NOT footprint-free: a resumed assertion really learns and
 * a resumed query really runs — resuming the original intent is the whole point. */
static int repair_dispatch(Brain *b, const char *canon, const char *raw,
                           char *out, size_t out_size) {
    for (size_t i = 0; i < registry_len; i++) {
        if (strcmp(registry[i].name, "repair") == 0) continue;
        if (registry[i].handle(b, canon, raw, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            return 1;
        }
    }
    not_understood(b, canon, raw, out, out_size);
    return 0;
}

/* gen142 (E3): peel a leading DISCOURSE-MARKER opener off a turn and re-dispatch
 * the residue through the WHOLE registry, so a content task survives the social
 * wrapper ("anyway, is socrates a man" -> "Yes."; "by the way what is 2 plus 2"
 * -> "4."). This runs as a pre-dispatch normalization in brain_respond — BEFORE
 * the registry — because a content module earlier than pragma would otherwise
 * mis-parse the wrapped turn (e.g. the extra opener tokens shift memory's
 * "what is my X" window onto "plus"). A channel-management opener is not content;
 * normalizing it away is the same gesture as canonicalize_lang, one level up.
 *
 * The peel is conservative: it fires only when (a) a real discourse opener leads,
 * (b) there is residue after it, and (c) some module ACTUALLY claims the residue.
 * If the residue is unclaimed we return 0 and the original turn is dispatched
 * normally (so e.g. "anyway, i guess maybe" still reaches mod_pragma's hesitation
 * move on its own shape). The RAW residue is rebuilt by skipping the same leading
 * word-count from the original input, preserving proper-name casing ("well,
 * remember my dog is Rex" keeps "Rex"). */
/* gen505y — l'esecutore delle lezioni di condotta (kb/core/network.p0 §5 e
 * ovunque una condotta sia un fatto). Un turno che contiene la cue di una
 * `conduct_lesson1(Cue, Pred, Value)` ritira Pred/1 e asserisce Pred(Value);
 * una `conduct_lesson2(Cue, Pred, Key, Value)` fa lo stesso su Pred(Key, _).
 * La frase di conferma e' `conduct_lesson_reply(Pred, Value, Testo)` se la KB
 * ne ha una, altrimenti il template generico. Vale dal turno dopo, e si
 * ritratta insegnando la condotta opposta. */
static int try_conduct_lesson(Brain *b, const char *norm, const char *raw,
                              char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char low[512];
    snprintf(low, sizeof low, "%s", raw && *raw ? raw : norm);
    for (char *c = low; *c; c++) *c = (char)tolower((unsigned char)*c);
    for (int arity = 1; arity <= 2; arity++) {
        const char *pred = arity == 1 ? "conduct_lesson1" : "conduct_lesson2";
        char (*rows)[KB_TERM_LEN] = NULL; size_t n = 0;
        const char *q[4] = { NULL, NULL, NULL, NULL };
        if (!kb_match_all(b->kb, pred, q, (size_t)(arity + 2), &rows, &n)) { free(rows); continue; }
        for (size_t i = 0; i < n; i++) {
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", rows[i]);
            const char *cue = kb_dequote(cb);
            if (!*cue || (!kb_text_has_surface(low, cue) && !kb_text_has_surface(norm, cue))) continue;
            char fact_pred[1][KB_TERM_LEN], key[1][KB_TERM_LEN], val[1][KB_TERM_LEN];
            const char *pq[4] = { rows[i], NULL, NULL, NULL };
            if (kb_match(b->kb, pred, pq, (size_t)(arity + 2), fact_pred, 1) != 1) continue;
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_SESSION);
            char shown_key[KB_TERM_LEN] = "", shown_val[KB_TERM_LEN] = "";
            if (arity == 1) {
                const char *vq[3] = { rows[i], fact_pred[0], NULL };
                if (kb_match(b->kb, pred, vq, 3, val, 1) != 1) { kb_set_origin(b->kb, prev); continue; }
                kb_retract_pred(b->kb, fact_pred[0]);
                const char *a[1] = { val[0] };
                kb_assert(b->kb, fact_pred[0], a, 1);
                snprintf(shown_val, sizeof shown_val, "%s", val[0]);
            } else {
                const char *kq[4] = { rows[i], fact_pred[0], NULL, NULL };
                if (kb_match(b->kb, pred, kq, 4, key, 1) != 1) { kb_set_origin(b->kb, prev); continue; }
                const char *vq[4] = { rows[i], fact_pred[0], key[0], NULL };
                if (kb_match(b->kb, pred, vq, 4, val, 1) != 1) { kb_set_origin(b->kb, prev); continue; }
                const char *rm[2] = { key[0], NULL };
                kb_retract_match(b->kb, fact_pred[0], rm, 2);
                const char *a[2] = { key[0], val[0] };
                kb_assert(b->kb, fact_pred[0], a, 2);
                snprintf(shown_key, sizeof shown_key, "%s", key[0]);
                snprintf(shown_val, sizeof shown_val, "%s", val[0]);
            }
            kb_set_origin(b->kb, prev);
            char fp[KB_TERM_LEN]; snprintf(fp, sizeof fp, "%s", fact_pred[0]);
            free(rows);
            char reply[1][KB_TERM_LEN];
            const char *rq[3] = { fp, shown_val, NULL };
            if (kb_match(b->kb, "conduct_lesson_reply", rq, 3, reply, 1) == 1) {
                char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", reply[0]);
                put(kb_dequote(rb), out, out_size);
            } else {
                const KbResponseSlot sl[] = { { "pred", fp },
                                              { "key", shown_key[0] ? shown_key : fp },
                                              { "value", shown_val } };
                kb_response_slots(b, "conduct_lesson_taught", sl, 3, out, out_size);
            }
            return 1;
        }
        free(rows);
    }
    return 0;
}

static int pragma_peel(Brain *b, const char *canon, const char *raw,
                       char *out, size_t out_size) {
    char buf[256];
    size_t len = strlen(canon);
    if (len == 0 || len >= sizeof buf) return 0;
    memcpy(buf, canon, len + 1);
    char *w[64];
    size_t nw = split_words(buf, w, 64);
    if (nw == 0) return 0;

    size_t skip = 0;
    if (!is_discourse_opener(b, w, nw, &skip) || skip >= nw) return 0;

    char residue[256]; size_t off = 0; residue[0] = '\0';
    for (size_t i = skip; i < nw && off + 1 < sizeof residue; i++)
        off += (size_t)snprintf(residue + off, sizeof residue - off,
                                "%s%s", i > skip ? " " : "", w[i]);
    if (!residue[0]) return 0;

    /* matching RAW residue: skip the same leading word count (and a trailing
     * comma the opener often carries), keep original casing. */
    char raw_res[256]; { const char *p = raw ? raw : ""; size_t s = 0;
        while (*p && s < skip) {
            while (*p && isspace((unsigned char)*p)) p++;
            while (*p && !isspace((unsigned char)*p)) p++;
            s++;
        }
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        snprintf(raw_res, sizeof raw_res, "%s", p);
    }

    for (size_t i = 0; i < registry_len; i++) {
        if (registry[i].handle(b, residue, raw_res, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            return 1;
        }
    }
    return 0;
}

/* ── gen513 — L'INCISO CHE APRE LA FRASE NON E' LA FRASE ────────────────────
 *
 * «In the narrowest sense of the word, it consists of a flat plate and a
 * gnomon» (meridiana, piolo 150 della scala) riceveva *«I looked up
 * «narrowest» but found nothing»*: l'acquisizione si prendeva il turno per una
 * parola dell'INCISO, e la proposizione — che parrot0 sa leggere benissimo da
 * sola — non arrivava a nessuno.
 *
 * E' la stessa mossa di `pragma_peel` qui sopra, un gradino piu' generale: li'
 * si sbuccia un'apertura di discorso DICHIARATA, qui una circostanza che la
 * punteggiatura delimita da se'. La prosa d'enciclopedia ne e' piena — «In the
 * past, …», «Together with rapid cooling, …», «Despite its appearance, …» — e
 * nessuna di quelle formule si puo' elencare: sono infinite.
 *
 * La disciplina e' quella di `pragma_peel`, e non si allarga: si prova solo se
 * la virgola sta nelle prime parole (un inciso e' breve; una virgola a meta'
 * frase separa altro), e si CLAIMA solo se un modulo rivendica davvero il
 * residuo. Se nessuno lo vuole, il turno prosegue esattamente com'era.
 *
 * Quante parole possa essere lungo un inciso e' un fatto della KB
 * (`adjunct_max_words/1`): il motore non decide una soglia di lingua. */
static int adjunct_peel(Brain *b, const char *canon, const char *raw,
                        char *out, size_t out_size) {
    if (!b || !b->kb || !canon || !raw) return 0;
    if (strchr(canon, '?')) return 0;          /* una domanda non si sbuccia qui */
    const char *comma = strchr(raw, ',');
    if (!comma || comma == raw) return 0;
    int maxw = 8;
    { char v[1][KB_TERM_LEN]; const char *q[1] = { NULL };
      if (kb_match(b->kb, "adjunct_max_words", q, 1, v, 1) == 1) {
          int n = atoi(kb_dequote(v[0])); if (n > 0) maxw = n; } }
    int words = 0;
    for (const char *p = raw; p < comma; p++)
        if (isspace((unsigned char)*p) && p + 1 < comma &&
            !isspace((unsigned char)p[1])) words++;
    words++;                                   /* l'ultima parola prima della virgola */
    if (words > maxw) return 0;
    const char *rest = comma + 1;
    while (*rest && isspace((unsigned char)*rest)) rest++;
    if (!*rest) return 0;
    /* ── RI-003 — UN'ESCLUSIONE NON E' UNA PROPOSIZIONE A SE' ──────────────
     *
     * «tell me a country in asia, but do not mention china»: qui l'inciso
     * veniva sbucciato e il RESIDUO ridispacciato da solo. Senza la richiesta
     * davanti, «but do not mention china» e' un turno senza contenuto, e se lo
     * prendeva il registro sociale — «Fair enough, tell me where I went
     * wrong». La richiesta non veniva mai servita.
     *
     * Quali superfici aprano un'esclusione e' conoscenza (`exclusion_marker/1`,
     * grammar.p0): qui non c'e' nessuna parola, si chiede alla KB. Un residuo
     * che si apre cosi' e' il VINCOLO di cio' che lo precede, e il turno deve
     * restare intero perche' chi sceglie il membro possa leggerlo. */
    if (p0_text_has_exclusion(b, rest)) {
        p0_trace(b, "read.adjunct", "«%s» e' un'esclusione: il turno resta intero\n", rest);
        return 0;
    }
    /* 1 ottobre 2026 (L5) — UN INCISO CHE APRE UN MONDO NON E' UNA CIRCOSTANZA.
     * «In reality, you never travel.» veniva sbucciato e il residuo «you never
     * travel» letto come un fatto del mondo vero («Held: you does not travel»):
     * la porta del mondo spariva prima che una forma potesse leggerla. Quali
     * parole aprano un mondo e' conoscenza (`turn_opens_world/1`): qui non
     * c'e' nessuna parola, si chiede alla KB e il turno resta intero. */
    { const char *wq[1] = { "current_turn" };
      if (kb_query(b->kb, "turn_opens_world", wq, 1)) {
          p0_trace(b, "read.adjunct", "l'inciso apre un mondo: il turno resta intero\n");
          return 0;
      } }
    /* 27 settembre 2026 (train-the-smart-agent G9) — la virgola di un ELENCO
     * non e' quella di un inciso: se il residuo continua una lista
     * (`residue_continues_list/1`, KB), il turno resta intero. */
    { char rq[520]; snprintf(rq, sizeof rq, "\"%s\"", rest);
      const char *lq[1] = { rq };
      if (kb_query(b->kb, "residue_continues_list", lq, 1)) {
          p0_trace(b, "read.adjunct", "«%s» continua un elenco: il turno resta intero\n", rest);
          return 0;
      } }
    /* Il residuo dev'essere una proposizione, non un secondo pezzo di elenco:
     * almeno tre parole. */
    { int rw = 1; for (const char *p = rest; *p; p++) if (isspace((unsigned char)*p)) rw++;
      if (rw < 3) return 0; }
    char resid[512]; snprintf(resid, sizeof resid, "%s", rest);
    char cres[512]; cres[0] = '\0';
    brain_canonical(b, resid, cres, sizeof cres);
    const char *use = cres[0] ? cres : resid;
    for (size_t i = 0; i < registry_len; i++) {
        /* 30 settembre 2026 (llm-challenge, giro 1) — QUESTA E' UNA PORTA DI
         * DISPATCH, E LEGGE L'ARBITRATO. «Oh, that happens sometimes!» riceveva
         * «Learned: causes(that, sometimes!).»: la KB dice che chi impara le
         * cause cede un turno espressivo (`faculty_yield_force(cause, open,
         * expressive)`), ma qui le facolta' si chiamavano una per una senza
         * chiedere alla condotta. Le cessioni sono della KB e valgono per ogni
         * strada che consegna un turno. */
        if (p0_faculty_yields(b, registry[i].name, "open", use, resid)) {
            p0_trace(b, "read.adjunct", "%s cede il residuo «%s»\n", registry[i].name, resid);
            continue;
        }
        if (registry[i].handle(b, use, resid, out, out_size)) {
            p0_trace(b, "read.adjunct", "«%s» -> %s\n", resid, registry[i].name);
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            return 1;
        }
    }
    return 0;
}

/* L4 0-bis (29 settembre 2026) — «MARCO THINKS THAT P»: P ACCADE IN UN ALTRO
 * MONDO. Un verbo d'atteggiamento con il suo titolare apre il mondo di chi
 * pensa, crede, dice; la clausola si rilegge come un turno annidato DENTRO quel
 * mondo, e i lettori che esistono scrivono li' senza saperlo (il motore mette
 * nel mondo attivo ogni scrittura di sessione). Quali parole aprano un mondo,
 * quale mondo, quante parole togliere e che cosa dire dopo e' tutto KB:
 * `turn_world_report(current_turn, Mondo, Salto)`, `world_report_reply(Mondo,
 * Testo)`, `world_report_close(Mondo)`. Se la KB non ha una risposta, resta
 * quella della clausola. */
static int world_report_peel(Brain *b, const char *raw, char *out, size_t out_size) {
    if (!b || !b->kb || !raw || !*raw || b->respond_depth > 1) return 0;
    char row[2][KB_TERM_LEN];
    const char *q[3] = { "current_turn", NULL, NULL };
    if (kb_match(b->kb, "turn_world_report", q, 3, row, 1) != 1) return 0;
    const char *q2[3] = { "current_turn", row[0], NULL };
    if (kb_match(b->kb, "turn_world_report", q2, 3, row + 1, 1) != 1) return 0;
    int skip = atoi(row[1]);
    if (skip <= 0) return 0;
    const char *p = raw; int s = 0;
    while (*p && s < skip) {
        while (*p && isspace((unsigned char)*p)) p++;
        while (*p && !isspace((unsigned char)*p)) p++;
        s++;
    }
    while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
    if (!*p) return 0;
    char clause[512]; snprintf(clause, sizeof clause, "%s", p);
    /* una domanda sul mondo di un altro («does Marco think that P?») legge P
     * come AFFERMAZIONE, in un mondo di prova: se la KB lo dice, il punto
     * interrogativo cade */
    {
        const char *sq[1] = { row[0] };
        if (kb_query(b->kb, "world_report_statement", sq, 1)) {
            size_t cl = strlen(clause);
            while (cl && (clause[cl - 1] == '?' || clause[cl - 1] == ' ')) clause[--cl] = '\0';
            if (cl + 1 < sizeof clause) { clause[cl++] = '.'; clause[cl] = '\0'; }
        }
    }
    p0_trace(b, "world.report", "%s «%s»\n", row[0], clause);
    char outer[KB_TERM_LEN]; snprintf(outer, sizeof outer, "%s", kb_context(b->kb));
    /* l'APERTURA e' un atto della KB (`world_report_open/1`): un ponte
     * temporaneo porta per la durata della clausola cio' che un mondo tiene in
     * quello di parrot0, e `world_report_close/1` lo richiude. Si apre nel
     * mondo di parrot0, prima di entrare nel mondo della clausola. */
    {
        const char *oq[1] = { row[0] };
        int po = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_SESSION);
        kb_set_context(b->kb, NULL);
        kb_query(b->kb, "world_report_open", oq, 1);
        kb_set_origin(b->kb, po);
    }
    {
        /* il mondo in cui la clausola si legge: lo stesso, o quello che la
         * KB nomina per lui (`world_report_reads_in/2`) */
        char rin[1][KB_TERM_LEN];
        const char *iq[2] = { row[0], NULL };
        if (kb_match(b->kb, "world_report_reads_in", iq, 2, rin, 1) == 1) kb_set_context(b->kb, rin[0]);
        else kb_set_context(b->kb, row[0]);
    }
    char sub[1024]; sub[0] = '\0';
    char *outer_view = b->active_turn_norm; b->active_turn_norm = NULL;
    brain_respond(b, clause, sub, sizeof sub);
    b->active_turn_norm = outer_view;
    kb_set_context(b->kb, strcmp(outer, "world") ? outer : NULL);
    char said[1][KB_TERM_LEN];
    const char *rq[2] = { row[0], NULL };
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_SESSION);
    size_t got = kb_match(b->kb, "world_report_reply", rq, 2, said, 1);
    const char *cq[1] = { row[0] };
    kb_query(b->kb, "world_report_close", cq, 1);
    kb_set_origin(b->kb, prev);
    if (got == 1) put(kb_dequote(said[0]), out, out_size);
    else if (sub[0]) {
        /* la risposta della clausola, con la cornice che la KB le mette
         * davanti (`world_report_preface/2`: «Reading it your way: …») */
        char pre[1][KB_TERM_LEN];
        if (kb_match(b->kb, "world_report_preface", rq, 2, pre, 1) == 1) {
            char joined[1200];
            snprintf(joined, sizeof joined, "%s%s", kb_dequote(pre[0]), sub);
            put(joined, out, out_size);
        } else put(sub, out, out_size);
    }
    else return 0;
    return 1;
}

/* gen506c — «CAN YOU SAY WHETHER P?» E' LA DOMANDA «P?».
 *
 * Nel banco di comprensione la clausola finale e' spesso avvolta in una
 * formula di richiesta («can you say whether every sailor is a pilot?»), e
 * chi la prendeva era il registro sociale, per la cue «can you»: «I don't have
 * any of my own — I'm parrot0». La formula non e' contenuto: e' un involucro,
 * come l'apri-discorso di pragma_peel un livello sopra. Quali involucri
 * esistano e' conoscenza (`question_wrapper/1`, grammar.p0); il C li toglie e
 * rimette la domanda interna nella forma polare — il verbo copulativo davanti,
 * e la classe dei copulativi e' `clause_copula/1` — poi la ridispaccia intera
 * come un turno. Se nessuno rivendica il residuo, il turno prosegue com'era. */
static int wrapper_peel(Brain *b, const char *canon, const char *raw,
                        char *out, size_t out_size) {
    if (!b || !b->kb || !canon || !*canon) return 0;
    char wraps[32][KB_TERM_LEN];
    const char *q[1] = { NULL };
    size_t nwr = kb_match(b->kb, "question_wrapper", q, 1, wraps, 32);
    char low[512]; size_t li = 0;
    for (const char *p = raw ? raw : ""; *p && li + 1 < sizeof low; p++)
        low[li++] = (char)tolower((unsigned char)*p);
    low[li] = '\0';
    const char *residue = NULL;
    for (size_t i = 0; i < nwr && !residue; i++) {
        char wb[KB_TERM_LEN]; snprintf(wb, sizeof wb, "%s", wraps[i]);
        const char *wr = kb_dequote(wb);
        size_t wl = strlen(wr);
        if (!wl) continue;
        if (!strncmp(canon, wr, wl) && canon[wl] == ' ') residue = canon + wl + 1;
        else if (!strncmp(low, wr, wl) && low[wl] == ' ') residue = low + wl + 1;
    }
    /* assistente utile U6b — la cortesia davanti a una RICHIESTA: «can you
     * explain what inflation is?» chiede «explain what inflation is», non se
     * l'utente sia capace di spiegare. `request_wrapper(Involucro, Richiesta)`:
     * il turno si ridice con la richiesta al posto dell'involucro, senza farne
     * una polare. */
    if (!residue) {
        char rows[32][KB_TERM_LEN];
        const char *rq[2] = { NULL, NULL };
        size_t nrw = kb_match(b->kb, "request_wrapper", rq, 2, rows, 32);
        for (size_t i = 0; i < nrw; i++) {
            char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", rows[i]);
            const char *wr = kb_dequote(rb);
            size_t wl = strlen(wr);
            if (!wl || strncmp(low, wr, wl) || low[wl] != ' ') continue;
            char rep[1][KB_TERM_LEN];
            const char *pq[2] = { rows[i], NULL };
            if (kb_match(b->kb, "request_wrapper", pq, 2, rep, 1) != 1) continue;
            char repb[KB_TERM_LEN]; snprintf(repb, sizeof repb, "%s", kb_dequote(rep[0]));
            char said[600];
            snprintf(said, sizeof said, "%s %s", repb, low + wl + 1);
            size_t sl2 = strlen(said);
            while (sl2 && (said[sl2 - 1] == '?' || said[sl2 - 1] == ' ')) said[--sl2] = '\0';
            p0_trace(b, "read.wrapper", "request «%s»\n", said);
            char sub[1024]; sub[0] = '\0';
            char *outer_view = b->active_turn_norm; b->active_turn_norm = NULL;
            brain_respond(b, said, sub, sizeof sub);
            b->active_turn_norm = outer_view;
            if (!sub[0]) return 0;
            put(sub, out, out_size);
            return 1;
        }
    }
    /* assistente utile U8 — anche la CODA di una domanda e' un involucro:
     * «paris is the capital of spain, right?» chiede «is paris the capital of
     * spain?». Quali code lo siano e' KB (`question_tag/1`). */
    char tagged[512] = "";
    if (!residue) {
        char tags[32][KB_TERM_LEN];
        const char *tq[1] = { NULL };
        size_t nt = kb_match(b->kb, "question_tag", tq, 1, tags, 32);
        char body[512]; snprintf(body, sizeof body, "%s", low);
        size_t bl0 = strlen(body);
        while (bl0 && (body[bl0 - 1] == '?' || body[bl0 - 1] == ' ' || body[bl0 - 1] == '.')) body[--bl0] = '\0';
        for (size_t i = 0; i < nt && !residue; i++) {
            char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", tags[i]);
            const char *tg = kb_dequote(tb);
            size_t tl = strlen(tg);
            if (!tl || bl0 <= tl || strcmp(body + bl0 - tl, tg)) continue;
            snprintf(tagged, sizeof tagged, "%.*s", (int)(bl0 - tl), body);
            size_t gl = strlen(tagged);
            while (gl && (tagged[gl - 1] == ',' || tagged[gl - 1] == ' ')) tagged[--gl] = '\0';
            if (gl) residue = tagged;
        }
    }
    if (!residue || !*residue) return 0;

    char buf[512]; snprintf(buf, sizeof buf, "%s", residue);
    size_t bl = strlen(buf);
    while (bl && (buf[bl - 1] == '?' || buf[bl - 1] == ' ' || buf[bl - 1] == '.')) buf[--bl] = '\0';
    char *w[64]; size_t nw = split_words(buf, w, 64);
    if (nw < 2) return 0;
    size_t cop = nw;
    for (size_t i = 1; i < nw && cop == nw; i++)
        if (lex_class_member(b, "clause_copula", w[i])) cop = i;
    char polar[512]; size_t off = 0; polar[0] = '\0';
    if (cop < nw) {
        off += (size_t)snprintf(polar + off, sizeof polar - off, "%s", w[cop]);
        for (size_t i = 0; i < nw && off + 1 < sizeof polar; i++)
            if (i != cop) off += (size_t)snprintf(polar + off, sizeof polar - off, " %s", w[i]);
    } else {
        for (size_t i = 0; i < nw && off + 1 < sizeof polar; i++)
            off += (size_t)snprintf(polar + off, sizeof polar - off, "%s%s", i ? " " : "", w[i]);
    }
    if (off + 2 < sizeof polar) { polar[off++] = '?'; polar[off] = '\0'; }
    p0_trace(b, "read.wrapper", "residue=«%s» polar=«%s»\n", residue, polar);

    char sub[1024]; sub[0] = '\0';
    char *outer_view = b->active_turn_norm; b->active_turn_norm = NULL;  /* vista propria */
    brain_respond(b, polar, sub, sizeof sub);
    b->active_turn_norm = outer_view;
    /* Anche un muro sulla domanda interna e' piu' onesto di una risposta di
     * registro sulla formula: la domanda era P, e P e' cio' che si e' letto. */
    if (!sub[0]) return 0;
    put(sub, out, out_size);
    return 1;
}

/* gen218 (docs/plans/the-linguistic-glue.md, G2 — correction pull): integrate an
 * explicit CORRECTION. A turn opening with the marker "no" followed by a negative
 * claim ("no, socrates is not a man") is the user overriding a belief stated
 * earlier. Peel the marker, flag the turn as a correction, and re-dispatch the
 * residue so the existing negation parser stores not y(x); the flag makes that
 * store OVERRIDE any standing positive (even a curated/base fact), so a later
 * query re-derives cleanly to "No." instead of stalling on "Conflicted." — the
 * essay's "integrate a later correction" made into a deterministic state change.
 * Gated on BOTH the explicit marker AND a real negation marker in the residue, so
 * it never fires on a bare "no" answer or "no thanks". Mirror of pragma_peel. */
size_t p0_turn_ir_words(Brain *b, char out[][KB_TERM_LEN], size_t max);  /* §6.5 */
static int is_negation_marker(Brain *b, const char *w);

static int correction_peel(Brain *b, const char *canon, const char *raw,
                           char *out, size_t out_size) {
    (void)canon;   /* §6.5: le parole vengono dalla IR, non piu' dalla stringa */
    /* §6.5, ESEMPIO LAVORATO — questo sito leggeva la stringa per conto suo e
     * poi doveva TOGLIERE la virgola a mano («no,» invece di «no»), perche' il
     * suo confine di parola non era quello della IR. Ora chiede alla IR le
     * parole del turno: la virgola non c'e' mai stata, e lo spogliatore
     * sparisce con lei. E' il modello per le altre 181 riscansioni che
     * DECIDONO qualcosa (misurate: 340 in tutto, 158 delle quali compongono
     * o contano e non hanno un'opinione su dove finisca una parola). */
    char irw[64][KB_TERM_LEN];
    size_t nw = p0_turn_ir_words(b, irw, 64);
    char *w[64];
    for (size_t i = 0; i < nw; i++) w[i] = irw[i];
    if (nw < 4 || !lex_class_member(b, "negation_marker", w[0])) return 0;
    int has_neg = 0;
    for (size_t i = 1; i < nw; i++)
        if (is_negation_marker(b, w[i])) { has_neg = 1; break; }
    if (!has_neg) return 0;                             /* correct a negation only */

    char residue[256]; size_t off = 0; residue[0] = '\0';
    for (size_t i = 1; i < nw && off + 1 < sizeof residue; i++)
        off += (size_t)snprintf(residue + off, sizeof residue - off,
                                "%s%s", i > 1 ? " " : "", w[i]);
    if (!residue[0]) return 0;

    /* matching RAW residue: drop the leading "no" (and a trailing comma it
     * usually carries), keeping original casing for the reader. */
    char raw_res[256]; { const char *p = raw ? raw : "";
        while (*p && isspace((unsigned char)*p)) p++;
        while (*p && !isspace((unsigned char)*p)) p++;  /* the "no"/"no," token */
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        snprintf(raw_res, sizeof raw_res, "%s", p);
    }

    int saved = b->correcting; b->correcting = 1;
    int claimed = 0;
    for (size_t i = 0; i < registry_len; i++) {
        if (registry[i].handle(b, residue, raw_res, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            claimed = 1; break;
        }
    }
    b->correcting = saved;
    return claimed;
}

static void dead_rules_publish(Brain *b);   /* gen408: §4d, definita piu' avanti */

static int replay_dispatch(Brain *b, const char *canon, const char *raw,
                           const char *suppress, char *who, size_t who_size,
                           char *out, size_t out_size) {
    char saved_reply[256], saved_module[32];
    unsigned long saved_fallbacks = b->fallbacks;
    snprintf(saved_reply, sizeof saved_reply, "%s", b->last_reply);
    snprintf(saved_module, sizeof saved_module, "%s", b->last_module);

    int claimed = 0;
    for (size_t i = 0; i < registry_len; i++) {
        if (strcmp(registry[i].name, suppress) == 0) continue; /* the removed part */
        if (strcmp(registry[i].name, "counterfactual") == 0) continue; /* no self-recursion */
        if (registry[i].handle(b, canon, raw, out, out_size)) {
            snprintf(who, who_size, "%s", registry[i].name);
            claimed = 1;
            break;
        }
    }
    if (!claimed) {
        snprintf(who, who_size, "fallback");
        not_understood(b, canon, raw, out, out_size);
    }

    /* restore the live state so the counterfactual probe leaves no footprint */
    snprintf(b->last_reply, sizeof b->last_reply, "%s", saved_reply);
    snprintf(b->last_module, sizeof b->last_module, "%s", saved_module);
    b->fallbacks = saved_fallbacks;
    return claimed;
}

/* ----------------------------------------------------------------------------
 * brain lifecycle + dispatch
 * ------------------------------------------------------------------------- */

Brain *brain_create(void) {
    Brain *b = calloc(1, sizeof *b);
    if (!b) return NULL;
    b->kb = kb_create();
    if (!b->kb) { free(b); return NULL; }
    b->agent_store = p0a_new();
    if (!b->agent_store) { kb_destroy(b->kb); free(b); return NULL; }
    b->start_time = 0; /* gen251: conversation time starts on first user turn. */
    b->active_world = -1; /* gen142 (E7): no local world is open at birth */

    /* The shared KB is constitutive. An optional lexical supplement adds to
     * it; an empty setting never removes the language parrot0 uses. */
    const char *lexicon = p0env("PARROT0_LEXICON");
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/lexicon.p0");
    if (lexicon && *lexicon && strcmp(lexicon, "kb/core/lexicon.p0") != 0) {
        kb_load(b->kb, lexicon);
    }


    /* gen73 (PLAN.md Phase 3): social markers, question words and reaction words
     * live in kb/core/social.p0, not as hardcoded C arrays. The KB is the
     * single source of truth; the C code queries it at runtime. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/social.p0");

    /* gen101 (C15): role/character world-knowledge — what parrot0 knows about
     * the kinds and figures it may be asked to impersonate (see mod_role). */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/roles.p0");

    /* gen126 (L5): bilingual content lexicon used by mod_translate to COMPOSE a
     * clause translation from word glosses + a structural article rule. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/gloss.p0");

    /* gen286 (U5, teach-comprehension §5.5): the grammatical glue (Secchio B)
     * starts migrating from C to declarative facts. First rule: the Italian
     * article form is an article/4 fact table mod_translate now queries, so the
     * grammar is inspectable/teachable knowledge instead of a C ternary. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/grammar.p0");
    /* gen382d: le risposte dei moduli. Il letterale in C resta il default e
     * questo file ha l'ultima parola, quindi ogni messaggio e' sovrascrivibile
     * a runtime invece che murato nel motore. */
    kb_load(b->kb, "kb/core/messages.p0");

    /* gen211 (cardinal KB-first principle): multi-word INTENT phrases — the exact
     * surface forms that mean "ask my name" etc. — live in kb/core/intents.p0, not in
     * C arrays. kb_intent_match() queries intent_phrase/2; a form taught at runtime
     * grows the class with no code edit (see kb/core/intents.p0, PRINCIPLES.md). */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/intents.p0");

    /* gen502 (mantra #21): il TITOLO a rivendicare un turno. La review di ogni
     * modulo sta in testa al modulo, in un commento, e qui c'e' la sua
     * proiezione in KB — come `src/brain/00-lex.c.cues.p0` proietta le cue.
     * Il dispatch la legge per decidere chi compete nella prima passata e chi
     * resta ultima risorsa. Permissivo per default: senza riga si compete. */
    kb_load(b->kb, "kb/core/module-review.p0");

    /* Universal input perception (docs/plans/universal-input.md): register
     * evidence, delimiter/indent closure, open segment roles, provenance and
     * faculty routing are knowledge.  The fixed C engine measures bytes and
     * compares hypotheses; teaching a new cue/register changes this live table
     * without rebuilding the binary. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/input.p0");

    /* UC1: source observations are emitted by fixed syntax frontends, while
     * their semantic views, compatibility projections and teachable question
     * surfaces live in the shared KB, alongside language and domain knowledge. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/code-ir.p0");
    /* UC2: i criteri di qualita' sono conoscenza allo stesso titolo delle viste
     * — un criterio nuovo e' una relazione piu' un fatto, mai un ramo qui. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/code-quality.p0");
    /* R1: il vocabolario unico del reasoning. Va caricato PRIMA di chi legge
     * `turn_plan`/`plan_step`, che da qui in poi sono viste derivate. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/thinking.p0");

    /* gen212 (cardinal KB-first principle, OUTPUT side): the agent's own reply
     * phrasings — "Nice to meet you, {name}!" etc. — live in kb/core/responses.p0, not
     * as C literals. kb_response() fills response_template/2; a phrasing taught at
     * runtime grows the class with no code edit (see PRINCIPLES.md). */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/responses.p0");

    /* gen325 (TODO.md P6, forge plan §18): the capability LEDGER as knowledge —
     * capability(Id, Maturity) and capability_wall(Id, "…"), projected by
     * tests/capability_facts.py from tests/bench/benchmarks.json (whose claims
     * `make capability-report` verifies against real gate results). This is what
     * lets mod_self answer where the envelope ENDS instead of listing modules.
     * GENERATED: never hand-edit kb/core/capabilities.p0.
     *
     * Tagged KB_REFLECTIVE, like module(…) and i_am(…): this is the agent's model
     * OF ITSELF, not knowledge about the world. It is regenerated every boot and
     * never persisted (DESIGN.md D3). Its reflective origin distinguishes the
     * self-model from domain facts when reporting knowledge. */
    kb_set_origin(b->kb, KB_REFLECTIVE);
    kb_load(b->kb, "kb/core/capabilities.p0");

    /* gen215 (docs/plans/the-linguistic-glue.md, G0): curated glue_role/2 — which
     * faculties carry cross-turn coherence and what each contributes. Reified below into
     * glue_faculty/2 only for modules that really exist, so the self-model can't drift. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/glue.p0");

    /* gen335 (KB-first morphology): plural→singular facts for the research
     * pipeline. The engine queries singular/2 before Wikipedia/file lookup so
     * "cavalli" resolves to "cavallo". A new plural form is a fact, not a C branch. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/morphology.p0");

    /* gen335 (F.): the PRESENTATION layer — how a datum is rendered in the output
     * surface is knowledge, not C. present_rule/1 + proper_name/1 drive present_atom
     * (10-memory-knowledge.c). Loaded after morphology because it reuses proper_name/1. */
    kb_load(b->kb, "kb/core/presentation.p0");

    /* gen335 (F.): computational PROCEDURES as knowledge — fold/filter/arithmetic
     * relations over the engine's is/2 + comparison primitives (kb.c). "How to sum /
     * ignore odds / solve a relation" is KB, not a C consumer. See teachable-procedures.
     * (The higher-order world knowledge from the mesh was scattered into world-facts.p0
     * and social.p0 so the save-map routes future growth next to its kin.) */
    kb_load(b->kb, "kb/core/procedures.p0");

    /* gen505 (docs/plans/inferenza-compositiva.md): l'INFERENZA COMPOSITIVA — una
     * risposta lunga e' un albero di inferenza, non una stringa con dei buchi.
     * Uno stadio che non dimostra la sua tesi non esiste, e la risposta e' piu'
     * corta invece che falsa. Primo taglio deliberatamente INERTE: nessuna regola
     * turn_response/2 qui dentro, la cipolla si interroga e non prende la parola.
     * Dopo procedures.p0 per convenzione di vicinanza (e' l'altro fold di testo);
     * l'ordine non e' vincolante, il boot carica tutto prima di risolvere. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/composition.p0");

    /* gen505h — LE LEGGI FISICHE IN DUE FORME (LEARN_TODO, missione attiva):
     * la prosa che si puo' DIRE e la struttura che si puo' PERCORRERE. Serve la
     * seconda per rispondere a «in quale formula e' coinvolta la massa?», che
     * dalla stringa non e' inferibile. */
    /* gen505i — la grammatica girata verso il GIUDIZIO. Solo viste sopra le
     * classi che il lettore gia' usa: una sorgente, due consumatori. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/grammar-judgement.p0");

    /* gen505j — il vocabolario con cui parrot0 parla del proprio linguaggio. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/p0-language.p0");

    /* gen513 — IL PONTE DAL MODELLO AL CODICE, che non sa dove sta il modello:
     * `model_carrier/1` + `apply/2`. Prima di laws.p0, che ora e' solo uno dei
     * suoi domini e lo dichiara con un fatto. Vedi kb/core/model-bridge.p0. */
    /* gen513 — rispondere SUL testo, non solo dal testo: struttura e tema del
     * testo appena letto. La traccia la lascia il lettore composto; qui ci sono
     * le domande, e sono regole. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/text-structure.p0");

    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/model-bridge.p0");

    /* gen513 (T3) — la PORTA D'INGRESSO di un modello: un contabile del turno
     * (`bookkeeper/1`), quindi un fatto, quindi zero righe qui sotto. Legge
     * «the momentum is mass times velocity» e lascia il modello in KB, da dove
     * il ponte lo fa diventare codice in ogni linguaggio dichiarato. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/model-lesson.p0");

    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/experts/physics/laws.p0");

    /* gen513 (T2 del TODO prioritario) — il SECONDO dominio che diventa codice.
     * Non c'e' una riga di geometria nel ponte ne' qui: `formulas.p0` dichiara
     * `model_carrier(shape_formula)` e il resto e' inferenza. Se un giorno
     * questo `kb_load` fosse l'unica cosa da scrivere per un dominio nuovo,
     * il passo T2 sara' davvero chiuso. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/experts/geometry/formulas.p0");

    /* gen505h — IL SIMBOLO DI UN'OPERAZIONE E' CONOSCENZA DI LINGUAGGIO, non un
     * privilegio dell'agente. `code_operator/2` viveva solo in agent mode
     * (`compose.p0`, caricato pigramente), quindi il ponte fra una LEGGE e la
     * sua espressione — che riusa esattamente quei simboli — restava muto in
     * conversazione: `law_expression(ohms_law, ?)` non rendeva niente perche'
     * mancava `code_operator(product, "*")`, non perche' mancasse il fold.
     * Sono una ventina di fatti e non nominano nessuno strumento: caricarli al
     * boot non riapre nessuna capacita' di agente. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/experts/programming/compose.p0");

    /* gen335 (long-conversation): personal-fact capture/recall knowledge — factored
     * slot_evidence/2 (scored by the shared hypothesis engine) + EN/IT reply templates.
     * Drives mod_personal (10-memory-knowledge.c). A new slot or language is facts. */
    kb_load(b->kb, "kb/core/personal.p0");

    /* gen335 (long-conversation): conversational INITIATIVE seeds — real facts parrot0
     * can bring up to lead a stalled/looping exchange (mod_initiative). */
    kb_load(b->kb, "kb/core/initiative.p0");

    /* Shared knowledge is part of parrot0, in tests as in conversation.
     * Profiles select its additional knowledge; there is no world switch. */
    kb_set_origin(b->kb, KB_BASE);
    kb_load(b->kb, "kb/core/world-facts.p0");

    /* Reflective self-model: the agent writes itself into its own KB, derived
     * from real structure (PRINCIPLES.md). Tagged KB_REFLECTIVE so it is
     * regenerated every boot and NEVER persisted (DESIGN.md D3). */
    kb_set_origin(b->kb, KB_REFLECTIVE);
    const char *me[] = {"parrot0"};
    kb_assert(b->kb, "i_am", me, 1);
    for (size_t i = 0; i < registry_len; i++) {
        const char *m[] = {registry[i].name};
        kb_assert(b->kb, "module", m, 1);
        /* gen215 (G0): if this real module has a curated glue_role, reify it as a
         * glue_faculty fact — the linguistic-glue family, derived from real structure. */
        char role[1][KB_TERM_LEN];
        const char *gq[2] = { registry[i].name, NULL };
        if (kb_match(b->kb, "glue_role", gq, 2, role, 1) == 1) {
            const char *gf[] = { registry[i].name, role[0] };
            kb_assert(b->kb, "glue_faculty", gf, 2);
        }
    }
    /* gen240 (universal-comprehension): the running process itself is session
     * context. The PID and the OS user's language (from the launching ENV locale)
     * become session facts — so they are queryable, and the OS locale SEEDS the
     * default reply language: a lone ambiguous "ciao" greets in Italian on an
     * Italian machine, English elsewhere. Per-turn detection still overrides. */
    {
        /* gen411 (F.): RIFLESSIVO, non sessione. Il pid, la lingua del sistema e
         * la lingua corrente sono il modello del GIRO IN CORSO, e KB_REFLECTIVE
         * significa esattamente questo — «il modello di se', mai persistito».
         * Sotto KB_SESSION finivano nel file di ricaduta a ogni `/save`:
         * `process_pid(445600).` scritto nell'albero curato come se fosse
         * conoscenza. Non e' un filtro aggiunto al salvataggio, e' l'origine
         * giusta nel punto dove il fatto nasce. */
        kb_set_origin(b->kb, KB_REFLECTIVE);
        /* gen346: the PID is a system read too, so it is pilotable — PARROT0_PID
         * overrides getpid() (a test can freeze it for a deterministic reply). */
        char pid[24];
        const char *pid_over = p0env("PARROT0_PID");
        if (pid_over && *pid_over) snprintf(pid, sizeof pid, "%s", pid_over);
        else snprintf(pid, sizeof pid, "%ld", (long)getpid());
        const char *pa[] = { pid }; kb_assert(b->kb, "process_pid", pa, 1);
        const char *loc = p0env("PARROT0_LANG");
        if (!loc || !*loc) loc = p0env("LANG");
        if (!loc || !*loc) loc = p0env("LC_ALL");
        if (!loc || !*loc) loc = p0env("LC_MESSAGES");
        char prefix[KB_TERM_LEN] = "";
        if (loc) {
            size_t n = 0;
            while (loc[n] && loc[n] != '_' && loc[n] != '-' && loc[n] != '.' &&
                   n + 1 < sizeof prefix) {
                prefix[n] = (char)tolower((unsigned char)loc[n]);
                n++;
            }
            prefix[n] = '\0';
        }
        char osl[KB_TERM_LEN];
        default_lang(b, osl, sizeof osl);
        if (prefix[0]) {
            const char *lq[] = { NULL, prefix };
            char mapped[1][KB_TERM_LEN];
            if (kb_match(b->kb, "locale_language_prefix", lq, 2,
                         mapped, 1) > 0)
                snprintf(osl, sizeof osl, "%s", mapped[0]);
        }
        if (osl[0]) {
            const char *oa[] = { osl }; kb_assert(b->kb, "os_language", oa, 1);
            const char *ca[] = { osl }; kb_assert(b->kb, "current_language", ca, 1);
        }
        kb_set_origin(b->kb, KB_SESSION);
    }

    /* gen408 — LE REGOLE MORTE DIVENTANO FATTI, alla nascita.
     *
     * §4d di question-emergence.md e' la sorgente di spazio negativo piu'
     * economica di tutte: si calcola dalla sola KB, senza corpus, senza oracolo
     * e senza conversazione. Era elencata nel documento da gen382m e non era
     * mai stata calcolata.
     *
     * L'ha fatta nascere una domanda vera di F. — «il padre del padre è inteso
     * il?» — che ha rivelato molto piu' di un muro: l'intero strato del
     * ragionamento familiare (`ancestor_of`, `grandfather_of`, `sibling_of`,
     * `child_of`) legge `parent_of/2`, che nessuno scrive mai. La conversazione
     * produce `father/2` e `mother/2`. Due vocabolari che non si toccano, e uno
     * strato di ragionamento che poteva funzionare solo sui cinque fatti di
     * esempio scritti a mano accanto alle regole.
     *
     * Il calcolo va DOPO tutti i caricamenti, altrimenti dichiara morto cio'
     * che non e' ancora arrivato. */
    /* Il registro di lavoro si ricarica: e' cio' che rende il processo
     * autonomo un processo e non un episodio. */
    {
        const char *gp = brain_gaps_path();
        kb_set_origin(b->kb, KB_SESSION);
        kb_load(b->kb, gp);
        kb_set_origin(b->kb, KB_INDUCED);
        kb_load(b->kb, brain_bridges_path());
    }

    dead_rules_publish(b);

    kb_set_origin(b->kb, KB_SESSION); /* conversation default */
    return b;
}

unsigned long brain_footprint(const Brain *b) {
    return (b && b->kb) ? kb_footprint(b->kb) : 0;
}

size_t brain_footprint_width(const Brain *b) {
    return (b && b->kb) ? kb_footprint_width(b->kb) : 0;
}

int brain_load(Brain *b, const char *path, int as_base) {
    if (!b || !b->kb) return 0;
    kb_set_origin(b->kb, as_base ? KB_BASE : KB_SESSION);
    int n = kb_load(b->kb, path);
    kb_set_origin(b->kb, KB_SESSION); /* back to conversation default */
    return n;
}

/* CLI and agent transports must save new predicates to the same loaded
 * fallback. The historical session.p0 is no longer an input to brain_boot. */
const char *brain_save_fallback_path(void) {
    const char *path = p0env("PARROT0_SESSION_FALLBACK");
    return path && *path ? path : "kb/learning/learned.p0";
}

int brain_save_session(Brain *b, const char *path) {
    if (!b || !b->kb) return -1;
    /* gen382g: salvare significa INSTRADARE. Ogni fatto nuovo va accanto ai suoi
     * simili nell'albero curato (il save-map); `path` e' solo la ricaduta per
     * cio' che il routing non sa dove mettere, e non e' mai un file di sessione.
     * La radice ha un default perche' l'instradamento e' il comportamento
     * normale, non un opt-in: senza, cio' che si impara finirebbe tutto in un
     * unico file indistinto. */
    const char *root = p0env("PARROT0_KB_ROOT");
    if (!root || !*root) root = "kb";
    return kb_save_routed(b->kb, path, root);
}

/* gen382g — il DUMP della sessione: una fotografia leggibile di cio' che parrot0
 * ha in memoria ADESSO.
 *
 * Non e' un file di conoscenza e non viene mai riletto: e' una rappresentazione
 * Prolog dello stato di runtime, da guardare con `cat`. Percio' e' UNICO PER
 * PROCESSO — due parrot0 sulla stessa macchina non si sovrascrivono — e non ha
 * un default condiviso: chi lo vuole lo chiede con PARROT0_SESSION_DUMP, e
 * altrimenti vive accanto agli altri artefatti di runtime col PID nel nome. */
const char *brain_session_dump_path(void) {
    static char path[512];
    const char *explicit_path = p0env("PARROT0_SESSION_DUMP");
    if (explicit_path && *explicit_path) return explicit_path;
    if (!path[0]) {
        const char *dir = p0env("PARROT0_RUNTIME_DIR");
        if (!dir || !*dir) dir = "/tmp";
        snprintf(path, sizeof path, "%s/parrot0-session-%ld.p0", dir, (long)getpid());
    }
    return path;
}

int brain_session_dump(Brain *b) {
    if (!b || !b->kb) return -1;
    const char *path = brain_session_dump_path();
    if (!path || !*path) return -1;
    return kb_save(b->kb, path, KB_SESSION | KB_INDUCED);
}

void brain_destroy(Brain *b) {
    if (b) { free(b->turn_trace); b->turn_trace = NULL;
             free(b->turn_trace_level); b->turn_trace_level = NULL;
             free(b->turn_trace_stage); b->turn_trace_stage = NULL; }
    if (b) { free(b->frame_pats); b->frame_pats = NULL; b->frame_pats_live = 0;
             free(b->np_closers); b->np_closers = NULL; b->np_closers_live = 0; }
    if (!b) return;
    p0a_free(b->agent_store);
    kb_destroy(b->kb);
    free(b);
}

/* gen277: the brain's KB, for a host that drives the engine directly (MCP). */
KB *brain_kb(Brain *b) { return b ? b->kb : NULL; }

/* ⛔ `brain_scratch_init` E' STATO RIMOSSO — 20 settembre 2026, mantra #25.
 *
 * Costruiva un secondo `Brain` sopra una KB vuota per «isolare» le premesse di
 * un ipotetico. F.: «ogni astrazione e' dentro il cervello, non in un cervello
 * secondario»; `one-kb.md` §6 lo diceva gia': «non va perfezionato, va fatto
 * sparire, e con lui l'ultimo posto in cui parrot0 pensa da menomato».
 *
 * Al suo posto: le premesse si scrivono in `KB_HYPOTHETICAL` (e «base says …»
 * in `KB_SUPPOSED_BASE`), la domanda si legge con `kb_read_scope` su quegli
 * strati — piu' la macchineria, che `machinery/1` dichiara viva — e lo strato
 * si ritira con `kb_retract_origin`. Stessa semantica closed-world, una sola
 * mente, nessun substrato da collegare.
 */

/* Look up a MACHINERY fact: the sandbox's own KB first, then the substrate it
 * was spawned from. Only for parrot0's own engine knowledge (grammar, lexical
 * classes, routing) — never a path for world facts to leak into a sandbox. On a
 * real brain `substrate` is NULL, so this is exactly kb_query. */
int brain_substrate_query(Brain *b, const char *pred,
                          const char *const *args, size_t argc) {
    if (!b) return 0;
    if (b->kb && kb_query(b->kb, pred, args, argc)) return 1;
    return b->substrate ? kb_query(b->substrate, pred, args, argc) : 0;
}

/* gen382i — un TOKEN FRESCO, dimostrabilmente non intercettato.
 *
 * Il ragionamento su premesse ipotetiche ha sempre avuto bisogno di un mondo
 * chiuso: "se tutti i gatti sono mammiferi e tom e' un gatto, tom e' un
 * mammifero?" deve essere deciso DALLE PREMESSE, non da cio' che parrot0 sa gia'
 * dei gatti. La soluzione era amputare — una KB vuota — ma una KB vuota non e'
 * lo stesso soggetto con meno dati, e' un soggetto diverso: dentro quel sandbox
 * parrot0 non sapeva nemmeno riconoscere un articolo, e ogni lookup lessicale ha
 * dovuto tenersi una lista di ripiego in C (gen371 ha rimediato col substrato,
 * cioe' con una seconda via d'accesso alla stessa KB).
 *
 * La chiusura si ottiene senza togliere niente: si RINOMINANO i termini delle
 * premesse in token che la KB non menziona da nessuna parte. Nessun fatto
 * esistente puo' unificare con `gatto__h1`, quindi il mondo e' chiuso per
 * costruzione — e la KB resta intera, viva e interrogabile per tutto il resto.
 * Non e' un trucco: e' esattamente cio' che fa uno skolem, ed e' verificabile,
 * che l'amputazione non era.
 *
 * Ritorna 0 se non riesce a trovarne uno libero entro un tetto ragionevole. */
int brain_fresh_token(Brain *b, const char *base, char *out, size_t n) {
    if (!b || !b->kb || !base || !*base || !out || n == 0) return 0;
    for (int k = 1; k <= 64; k++) {
        /* Il suffisso NON contiene underscore, e la ragione e' istruttiva: gli
         * atomi composti si scrivono unendo le parole con "_", quindi un "__h1"
         * faceva contare `red__h1_cat__h1` come quattro parole e il cancello dei
         * concetti (gen382e) lo respingeva. Un token fresco deve essere fresco
         * senza cambiare la FORMA di cio' che rinomina. */
        snprintf(out, n, "%sh%dz", base, k);
        if (kb_knows_pred(b->kb, out)) continue;
        if (kb_mentions_term(b->kb, out)) continue;
        return 1;
    }
    out[0] = '\0';
    return 0;
}

/* Enumerate a MACHINERY relation: the sandbox's own KB first, then the substrate
 * it was spawned from (gen382). The query twin of brain_substrate_query — needed
 * as soon as a lexical table has more than a yes/no shape, e.g. the plural rules,
 * where the engine must READ the endings rather than test one. Same rule: only
 * parrot0's own machinery, never a path for world facts to reach a sandbox. */
size_t brain_substrate_match(Brain *b, const char *pred,
                             const char *const *args, size_t argc,
                             char out[][KB_TERM_LEN], size_t max) {
    if (!b) return 0;
    size_t n = b->kb ? kb_match(b->kb, pred, args, argc, out, max) : 0;
    if (n) return n;
    return b->substrate ? kb_match(b->substrate, pred, args, argc, out, max) : 0;
}

/* True if the class is DEFINED at all (own KB or substrate), so a caller can
 * tell "the class says no" from "there is no such class here". */
int brain_substrate_knows(Brain *b, const char *pred) {
    if (!b) return 0;
    if (b->kb && kb_knows_pred(b->kb, pred)) return 1;
    return b->substrate ? kb_knows_pred(b->substrate, pred) : 0;
}

/* gen276: the outer KB layers, factored out of main.c's setup_brain so the same
 * boot is reachable from every host (chat REPL, --daemon, --mcp-engine) and from
 * brain_reload. brain_create already loaded the kernel lexicon + reflective
 * self-model; this adds base/session/coding/profile. Paths come from the
 * environment with the historical defaults; an empty value skips that layer
 * (brain_load/kb_load treat "" as a no-op). */
/* gen331 (TODO.md P1/09): the runtime POLICY becomes knowledge.
 *
 * Counterexample: `make chat` loaded the AGI profile but did not set
 * PARROT0_TOOLS=1 — so the very prompts that are green in piagent-bench ("list the
 * files in src") came back "I don't understand that yet." parrot0 understood
 * perfectly; it simply was not permitted. Answering a permission with a
 * comprehension failure is a discordant claim about itself, and it is the same
 * species of lie as reporting a failed build as a result. Meanwhile the same target
 * quietly turned the Wikipedia fetch ON, so the mode that claimed the least
 * capability was the one reaching the network.
 *
 * The environment is therefore projected into the KB at boot, ONCE, and everything
 * downstream — the banner, the self-model, the declines — reads those facts instead
 * of calling getenv() on its own and drawing its own conclusion:
 *
 *   policy(tools, on|off)      may parrot0 touch the filesystem / run tools?
 *   policy(network, on|off)    may it fetch?
 *   policy(mode, conversational|agent|acquire)
 *
 * One source of truth, so a banner cannot promise what a decline denies. */
static void brain_policy(Brain *b) {
    if (!b || !b->kb) return;
    const char *t = p0env("PARROT0_TOOLS");
    const char *n = p0env("PARROT0_WIKI_FETCH");
    int tools = t && strcmp(t, "1") == 0;
    int net   = n && strcmp(n, "1") == 0;

    /* gen497 — il THINKING e' una politica come le altre: uno strato in piu' che
     * costa, e che si accende dicendolo. `PARROT0_THINKING=1` (o `/think` nella
     * chat) lo attiva; spento, il turno finisce alla prima risposta esattamente
     * come prima. */
    const char *k = p0env("PARROT0_THINKING");
    int think = k && strcmp(k, "1") == 0;
    const char *pk[] = { "thinking", think ? "on" : "off" };
    const char *pt[] = { "tools",   tools ? "on" : "off" };
    const char *pn[] = { "network", net   ? "on" : "off" };
    const char *pm[] = { "mode",    net ? "acquire" : (tools ? "agent" : "conversational") };
    /* gen411: riflessivo per la stessa ragione del pid — quale politica vale in
     * QUESTO giro non e' conoscenza da depositare nell'albero. */
    int prev_origin = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    kb_assert(b->kb, "policy", pt, 2);
    kb_assert(b->kb, "policy", pk, 2);
    kb_assert(b->kb, "policy", pn, 2);
    kb_assert(b->kb, "policy", pm, 2);
    kb_set_origin(b->kb, prev_origin);

    /* policy/2 is machinery: knowing that parrot0 may run tools is knowing
     * something about parrot0, not about the world. (gen329's rule, applied at the
     * point where the fact is born rather than in a list somewhere else.) */
    const char *m[] = { "policy" };
    kb_assert(b->kb, "machinery", m, 1);
}

/* The effective policy, for the hosts (banner) and the modules (declines). */
int brain_policy_on(Brain *b, const char *key) {
    if (!b || !b->kb) return 0;
    const char *q[] = { key, "on" };
    return kb_query(b->kb, "policy", q, 2);
}

void brain_mode(Brain *b, char *out, size_t cap) {
    if (!out || !cap) return;
    snprintf(out, cap, "conversational");
    if (!b || !b->kb) return;
    const char *q[] = { "mode", NULL };
    char v[1][KB_TERM_LEN];
    if (kb_match(b->kb, "policy", q, 2, v, 1) == 1) snprintf(out, cap, "%s", v[0]);
}


/* ══ gen497 — L'ESECUTORE DEL THINKING: una primitiva sola, il RIENTRO ═══════
 *
 * F.: «thinking e' la rielaborazione dell'output con i meta-prompt fino alla
 * chiusura della pipeline». Non c'e' nessun componente esterno: `process(P)` e'
 * `brain_respond`, cioe' la pipeline di parrot0 rientrata su un turno che il
 * grafo ha costruito.
 *
 * L'esecutore possiede UNA primitiva — comporre un turno e rientrare — e non
 * sceglie niente: chiede alla KB quale schema si applica, in che ordine stanno i
 * nodi (per rango, non per indice), quale meta-prompt usa ciascuno, e quando
 * fermarsi. Un nodo di rientro che non dichiara `reentry_brings/3` NON viene
 * eseguito: e' la guardia contro il loop di specchio, e viene prima
 * dell'esecutore invece che dopo.
 *
 * ⛔ IL BUDGET E' LA CONDIZIONE D'ARRESTO CHE SI PUO' SEMPRE GARANTIRE. Un
 * rientro costa un turno intero, non un passo di inferenza: senza un tetto un
 * grafo si mangia la conversazione. Il tetto e' dichiarato in KB
 * (`thinking_max_steps/1`), e in sua assenza e' due — non zero, perche' un
 * thinking che non pensa non serve, e non dieci, perche' non lo abbiamo ancora
 * misurato. */
/* Un muro e' gia' una classe dichiarata (`wall_marker/1`): qui si chiede, non
 * si riconosce. Serve al thinking per non lasciare che un passo fallito diventi
 * la risposta finale. */
static int p0_is_wall(Brain *b, const char *text) {
    if (!b || !b->kb || !text || !*text) return 1;
    char rows[16][KB_TERM_LEN];
    const char *q[1] = { NULL };
    size_t n = kb_match(b->kb, "wall_marker", q, 1, rows, 16);
    for (size_t i = 0; i < n; i++) {
        char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", rows[i]);
        const char *m = kb_dequote(rb);
        if (m && *m && strstr(text, m)) return 1;
    }
    return 0;
}

/* A0: whether a re-entry may replace the last useful answer is policy, not an
 * accident of being the last node.  C owns only the mechanics: classify via
 * the universal evidence scorer, then execute the action declared in KB. */
static int thinking_outcome_class(Brain *b, const char *text,
                                  char *outcome, size_t outcome_size) {
    if (!outcome || outcome_size == 0) return 0;
    outcome[0] = '\0';
    if (!b || !b->kb || !text || !*text) return 0;
    if (p0_is_wall(b, text)) {
        snprintf(outcome, outcome_size, "%s", "wall");
        return 1;
    }
    if (b->turn_frame[0]) {
        const char *gq[] = { b->turn_frame };
        if (kb_query(b->kb, "gap_frame", gq, 1)) {
            snprintf(outcome, outcome_size, "%s", "gap");
            return 1;
        }
    }

    int score = 0;
    char proof[KB_EVIDENCE_PROOF_LEN];
    if (kb_hypothesis_best(b->kb, "thinking_outcome_evidence", text,
                           NULL, 0, outcome, outcome_size,
                           &score, proof, sizeof proof) != 1) {
        char rows[1][KB_TERM_LEN];
        const char *dq[] = { NULL };
        if (kb_match(b->kb, "thinking_default_outcome", dq, 1, rows, 1) != 1)
            return 0;
        snprintf(outcome, outcome_size, "%s", rows[0]);
    }
    return 1;
}

static int thinking_should_propagate(Brain *b, const char *text,
                                     char *outcome, size_t outcome_size) {
    if (!thinking_outcome_class(b, text, outcome, outcome_size)) return 0;
    const char *pq[] = { outcome, "propagate" };
    return kb_query(b->kb, "thinking_outcome_policy", pq, 2);
}

static void thinking_record_stop(Brain *b, const char *scheme,
                                 const char *reason) {
    if (!b || !b->kb || !scheme || !reason) return;
    int saved = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    const char *row[] = { scheme, reason };
    kb_assert(b->kb, "thinking_stop_reached", row, 2);
    kb_set_origin(b->kb, saved);
}

static void thinking_record_issue(Brain *b, const char *scheme,
                                  const char *node, const char *issue) {
    if (!b || !b->kb || !scheme || !node || !issue) return;
    int saved = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    const char *row[] = { scheme, node, issue };
    kb_assert(b->kb, "thinking_prompt_issue", row, 3);
    kb_set_origin(b->kb, saved);
}

static size_t thinking_max_steps(Brain *b) {
    char rows[1][KB_TERM_LEN];
    const char *q[1] = { NULL };
    if (kb_match(b->kb, "thinking_max_steps", q, 1, rows, 1) == 1) {
        long v = strtol(rows[0], NULL, 10);
        if (v > 0 && v < 32) return (size_t)v;
    }
    return 2;
}

/* Il turno del nodo: il testo del meta-prompt con `{prev}` sostituito dal
 * risultato precedente. Il segnaposto e' uno solo di proposito — se un giorno
 * ne servisse un secondo sara' un fatto, non un ramo qui. */
static int thinking_compose(Brain *b, const char *prompt_id, const char *prev,
                            char *out, size_t out_size) {
    char rows[1][KB_TERM_LEN];
    const char *q[2] = { prompt_id, NULL };
    if (kb_match(b->kb, "thinking_prompt_text", q, 2, rows, 1) != 1) return 0;
    char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", rows[0]);
    const char *tpl = kb_dequote(tb);
    size_t o = 0; out[0] = '\0';
    for (const char *p = tpl; *p && o + 1 < out_size; ) {
        if (!strncmp(p, "{prev}", 6)) {
            o += (size_t)snprintf(out + o, out_size - o, "%s", prev ? prev : "");
            p += 6;
        } else { out[o++] = *p++; out[o] = '\0'; }
    }
    return out[0] != '\0';
}

size_t brain_think(Brain *b, const char *input, char *out, size_t out_size,
                   BrainThinkStep on_step, void *ud) {
    if (!b || !b->kb || !input || !out || out_size == 0) return 0;

    const char *clear_stop[] = { NULL, NULL };
    kb_retract_match(b->kb, "thinking_stop_reached", clear_stop, 2);
    const char *clear_issue[] = { NULL, NULL, NULL };
    kb_retract_match(b->kb, "thinking_prompt_issue", clear_issue, 3);
    const char *clear_selected[] = { NULL };
    kb_retract_match(b->kb, "thinking_selected_scheme", clear_selected, 1);
    /* gen505q: gli effetti raggiunti sono di QUESTO giro, non della sessione. */
    const char *clear_reached[] = { NULL, NULL };
    kb_retract_match(b->kb, "thinking_effect_reached", clear_reached, 2);

    /* il primo giro e' il reasoning di sempre: nessuno lo tocca */
    brain_respond(b, input, out, out_size);
    if (!kb_knows_pred(b->kb, "thinking_scheme")) return 0;

    /* quale schema si applica a questo turno: lo dice la KB */
    char scheme[KB_TERM_LEN] = "";
    {
        char rows[8][KB_TERM_LEN];
        const char *q[2] = { NULL, NULL };
        size_t n = kb_match(b->kb, "thinking_scheme", q, 2, rows, 8);
        long best_priority = -2147483647L;
        for (size_t i = 0; i < n; i++) {
            const char *aq[2] = { rows[i], NULL };
            char cls[1][KB_TERM_LEN];
            if (kb_match(b->kb, "thinking_for", aq, 2, cls, 1) == 1) {
                if (kb_cue_match(b, cls[0], input)) {
                    long priority = 0;
                    char pv[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "thinking_scheme_priority", aq, 2,
                                 pv, 1) == 1)
                        priority = strtol(pv[0], NULL, 10);
                    if (!scheme[0] || priority > best_priority) {
                        best_priority = priority;
                        snprintf(scheme, sizeof scheme, "%s", rows[i]);
                    }
                }
            }
        }
    }
    if (!scheme[0]) {
        /* nessuno schema nominato dal turno: quello dichiarato di default, se
         * c'e'. Toglierlo spegne il thinking senza spegnere la politica. */
        char d[1][KB_TERM_LEN];
        const char *dq[1] = { NULL };
        if (kb_match(b->kb, "thinking_default", dq, 1, d, 1) == 1)
            snprintf(scheme, sizeof scheme, "%s", d[0]);
    }
    if (!scheme[0]) return 0;
    { const char *rq[1] = { scheme };
      if (!kb_query(b->kb, "thinking_ready", rq, 1)) return 0; }  /* ciclo: non si esegue */
    {
        int saved = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        const char *selected[] = { scheme };
        kb_assert(b->kb, "thinking_selected_scheme", selected, 1);
        kb_set_origin(b->kb, saved);
    }

    size_t cap = thinking_max_steps(b), done = 0;
    char prev[4096]; snprintf(prev, sizeof prev, "%s", out);

    /* i nodi in ordine di RANGO, non di indice: e' il grafo a dettarlo */
    int stopped = 0;
    for (size_t rank = 0; rank < cap && done < cap && !stopped; rank++) {
        char rankstr[24]; snprintf(rankstr, sizeof rankstr, "%zu", rank);
        char nodes[8][KB_TERM_LEN];
        const char *nq[3] = { scheme, NULL, rankstr };
        size_t nn = kb_match(b->kb, "thinking_rank", nq, 3, nodes, 8);
        for (size_t i = 0; i < nn && done < cap; i++) {
            /* la guardia dello specchio, PRIMA di eseguire */
            const char *adq[2] = { scheme, nodes[i] };
            if (!kb_query(b->kb, "reentry_admissible", adq, 2)) continue;
            /* gen505q — E LA PRECONDIZIONE DI QUESTO GIRO, non solo quella
             * dello schema. `reentry_admissible` dice che il nodo PUO' portare
             * conoscenza nuova; `thinking_pre_satisfied` dice che cio' su cui
             * si appoggia e' stato davvero raggiunto stavolta. Senza il secondo
             * cancello un passo interrogava una lettura che non era avvenuta, e
             * la sua risposta a vuoto prendeva il posto di quella buona. */
            if (!kb_query(b->kb, "thinking_pre_satisfied", adq, 2)) {
                thinking_record_issue(b, scheme, nodes[i], "pre_unmet");
                continue;
            }
            const char *pq[3] = { scheme, nodes[i], NULL };
            char prompts[1][KB_TERM_LEN];
            if (kb_match(b->kb, "thinking_reentry", pq, 3, prompts, 1) != 1) continue;

            char turn[4600];
            if (!thinking_compose(b, prompts[0], prev, turn, sizeof turn)) continue;
            char delta_source[KB_TERM_LEN] = "";
            size_t facts_before = 0;
            {
                const char *fq[] = { scheme, nodes[i], NULL, "fact_delta" };
                char sources[1][KB_TERM_LEN];
                if (kb_match(b->kb, "thinking_feedback", fq, 4,
                             sources, 1) == 1) {
                    snprintf(delta_source, sizeof delta_source, "%s", sources[0]);
                    facts_before = kb_pred_fact_count(b->kb, delta_source);
                }
            }
            char answer[4096];
            brain_respond(b, turn, answer, sizeof answer);
            done++;
            if (on_step) on_step(ud, (int)done, turn, answer);
            /* ⛔ UN PENSIERO CHE PEGGIORA LA RISPOSTA NON LA SOSTITUISCE.
             *
             * Misurato alla prima esecuzione: un meta-prompt che parrot0 non sa
             * eseguire risponde con un muro, e il muro diventava la risposta
             * finale — cioe' pensare di piu' PEGGIORAVA il turno. E' il caso
             * peggiore possibile per uno strato di deliberazione, perche' e'
             * invisibile a chi guarda solo il risultato.
             *
             * Il passo resta VISIBILE (si e' fatto, e si vede in grigio), ma non
             * propaga: il pensiero successivo e la risposta finale continuano da
             * cio' che l'ultimo passo utile aveva prodotto. Che cosa sia un muro
             * e' gia' conoscenza — `wall_marker/1` — quindi non c'e' nessuna
             * frase nuova nel C. */
            int delta_observed = !delta_source[0] ||
                kb_pred_fact_count(b->kb, delta_source) > facts_before;
            char outcome[KB_TERM_LEN] = "";
            int propagate = delta_observed &&
                thinking_should_propagate(b, answer, outcome, sizeof outcome);
            if (!delta_observed) {
                thinking_record_issue(b, scheme, nodes[i], "no_delta");
                /* gen505s: e quante volte e' successo. `thinking_prompt_issue`
                 * dice CHE cosa e' andato storto una volta; il conteggio e' cio'
                 * che permette alla KB di smettere di riprovare un passo sterile
                 * — vedi `thinking_node_exhausted/2` in thinking.p0. Riflessivo,
                 * quindi un processo nuovo riprova da capo: non si eredita una
                 * rinuncia, la si rifa'. */
                char cbuf[24];
                long seen = 0;
                {
                    const char *bq[3] = { scheme, nodes[i], NULL };
                    char rows[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "thinking_node_barren", bq, 3, rows, 1) == 1)
                        seen = strtol(rows[0], NULL, 10);
                }
                snprintf(cbuf, sizeof cbuf, "%ld", seen + 1);
                int saved = kb_origin(b->kb);
                kb_set_origin(b->kb, KB_REFLECTIVE);
                const char *clr[3] = { scheme, nodes[i], NULL };
                kb_retract_match(b->kb, "thinking_node_barren", clr, 3);
                const char *row[3] = { scheme, nodes[i], cbuf };
                kb_assert(b->kb, "thinking_node_barren", row, 3);
                kb_set_origin(b->kb, saved);
            }
            else if (!propagate)
                thinking_record_issue(b, scheme, nodes[i],
                                      outcome[0] ? outcome : "unclassified");
            if (propagate) {
                snprintf(prev, sizeof prev, "%s", answer);
                const char *eq[] = { scheme, nodes[i], NULL };
                char effects[1][KB_TERM_LEN];
                if (kb_match(b->kb, "thinking_node_effect", eq, 3,
                             effects, 1) == 1) {
                    int saved = kb_origin(b->kb);
                    kb_set_origin(b->kb, KB_REFLECTIVE);
                    const char *reached[] = { scheme, effects[0] };
                    kb_assert(b->kb, "thinking_effect_reached", reached, 2);
                    kb_set_origin(b->kb, saved);
                    const char *sq[] = { scheme, effects[0] };
                    if (kb_query(b->kb, "thinking_stop", sq, 2)) {
                        thinking_record_stop(b, scheme, effects[0]);
                        stopped = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!stopped && done >= cap) {
        const char *sq[] = { scheme, "budget_exhausted" };
        if (kb_query(b->kb, "thinking_stop", sq, 2))
            thinking_record_stop(b, scheme, "budget_exhausted");
    }
    if (done) snprintf(out, out_size, "%s", prev);
    return done;
}

/* gen510 — IL BOOT SI MISURA PER FASI. `PARROT0_BOOT_TRACE=1` stampa quanto
 * costa ogni fase dell'avvio: il totale oscilla di un secondo fra due corse
 * identiche, una fase sola molto meno, ed e' la fase che dice dove guardare
 * (mantra #20: si profila, non si indovina). */
static double boot_ms(void) {
    struct timespec ts; timespec_get(&ts, TIME_UTC);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
}
#define BOOT_MARK(label) do { if (btrace) { double _n = boot_ms(); \
    fprintf(stderr, "[boot] %-14s %8.1f ms\n", label, _n - bt0); bt0 = _n; } } while (0)

void brain_boot(Brain *b) {
    if (!b) return;
    const char *bte = getenv("PARROT0_BOOT_TRACE");
    int btrace = bte && strcmp(bte, "1") == 0;
    double bt0 = btrace ? boot_ms() : 0.0;
    const char *base = p0env("PARROT0_BASE");
    const char *profile = p0env("PARROT0_PROFILE");
    /* A base supplement must not replace the shared knowledge. Profiles are
     * the supported selection of the subject; empty means the default. */
    brain_load(b, "kb/core/base.p0", 1);
    if (base && *base && strcmp(base, "kb/core/base.p0") != 0)
        brain_load(b, base, 1);
    if (!profile || !*profile) profile = "kb/profiles/agi.p0";
    BOOT_MARK("base");
    /* gen382g — la SESSIONE NON E' UN INPUT.
     *
     * session.p0 veniva caricato qui come se fosse un file di conoscenza, ed era
     * anche il bersaglio di /save: un file che era insieme sorgente e
     * destinazione, con un default fisso condiviso da ogni parrot0 sulla stessa
     * macchina. Da qui tre difetti in uno — due istanze si sovrascrivevano a
     * vicenda, cio' che si salvava rientrava dalla porta del boot invece di
     * essere instradato nell'albero curato, e la sessione (che e' effimera per
     * definizione) si comportava come conoscenza permanente.
     *
     * Ora la sessione ha una sola natura: e' RUNTIME. Cio' che si impara e si
     * vuole tenere va nei file opportuni tramite il routing (brain_save_session);
     * cio' che sta in memoria e' leggibile dal DUMP (brain_session_dump), che si
     * scrive e non si rilegge mai. */
    brain_load(b, "kb/experts/programming/coding.p0", 1); /* gen149: coding domain */
    BOOT_MARK("coding");
    brain_load(b, profile, 1);                            /* selected expert/skill profile */
    BOOT_MARK("profile");
    brain_policy(b);                                      /* gen331: the effective policy */
    BOOT_MARK("policy");
    /* 19 settembre 2026 — IL POOL LESSICALE SI CARICA ALL'AVVIO, NON NEL TURNO.
     *
     * `lexeme/1` (35k parole) era caricato alla prima frase che poteva essere
     * una presentazione: non il caricamento a costare — l'intero profilo, 111k
     * fatti, ne costa 70 — ma la RICOSTRUZIONE DELL'INDICE su una KB che nel
     * frattempo e' cresciuta. Misurato il 19 settembre, con la prima fogliata
     * di grammatica inglese: quel turno passava da meno di un secondo a 1,7 s,
     * e il controllo di salute del test engine non passava piu'.
     *
     * Stessa ragione delle viste, poche righe piu' sotto (gen491): un costo che
     * si paga UNA volta per cambio di conoscenza deve cadere dove non c'e' un
     * budget. Misurato che a regime i turni non cambiano con il pool dentro
     * (0,27 s prima e dopo): il timore di gen384 riguardava la KB di allora. */
    ensure_lexeme(b);
    BOOT_MARK("lexeme");
    /* gen491 — LE VISTE SI SCALDANO AL BOOT, non dentro un turno.
     *
     * Il congelamento costa una volta per cambio di conoscenza, ma «una volta»
     * deve cadere in un posto che non ha un budget: se cade nel primo turno che
     * chiede lo schema, quel turno paga due secondi e va in timeout — misurato
     * su `facts.p0t` appena il lessico dei verbi si e' allargato. Al boot il
     * costo e' avvio, che e' infrastruttura, esattamente come il caricamento
     * della KB. Chi non dichiara viste non paga niente. */
    if (btrace) { kb_profile_set(b->kb, 1); kb_profile_reset(b->kb); }
    kb_views_warm(b->kb);
    BOOT_MARK("views_warm");
    /* E la LISTA DELLE CORNICI, che il cervello tiene ordinata per specificita'
     * accanto alla vista: la prima frase che legge una relazione la costruiva
     * dentro il turno (misurato il 19 settembre 2026 con la fogliata inglese:
     * 1,7 s il primo turno, 0,2 s tutti gli altri). Stesso principio delle
     * viste: un costo per cambio di conoscenza non cade in un turno. */
    { char (*warm_pats)[KB_TERM_LEN] = NULL; (void)p0_frame_patterns(b, &warm_pats); }
    BOOT_MARK("frame_cache");
    if (btrace) {
        KbProfileRow top[12];
        size_t n = kb_profile_top(b->kb, top, 12);
        fprintf(stderr, "[boot] views_warm: %.1f ms nel solver · %zu query · %lu passi\n",
                kb_profile_ms(b->kb), kb_profile_calls(b->kb), kb_profile_steps(b->kb));
        for (size_t i = 0; i < n && top[i].calls > 0; i++)
            fprintf(stderr, "[boot]   %8.1f ms  %9lu passi  %6zu call  %s\n",
                    top[i].ms, top[i].steps, top[i].calls, top[i].pred);
        kb_profile_set(b->kb, 0);
    }
}

/* gen276: rebuild the brain's knowledge and session state in place from the
 * files on disk. Builds a fresh brain the SAME way boot did (brain_create +
 * brain_boot), then MOVES its guts into *b — a whole-struct copy so no session
 * field can be missed (the KB and typed-record store are owned pointers, handled
 * explicitly).
 * The unsaved session dies with the old KB; the fresh KB reflects the current
 * file contents, so newly-written knowledge goes live without a restart. */
int brain_reload(Brain *b) {
    if (!b) return -1;
    Brain *fresh = brain_create();
    if (!fresh) return -1;              /* *b left untouched on failure */
    brain_boot(fresh);
    p0a_free(b->agent_store);            /* /restore drops the in-memory task trail */
    kb_destroy(b->kb);                  /* drop the old (possibly unsaved) KB */
    *b = *fresh;                        /* move every field, including owned pointers */
    free(fresh);                        /* free shell; fresh's KB/store now belong to b */
    return (int)kb_size(b->kb);
}

/* gen317 (forge W0.4): the version is DERIVED at build time from the VERSION
 * file (generation label) and the git commit — never a hand-maintained string
 * that can drift from the repo (brain_version said gen300 while HEAD was at
 * gen312; that class of lie is now structurally impossible).
 *
 * gen321 (forge §15 row 7): the stamp is no longer INLINED here. Concatenating
 * the generated macros inside the brain TU made the whole engine depend on which
 * commit it was built at, so every commit rebuilt brain.c (12.4 s). We now call
 * across to src/version.c — the one small TU that sees the stamp. */
#include "../version.h"
const char *brain_version(void) {
    return parrot0_version();
}

/* gen404: IL MURO DIVENTA UN FATTO — e proprio nel caso che finora non lasciava
 * traccia.
 *
 * Il sensore delle lacune esiste dal gen335d, ma registra `pending_gap(parola)`
 * SOLO quando il turno contiene una parola che parrot0 non conosce. Cioe' copre
 * la classe W — manca conoscenza del mondo — e lascia muta la classe M: tutte
 * le parole erano note, e a mancare e' il PONTE. «is pine strong enough for
 * that?», «in three years how old will Bea be?», «why not?»: nessuna parola
 * ignota, nessun fatto scritto, nessun oggetto su cui tornare.
 *
 * E' la classe che conta di piu' (question-emergence.md §10.2-10.3): una lacuna
 * in M e' peggio di una in W perche' nessuna quantita' di lettura la colma, ed
 * e' anche l'unica DECIDIBILE — il rimedio si verifica da solo, perche' la prova
 * e' che il turno che murava ora risponde.
 *
 * Qui si scrive solo il fatto. Chi lo trasformera' in domanda, e la domanda in
 * rimedio, sono le frecce successive dell'anello: questa e' la prima, e senza
 * di essa nessuna delle altre ha un ingresso. */
/* gen416 — LO SCHEMA COMPOSIZIONALE: un'inferenza che dice dove si e' fermata.
 *
 * I lettori di parrot0 restituiscono 1 o 0. `nw == 3 && w[1] == "is"` combacia o
 * non combacia, e fallendo non porta nessuna informazione — da li' le due
 * patologie misurate in docs/autocorrezione.md: il messaggio indovina una parola
 * e la riparazione indovina una sottostringa.
 *
 * Uno schema e' una SEQUENZA DI RUOLI, non un conteggio di token, e quando non
 * si completa sa dire QUALE ruolo manca. E' la differenza fra «non ho capito» e
 * «riconosco una forma copulare, manca la copula»: la seconda e' una lacuna
 * nominabile, quindi riparabile — e il candidato si legge nel turno, come una
 * cue.
 *
 * Additivo fino in fondo: gira soltanto in fondo alla catena, dove tutti i
 * sessantotto moduli hanno gia' rifiutato, e riporta SOLO le corrispondenze
 * parziali. Una forma completa che nessuno ha saputo usare non e' affar suo.
 *
 * Gli schemi, i ruoli e le classi che li riempiono sono fatti (`schema_shape/2`,
 * `role_class/2`, `role_open/1`): uno schema nuovo non costa una riga di C. */
static int schema_probe(Brain *b, char **w, size_t nw,
                        char *out_schema, size_t ssz,
                        char *out_role, size_t rsz) {
    if (!b || !b->kb || nw == 0) return 0;
    char shapes[16][KB_TERM_LEN];
    const char *nq[2] = { NULL, NULL };
    size_t ns = kb_match(b->kb, "schema_shape", nq, 2, shapes, 16);
    size_t best_filled = 0;
    int found = 0;
    for (size_t k = 0; k < ns; k++) {
        char sch[KB_TERM_LEN];
        snprintf(sch, sizeof sch, "%s", shapes[k]);
        const char *shq[2] = { sch, NULL };
        char seq[1][KB_TERM_LEN];
        if (kb_match(b->kb, "schema_shape", shq, 2, seq, 1) != 1) continue;
        char sb[KB_TERM_LEN];
        snprintf(sb, sizeof sb, "%s", kb_dequote(seq[0]));
        char *roles[12];
        size_t nr = split_words(sb, roles, 12);
        size_t ti = 0, filled = 0, class_filled = 0;
        const char *missing = NULL;
        for (size_t r = 0; r < nr; r++) {
            const char *cq[2] = { roles[r], NULL };
            char cls[1][KB_TERM_LEN];
            if (kb_match(b->kb, "role_class", cq, 2, cls, 1) == 1) {
                /* ruolo di CLASSE: si cerca in avanti il primo token che le
                 * appartiene — cosi' un ruolo aperto che ha consumato poco non
                 * fa fallire lo schema intero. */
                char cb[KB_TERM_LEN];
                snprintf(cb, sizeof cb, "%s", cls[0]);
                const char *cname = kb_dequote(cb);
                size_t j = ti;
                for (; j < nw; j++) {
                    char t[KB_TERM_LEN]; snprintf(t, sizeof t, "%s", w[j]);
                    const char *tq[1] = { strip_edge_punct(t) };
                    if (kb_query(b->kb, cname, tq, 1)) break;
                }
                if (j >= nw) { missing = roles[r]; break; }
                ti = j + 1; filled++; class_filled++;
            } else {
                const char *oq[1] = { roles[r] };
                if (!kb_query(b->kb, "role_open", oq, 1)) { missing = roles[r]; break; }
                /* gen416b — IL RUOLO APERTO CONOSCE IL PROPRIO CONFINE.
                 *
                 * Prima consumava un token e basta, e cosi' non sapeva
                 * distinguere «qui il contenuto manca davvero» da «me lo sono
                 * mangiato io». Ora si ferma davanti al ruolo di CLASSE che
                 * segue: se il primo token e' gia' quel marcatore, lo slot di
                 * contenuto e' VUOTO — «if then the ground is wet» non ha
                 * antecedente, «is wet» non ha soggetto — ed e' l'unica assenza
                 * che valga la pena denunciare (criterio 2). */
                const char *stop = NULL;
                char nb[KB_TERM_LEN];
                if (r + 1 < nr) {
                    const char *ncq[2] = { roles[r + 1], NULL };
                    char ncls[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "role_class", ncq, 2, ncls, 1) == 1) {
                        snprintf(nb, sizeof nb, "%s", ncls[0]);
                        stop = kb_dequote(nb);
                    }
                }
                size_t took = 0;
                while (ti < nw) {
                    char t[KB_TERM_LEN]; snprintf(t, sizeof t, "%s", w[ti]);
                    const char *tq[1] = { strip_edge_punct(t) };
                    if (stop && kb_query(b->kb, stop, tq, 1)) break;
                    ti++; took++;
                }
                if (took == 0) { missing = roles[r]; break; }
                filled++;
            }
        }
        /* SERVE UN'EVIDENZA VERA. Un ruolo aperto accetta qualunque token,
         * quindi averne riempito uno non dimostra niente: «tell me about C»
         * riempiva `np` con «tell» e annunciava una forma copulare mancante di
         * copula (misurato su greet.p0t). Almeno un ruolo di CLASSE — un
         * marcatore dichiarato, un «if», una copula — dev'essere stato trovato
         * davvero, altrimenti lo schema non ha riconosciuto nulla e tace.
         *
         * Ne segue che `copular` oggi non si annuncia mai: il suo unico ruolo di
         * classe e' proprio la copula, cioe' il pezzo che manca. Resta dichiarato
         * ed e' corretto cosi' — diventera' utile il giorno in cui esistera' una
         * classe per il verbo, che gli darebbe una seconda ancora. */
        /* E IL PEZZO MANCANTE DEV'ESSERE OBBLIGATORIO.
         *
         * Misurato su transitivity.p0t: «if a is bigger than b and b is taller
         * than c, is a bigger than c?» e' inglese CORRETTO — il «then» e'
         * opzionale, la virgola fa lo stesso lavoro — e lo schema lo denunciava
         * come implicazione monca. Un marcatore assente non e' un difetto: la
         * lingua li omette di continuo.
         *
         * Quello che manca DAVVERO, quando manca, e' uno slot di contenuto. Quali
         * ruoli siano obbligatori e' un fatto (`role_required/1`), e oggi non ne
         * e' dichiarato nessuno: il meccanismo c'e', tace, e si accende con una
         * riga il giorno in cui uno schema sa distinguere un contenuto assente da
         * un contenuto che il ruolo aperto si e' mangiato. Serve che i ruoli
         * aperti conoscano il proprio confine (`np_closer`), ed e' il passo dopo. */
        const char *rq[1] = { missing ? missing : "" };
        if (missing && !kb_query(b->kb, "role_required", rq, 1)) missing = NULL;
        if (missing && class_filled > 0 && filled > best_filled) {
            best_filled = filled;
            snprintf(out_schema, ssz, "%s", sch);
            snprintf(out_role, rsz, "%s", missing);
            found = 1;
        }
    }
    return found && best_filled > 0;
}

/* gen415 — IL REGISTRO SI ANNUNCIA.
 *
 * `looks_code` riconosce il codice per INDIZI — `{`, `;`, `==`, un `(` preceduto
 * da un identificatore — senza nessuno schema da far combaciare, e quando
 * riconosce senza saper eseguire dice quale registro e'. Per la logica gli
 * indizi sono altrettanto robusti e SONO GIA' IN KB (`logic_connector/2`), ma
 * nessuno li usava per classificare: o il lettore di regole faceva combaciare lo
 * schema, o si finiva a nominare una parola a caso.
 *
 * Qui il fondo della catena, prima di nominare una parola, guarda se il turno
 * appartiene a un registro dichiarato. Gli indizi sono fatti
 * (`register_hint/2`), la soglia e' un fatto (`register_hint_min/1`): una lingua
 * nuova o un registro nuovo non costano C.
 *
 * La soglia esiste per una ragione precisa: un indizio solo ruberebbe il
 * messaggio storico a turni che non c'entrano — «all» e «some» stanno in mezzo
 * a mille frasi. Servono DUE indizi distinti perche' il registro si dichiari.
 * Il match e' a parola intera (MANTRA #8: «eat» sta dentro «f-EAT-hers»). */
static int register_of_turn(Brain *b, char **w, size_t nw, char *out, size_t osz) {
    if (!b || !b->kb || nw == 0) return 0;
    char mins[1][KB_TERM_LEN];
    const char *mq[1] = { NULL };
    long need = 2;
    if (kb_match(b->kb, "register_hint_min", mq, 1, mins, 1) > 0) {
        char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mins[0]);
        long v = strtol(kb_dequote(mb), NULL, 10);
        if (v > 0) need = v;
    }
    char regs[16][KB_TERM_LEN];
    const char *rq[2] = { NULL, NULL };
    size_t nr = kb_match(b->kb, "register_hint", rq, 2, regs, 16);
    for (size_t r = 0; r < nr; r++) {
        char reg[KB_TERM_LEN]; snprintf(reg, sizeof reg, "%s", regs[r]);
        long hits = 0;
        char seen[16][KB_TERM_LEN]; size_t nseen = 0;
        for (size_t i = 0; i < nw; i++) {
            char t[KB_TERM_LEN]; snprintf(t, sizeof t, "%s", w[i]);
            char *tok = strip_edge_punct(t);
            if (!*tok) continue;
            const char *hq[2] = { reg, tok };
            if (!kb_query(b->kb, "register_hint", hq, 2)) continue;
            int dup = 0;
            for (size_t k = 0; k < nseen; k++) if (!strcmp(seen[k], tok)) dup = 1;
            if (dup) continue;
            if (nseen < 16) snprintf(seen[nseen++], KB_TERM_LEN, "%s", tok);
            hits++;
        }
        if (hits >= need) { snprintf(out, osz, "%s", reg); return 1; }
    }
    return 0;
}

/* gen414 — IL FALLIMENTO HA QUATTRO FORME, non una.
 *
 * §9.1 di question-emergence.md aveva gia' decomposto il problema — knowledge,
 * reachability, surface, wrong-answer — e poi gen406-411 hanno costruito per il
 * solo muro cieco. Misurato sui cento fallimenti di parrot0-100-failures.md:
 * 88 fallimenti, 85 invisibili al ciclo, perche' un declino informato («I don't
 * know about X yet») e' considerato un turno GESTITO e non lascia traccia.
 *
 * Qui l'esito dichiara la propria forma, e QUALI esiti siano fallimenti e' un
 * fatto (`unsatisfying_outcome/2`): togliere quella riga dalla KB rimette le
 * cose come stavano, senza ricompilare. `machinery_gap/1` resta esattamente
 * com'era, con tutti i suoi consumatori — `gap_kind/2` gli si affianca. */
static void gap_record_as(Brain *b, const char *canon, const char *raw,
                          const char *outcome) {
    if (!b || !b->kb || !canon || !*canon) return;
    const char *q[2] = { outcome, NULL };
    char kind[1][KB_TERM_LEN];
    if (kb_match(b->kb, "unsatisfying_outcome", q, 2, kind, 1) != 1) return;
    machinery_gap_record(b, canon, raw);
    char cq[KB_TERM_LEN];
    snprintf(cq, sizeof cq, "\"%s\"", canon);
    const char *ka[2] = { cq, kind[0] };
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_SESSION);
    kb_assert(b->kb, "gap_kind", ka, 2);
    /* gen434: e l'esito del turno, che e' la prima delle tre cose da cui la
     * specie si deriva. */
    kb_set_origin(b->kb, KB_REFLECTIVE);
    const char *oa[2] = { "current_turn", outcome };
    kb_assert(b->kb, "turn_outcome", oa, 2);
    kb_set_origin(b->kb, prev);
}

/* gen413: l'autocorrezione sul muro sta piu' su della sua implementazione. */
static int self_repair_target(Brain *b, const char *only, char *out, size_t out_size);

static void machinery_gap_record(Brain *b, const char *canon, const char *raw) {
    if (!b || !b->kb || !canon || !*canon) return;
    char q[KB_TERM_LEN];
    snprintf(q, sizeof q, "\"%s\"", canon);
    const char *ga[] = { q };
    if (kb_query(b->kb, "machinery_gap", ga, 1)) return;   /* gia' registrata */
    /* gen411: SESSIONE, non riflessivo. Il modello di se' non si persiste per
     * scelta — si ricalcola a ogni nascita — ma una lacuna non e' il modello di
     * se': e' un registro di LAVORO, e un processo autonomo che riparte da zero
     * a ogni avvio non ha nessuna agenda su cui lavorare. Era il blocco vero
     * fra «il ciclo funziona se glielo chiedi» e «il ciclo gira da solo». */
    kb_set_origin(b->kb, KB_SESSION);
    kb_assert(b->kb, "machinery_gap", ga, 1);

    /* gen410: LA LACUNA RICORDA ANCHE COME E' STATA DETTA.
     *
     * La lacuna e' indicizzata sul turno CANONICALIZZATO, che e' giusto — due
     * modi di dire la stessa cosa sono la stessa lacuna. Ma un ponte si prova
     * riponendo il turno VERO: la prima versione del ciclo di autoriparazione
     * proponeva `setting_cue("are to")`, cioe' una cue nello spazio
     * canonicalizzato, la verificava contro il canon stesso e la dichiarava
     * buona — e poi «siamo al mare» murava ancora. Una riparazione verificata
     * contro una traduzione non e' una riparazione. */
    if (raw && *raw) {
        char rq[KB_TERM_LEN];
        snprintf(rq, sizeof rq, "\"%s\"", raw);
        const char *sa[2] = { q, rq };
        kb_assert(b->kb, "gap_source", sa, 2);
    }

    /* gen406 — L'ANCORA: DOVE SI E' FERMATO.
     *
     * Fin qui la lacuna era il turno e nient'altro, e chi volesse rimediarla
     * aveva come spazio di ricerca l'intera KB. Ma un muro non e' opaco: il
     * turno si divide sempre in due, cio' di cui parrot0 SA qualcosa e cio' che
     * per lui non e' niente, e quella divisione e' gia' calcolabile — la stessa
     * domanda che il declino informato fa per scegliere quale parola nominare.
     *
     *   «in three years how old will Bea be»  ancora: years  opaco: bea
     *   «what is the total of 4, 5 and 6»     ancora: (nessuna)
     *
     * La seconda riga e' la piu' istruttiva: nessuna ancora vuol dire che non
     * manca conoscenza sul mondo — manca un PONTE, e nessuna lettura lo
     * portera'. E' la distinzione M/W di question-emergence.md §10 calcolata sul
     * singolo turno invece che ragionata a tavolino.
     *
     * Qui si scrive solo la divisione. Chi la usera' per restringere l'ipotesi
     * e' la gen409; senza, non ha un ingresso. */
    {
        char buf[KB_TERM_LEN];
        snprintf(buf, sizeof buf, "%s", canon);
        char *w[64];
        size_t nw = split_words(buf, w, 64);
        for (size_t i = 0; i < nw; i++) {
            char *t = strip_edge_punct(w[i]);
            if (strlen(t) < 3 || !isalpha((unsigned char)t[0])) continue;
            if (is_stopword(b, t)) continue;
            char desc[KB_TERM_LEN];
            int known = kb_knows_pred(b->kb, t) ||
                        kb_describe_entity(b->kb, t, desc, sizeof desc);
            const char *aa[] = { q, t };
            kb_assert(b->kb, known ? "gap_anchor" : "gap_opaque", aa, 2);
        }
    }
    kb_set_origin(b->kb, KB_SESSION);
}

/* La chiusura: vedi la nota alla chiamata, in fondo a brain_respond. `bridged/1`
 * resta come traccia — una lacuna colmata e' un'informazione diversa da una
 * lacuna mai avuta, ed e' quella che dice se l'anello sta girando. */
static void machinery_gap_close(Brain *b, const char *canon) {
    if (!b || !b->kb || !canon || !*canon) return;
    char q[KB_TERM_LEN];
    snprintf(q, sizeof q, "\"%s\"", canon);
    const char *ga[] = { q };
    if (!kb_query(b->kb, "machinery_gap", ga, 1)) {
        /* gen410: la lacuna e' indicizzata sul turno CANONICALIZZATO, ma su
         * alcuni percorsi la chiusura arriva con il turno normalizzato — un
         * limite che il gen404 aveva dichiarato e che ora morde: una lacuna
         * italiana restava aperta anche dopo essere stata colmata, e il ciclo
         * di autoriparazione concludeva che il suo ponte non aveva funzionato
         * mentre aveva funzionato benissimo.
         *
         * `gap_source` conserva come il turno era stato detto: si chiude anche
         * per quella chiave. E' la ragione per cui la sorgente e' un fatto e
         * non un dettaglio di comodo. */
        const char *sq[2] = { NULL, q };
        char key[1][KB_TERM_LEN];
        if (kb_match(b->kb, "gap_source", sq, 2, key, 1) < 1) return;
        snprintf(q, sizeof q, "%s", key[0]);
        if (!kb_query(b->kb, "machinery_gap", ga, 1)) return;
    }
    kb_retract(b->kb, "machinery_gap", ga, 1);
    /* Una lacuna colmata non lascia il proprio scavo: l'ancora serviva a
     * cercarne il rimedio, e il rimedio c'e'. Lasciarla renderebbe il registro
     * monotono crescente dal lato dei dettagli, che e' lo stesso difetto da cui
     * il gen404 ci ha tirati fuori dal lato delle lacune. */
    for (;;) {
        const char *aq[2] = { q, NULL };
        char hit[1][KB_TERM_LEN];
        if (kb_match(b->kb, "gap_anchor", aq, 2, hit, 1) < 1) break;
        const char *ra[2] = { q, hit[0] };
        if (!kb_retract(b->kb, "gap_anchor", ra, 2)) break;
    }
    for (;;) {
        const char *aq[2] = { q, NULL };
        char hit[1][KB_TERM_LEN];
        if (kb_match(b->kb, "gap_opaque", aq, 2, hit, 1) < 1) break;
        const char *ra[2] = { q, hit[0] };
        if (!kb_retract(b->kb, "gap_opaque", ra, 2)) break;
    }
    /* gen405 (F.): UN PONTE TROVATO DAL CICLO E UNO MESSO A MANO SONO DUE
     * EVENTI OPPOSTI, e finora lasciavano la stessa traccia.
     *
     * Il criterio del progetto non e' «nessuna lacuna chiusa a mano» — sarebbe
     * aspettare che il ciclo si sblocchi proprio dove e' bloccato. E' che le
     * lacune chiuse a mano siano le MINIME che fanno evincere che il processo
     * non progredisce. Un registro che non distingue i due casi non puo'
     * misurarlo: da qui in poi ogni chiusura dice da chi.
     *
     * `dreaming/1` e' asserito dal sogno per la sua durata. Oggi le uniche due
     * provenienze sono «durante un sogno» e «in conversazione»; quando il ciclo
     * sapra' PROPORRE (gen410) ne servira' una terza, e sara' quella che conta. */
    const char *dq[] = { NULL };
    char who[1][KB_TERM_LEN];
    const char *by = "dialogue";
    if (kb_match(b->kb, "repairing", dq, 1, who, 1) > 0) by = "proposal";
    else if (kb_match(b->kb, "dreaming", dq, 1, who, 1) > 0) by = "dream";
    kb_set_origin(b->kb, KB_SESSION);
    const char *ba[] = { q, by };
    kb_assert(b->kb, "bridged", ba, 2);
    kb_set_origin(b->kb, KB_SESSION);
}

/* gen55 (C5a): an honest, NON-repeating not-understood reply. The chatsim users
 * showed that repeating "I don't understand that yet." verbatim is the #1
 * naturalness killer (a broken record). So the classic line is kept for a LONE
 * occurrence (no test churn, still honest), but when it would repeat our previous
 * reply we vary — reflecting a salient word from the user so it feels heard, else
 * rotating honest redirects. It never feigns understanding. */
static void not_understood(Brain *b, const char *canon, const char *raw,
                           char *out, size_t out_size) {
    /* gen240 (universal-comprehension): the honest fallback in the CURRENT language. */
    /* LE FRASI DEL MURO SONO CONOSCENZA (gen450).
     *
     * Erano due array C, uno per lingua, con la rotazione anti-ripetizione
     * scritta a mano accanto. Ma la rotazione fra forme intercambiabili
     * `kb_response_slots` la fa GIA' da sola — sceglie fra le righe della
     * stessa famiglia con un contatore per chiave — e la scelta della lingua
     * pure, preferendo `response_template/3`. Il C ne teneva una seconda copia
     * divergente proprio per la frase che parrot0 dice piu' spesso, e che era
     * quindi l'unica non insegnabile.
     *
     * Ora: `wall_generic` porta le forme intercambiabili, `wall_classic` la
     * forma canonica per l'occorrenza isolata. Qui resta solo la MECCANICA —
     * non ripetere l'ultima risposta. */
    enum { WALL_TRIES = 8 };
    p0_trace(b, "read.wall", "enter canon=«%.50s» out=«%.60s» last=«%.40s»\n", canon ? canon : "", out, b ? b->last_reply : "");
    /* gen506b — IL TURNO COMPOSTO HA UN MURO SUO, CHE DICE COSA HA VISTO.
     *
     * Un turno con piu' clausole e una domanda alla fine (turn-frames.p0,
     * `compound_inquiry`) non e' una parola ignota: e' una forma che parrot0
     * non sa ancora leggere per intero. Nominare la prima parola opaca
     * («I don't know about reserve») era un declino vero ma fuorviante — la
     * lacuna non e' «reserve», e' il turno intero. Qui il muro dice la forma,
     * e dice come si parla con parrot0 oggi: un'affermazione o una domanda per
     * turno. E' il declino informato del piano universal-comprehension §4(d),
     * e la lettura delle clausole — il prossimo circuito — lo restringera'. */
    /* Specie A, 19 settembre 2026 — PRIMA DEL «NON SO», IL TURNO E' STATO LETTO?
     * La IR puo' aver impegnato l'asserzione del turno anche quando nessun
     * lettore di stringa l'ha letta («The forest is threatened by beetles»): il
     * muro diceva «I don't know about forest». Che cosa dire lo compone la KB
     * (`turn_read_ack/2`, input-structure.p0); qui si chiede soltanto. */
    if (b && b->kb) {
        char ack[1][KB_TERM_LEN];
        const char *aq[2] = { "current_turn", NULL };
        if (kb_match(b->kb, "turn_read_ack", aq, 2, ack, 1) == 1) {
            char ab[KB_TERM_LEN]; snprintf(ab, sizeof ab, "%s", ack[0]);
            put(kb_dequote(ab), out, out_size);
            return;
        }
    }
    {
        const char *cq[2] = { "current_turn", "compound_inquiry" };
        if (b && b->kb && kb_query(b->kb, "turn_illocution", cq, 2)) {
            char msg[512];
            if (kb_term_say(b, "wall_compound_inquiry", NULL, 0, msg, sizeof msg) && *msg) {
                put(msg, out, out_size);
                return;
            }
        }
    }
    /* gen510 — PASSO 5 DEL PIANO DI TRADUZIONE: una parola rimasta senza
     * traduzione nel testo canonico e' il punto esatto in cui la lettura si e'
     * fermata, e ha una lezione che la ripara. Quali parole contano lo dice
     * `turn_untranslated/2`; qui si controlla solo che la parola sia davvero
     * arrivata intatta al testo che le facolta' hanno letto.
     * TODO(handoff gen510): molti turni italiani NON arrivano qui — li prende
     * prima un'offerta di lacuna («Hmm, I don't know about scritto yet») o una
     * facolta' che legge male il testo misto («Happy to. Pick a thread»).
     * Quelle vie dovrebbero chiedere anch'esse `turn_untranslated/2` e cedere
     * a questo muro (una `faculty_yield` in KB, non un if qui). */
    if (b && b->kb && canon) {
        char (*uw)[KB_TERM_LEN] = NULL; size_t nu = 0;
        const char *uq[2] = { "current_turn", NULL };
        if (kb_match_all(b->kb, "turn_untranslated", uq, 2, &uw, &nu) && nu) {
            char cb[256]; snprintf(cb, sizeof cb, "%s", canon);
            char *cw[64]; size_t ncw = split_words(cb, cw, 64);
            for (size_t k = 0; k < nu; k++) {
                char wb[KB_TERM_LEN]; snprintf(wb, sizeof wb, "%s", uw[k]);
                const char *word = kb_dequote(wb);
                int present = 0;
                for (size_t q = 0; q < ncw && !present; q++)
                    if (!strcmp(strip_edge_punct(cw[q]), word)) present = 1;
                if (!present) continue;
                const KbResponseSlot sl[] = { { "word", word } };
                char msg[512];
                if (kb_response_slots(b, "wall_untranslated", sl, 1, msg, sizeof msg) && *msg) {
                    gap_record_as(b, canon, raw, "untranslated");
                    put(msg, out, out_size);
                    free(uw);
                    return;
                }
            }
        }
        free(uw);
    }
    char classicbuf[512];
    kb_term_say(b, "wall_classic", NULL, 0, classicbuf, sizeof classicbuf);
    const char *classic = classicbuf;

    /* ── gen384: IL MURO DEVE DIRE DOVE SI E' FERMATO ───────────────────────
     *
     * Fino a qui il declino informato — «non conosco ancora <parola>» — era
     * annidato SOTTO il ramo anti-ripetizione: scattava solo quando la risposta
     * *stava per ripetersi*. Cioe' il sensore delle lacune era un effetto
     * collaterale di una correzione di naturalezza (gen55), e alla PRIMA
     * occorrenza non registrava e non diceva niente.
     *
     * Il costo, misurato: «quante sono le carte del pocker» si canonicalizza in
     * "how many are the cards of the pocker" — perfetto tranne una parola — e la
     * risposta era «Non capisco ancora». parrot0 sapeva esattamente dove si era
     * fermato e taceva. Un interlocutore che dice *dove* si e' perso e' cio' che
     * distingue una conversazione da un muro (the-linguistic-glue.md).
     *
     * Ora la ricerca della parola opaca viene PRIMA, e il declino informato e' il
     * caso normale: la frase generica resta per quando non c'e' niente da
     * nominare — quando tutte le parole erano note e a mancare e' il ponte. */
    char buf[256];
    snprintf(buf, sizeof buf, "%s", canon);
    char *w[64];
    size_t nw = split_words(buf, w, 64);
    const char *sw = NULL;
    /* mix-04-23-004 — il sintagma che il turno nomina, se la KB lo deriva
     * (`turn_gap_phrase/2`, grammar.p0), prima della prima parola ignota. */
    char gap_phrase[KB_TERM_LEN] = "";
    if (b && b->kb) {
        const char *gpq[2] = { "current_turn", NULL };
        char gpr[1][KB_TERM_LEN];
        if (kb_match(b->kb, "turn_gap_phrase", gpq, 2, gpr, 1) == 1) {
            snprintf(gap_phrase, sizeof gap_phrase, "%s", kb_dequote(gpr[0]));
            if (gap_phrase[0]) sw = gap_phrase;
        }
    }
    for (size_t i = 0; i < nw && !sw; i++) {
        char *t = strip_edge_punct(w[i]);
        char desc[256];
        /* CHE COSA si nomina. Il criterio resta quello storico — «non ho fatti su
         * questa cosa» — con una sola esclusione, e nessuna delle due e' un
         * elenco in C.
         *
         * gen384 ha provato a stringerlo su `lexeme/1` (35k voci) per non
         * nominare parole comuni come "bigger" o "capital". Due misure lo hanno
         * scartato: «parliamo di formaggio» smetteva di nominare "cheese" — il
         * caso che conta — e caricare il lessico al muro triplicava la KB e
         * faceva sforare i tempi dei turni successivi. La lezione e' registrata
         * perche' non la si ripeta: il discriminante che serve non e' lessicale,
         * e' POSIZIONALE (quale token e' l'argomento del turno), e arriva col
         * residuo tipizzato di question-emergence.md §11.5.
         *
         * L'esclusione: una parola che parrot0 usa come MARCATORE non e' un
         * argomento su cui offrirsi di imparare — "thanks, that was wrong" non e'
         * una domanda su "thanks". I marcatori sono gia' conoscenza
         * (`social_marker/2`), quindi la frontiera si estende con un fatto. */
        const char *smq[2] = { NULL, t };
        char smhit[1][KB_TERM_LEN];
        int is_marker = b && b->kb &&
                        kb_match(b->kb, "social_marker", smq, 2, smhit, 1) > 0;
        int known = b && b->kb &&
                    (is_marker ||
                     kb_knows_pred(b->kb, t) ||
                     kb_describe_entity(b->kb, t, desc, sizeof desc));
        /* IL SENSORE E LA RISPOSTA SONO DUE COSE DIVERSE.
         *
         * Il vocabolario di parrot0 copre UNA lingua (question-emergence.md
         * §13.4). In italiano, quindi, "non ho fatti su questa parola" non
         * distingue un argomento sconosciuto da una parola qualunque della
         * lingua: misurato sulla suite, il declino finiva per nominare
         * "facciamo", "chiamo", "allora", "parlare", "scritto" — parole funzione
         * e verbi comuni. Nominarle e' vero alla lettera e privo di senso per
         * chi legge.
         *
         * Quindi la NOMINA vale solo dove il vocabolario e' abbastanza completo
         * da rendere informativa un'assenza, e quali lingue lo siano e' un fatto
         * (`lexicon_language/1`). Il SENSORE resta attivo comunque — la lacuna
         * viene registrata in KB anche quando la risposta non la nomina, perche'
         * l'autodiscovery lavora sui fatti e non sulle frasi. Il giorno in cui il
         * vocabolario italiano esiste, un fatto accende la nomina senza toccare
         * il motore. */
        if (!known) {
            char tl[8]; current_lang(b, tl, sizeof tl);
            const char *llq[] = { tl };
            if (b && b->kb && !kb_query(b->kb, "lexicon_language", llq, 1))
                known = 1;
        }
        if (strlen(t) >= 6 && isalpha((unsigned char)t[0]) &&
            !is_stopword(b, t) && !known) {
            sw = t; break;
        }
    }
    /* gen416: prima ancora del registro, prova a nominare IL PEZZO CHE MANCA.
     * E' l'informazione piu' specifica che il fondo della catena possa dare, e
     * l'unica che indichi un rimedio invece di un'area. */
    {
        char sch[KB_TERM_LEN], role[KB_TERM_LEN];
        if (b && b->kb && schema_probe(b, w, nw, sch, sizeof sch, role, sizeof role)) {
            gap_record_as(b, canon, raw, "incomplete_schema");
            char cq2[KB_TERM_LEN];
            snprintf(cq2, sizeof cq2, "\"%s\"", canon);
            const char *ma[3] = { cq2, sch, role };
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_SESSION);
            kb_assert(b->kb, "gap_missing", ma, 3);
            kb_set_origin(b->kb, prev);
            char smsg[400];
            const KbResponseSlot ss[] = { {"schema", sch}, {"role", role} };
            if (!kb_response_slots(b, "schema_incomplete", ss, 2, smsg, sizeof smsg))
                { const KbResponseSlot _rs[] = { { "sch", sch }, { "role", role } };
      kb_term_say(b, "i_can_see_a_x_shape_here_but_the_x_is_missin", _rs, 2, smsg, sizeof smsg); }
            /* gen506c: il messaggio va SEMPRE in `out` — quando il template KB
             * riusciva, `smsg` restava nel buffer locale e il turno usciva con
             * la risposta del turno PRIMA (un'eco: buffer non scritto). */
            put(smsg, out, out_size);
            if (b) b->fallbacks++;
            return;
        }
    }
    /* gen415: PRIMA di nominare una parola, prova a nominare il REGISTRO.
     * Nominare una parola a caso e' una diagnosi falsa spacciata per
     * informazione (docs/autocorrezione.md §11); dire «questo e' un problema di
     * logica che non so ancora risolvere» e' vero, ed e' una lacuna nominabile
     * — cioe' riparabile. Se nessun registro si dichiara, tutto prosegue
     * esattamente come prima: lo strato si aggiunge, non sostituisce. */
    {
        char reg[KB_TERM_LEN];
        const char *slq[1] = { reg };
        /* gen417: un registro puo' servire come VINCOLO senza essere una cosa da
         * annunciare. `self` dice «questo turno parla di parrot0» e serve a
         * impedire che un ponte di auto-resoconto venga proposto per una domanda
         * sul mondo — ma annunciarlo ruberebbe il turno al ripiego che registra
         * la lacuna, e il ciclo resterebbe senza niente da riparare (misurato:
         * self_repair.p0t). Quali registri tacciano e' un fatto. */
        if (b && b->kb && register_of_turn(b, w, nw, reg, sizeof reg) &&
            !kb_query(b->kb, "register_silent", slq, 1)) {
            gap_record_as(b, canon, raw, "recognized_register");
            char rq2[KB_TERM_LEN];
            snprintf(rq2, sizeof rq2, "\"%s\"", canon);
            const char *ra2[2] = { rq2, reg };
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_SESSION);
            kb_assert(b->kb, "gap_register", ra2, 2);
            /* gen434: e il registro di QUESTO turno, per la derivazione della
             * specie — `gap_register` e' indicizzato sul canon e sopravvive al
             * turno, `turn_register` no. Sono due cose diverse. */
            kb_set_origin(b->kb, KB_REFLECTIVE);
            const char *tr2[2] = { "current_turn", reg };
            kb_assert(b->kb, "turn_register", tr2, 2);
            kb_set_origin(b->kb, prev);
            char rmsg[400];
            const KbResponseSlot rs[] = { {"register", reg} };
            if (!kb_response_slots(b, "register_declined", rs, 1, rmsg, sizeof rmsg))
                { const KbResponseSlot _rs[] = { { "reg", reg } };
      kb_term_say(b, "that_looks_like_a_x_problem_and_i_cannot_sol", _rs, 1, rmsg, sizeof rmsg); }
            put(rmsg, out, out_size);   /* gen506c: stessa eco di sopra */
            if (b) b->fallbacks++;
            return;
        }
    }
    /* gen404: IL MURO DIVENTA UN FATTO ANCHE QUANDO NON HA UNA PAROLA DA
     * NOMINARE — vedi machinery_gap_record poco sopra questa funzione. */
    /* Inizializzato alla frase generica: se un template KB manca o non rende,
     * il declino resta comunque una frase vera invece di memoria non scritta. */
    /* Il messaggio porta ora due frasi didattiche complete: 256 byte lo
     * troncavano a meta' dell'offerta, cioe' proprio sulla parte utile. */
    char cand[768];
    snprintf(cand, sizeof cand, "%s", classic);
    if (!b) { put(classic, out, out_size); return; }
    if (sw) {
        /* gen505y — LA LACUNA HA UN RIMEDIO, E LA KB PUO' AVER DECISO DI AGIRE.
         * «where is tonga» con acquisition_policy(act): si legge il topic dalla
         * memoria profonda e si riprova la stessa domanda nello stesso turno
         * (i passi 1->6 del piano). Se il topic e' gia' stato letto non si
         * rilegge: il muro e' allora onesto, e resta. */
        {
            const char *rq[2] = { sw, NULL };
            char rr[1][KB_TERM_LEN];
            if (kb_match(b->kb, "topic_read", rq, 2, rr, 1) != 1 &&
                kb_query(b->kb, "acquisition_move", (const char *[]){ "acquire" }, 1)) {
                char d2[512] = ""; int nf = 0;
                if (network_acquire(b, sw, d2, sizeof d2, &nf)) {
                    char lang[8]; current_lang(b, lang, sizeof lang);
                    char body[600]; snprintf(body, sizeof body, "%s", d2);
                    strip_sentence_end(b, lang, body);
                    char msg[1024];
                    const KbResponseSlot sl[] = { { "topic", sw }, { "def", body } };
                    kb_response_slots(b, "acquisition_read", sl, 2, msg, sizeof msg);
                    char re[256] = "";
                    if (dispatch_one(b, canon, re, sizeof re) && re[0]) {
                        size_t ml = strlen(msg);
                        snprintf(msg + ml, sizeof msg - ml, " %s", re);
                    }
                    put(msg, out, out_size);
                    return;
                }
            }
        }
        /* gen335d (linguistic glue, KB-first): store the knowledge gap as a KB
         * fact, not a C field. The fact of not-knowing IS knowledge.
         * gen335e: skip if this topic was already tried and failed. */
        /* gen384: la guardia era GLOBALE — un solo pending_gap alla volta, per
         * tutta la sessione — quindi la seconda parola ignota di una conversazione
         * non veniva mai registrata. Ora e' per TOPIC: chiedere di due cose
         * sconosciute lascia due tracce, che e' il minimo perche' l'autodiscovery
         * abbia qualcosa su cui lavorare. */
        const char *gq[] = { sw };
        int already_gap = kb_query(b->kb, "pending_gap", gq, 1);
        const char *fq[] = { sw, NULL };
        int already_failed = kb_query(b->kb, "pending_gap_failed", fq, 1);
        /* gen414: anche questo e' un fallimento. Il turno ha nominato una
         * parola e offerto di impararla, il che LO FA SEMBRARE gestito — ma il
         * lavoro non e' stato fatto, e sono quarantanove prompt su cento. */
        gap_record_as(b, canon, raw, "informed_decline");
        /* gen434: la parola nominata e' il TOPIC del turno, e serve a decidere
         * se manchi il valore o la strada che ci arriva. */
        {
            int prev_o = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_REFLECTIVE);
            const char *ta[2] = { "current_turn", sw };
            kb_assert(b->kb, "turn_topic", ta, 2);
            kb_set_origin(b->kb, prev_o);
        }
        if (!already_gap && !already_failed) {
            char qq[KB_TERM_LEN];
            snprintf(qq, sizeof qq, "\"%s\"", canon);
            board_open(b, "gap_offer", sw, qq);
            kb_set_origin(b->kb, KB_SESSION);
            {
                /* gen430 — IL MURO DIVENTA UNA RICHIESTA DI INSEGNAMENTO.
                 *
                 * Il ciclo di autocorrezione (docs/autocorrezione.md) deve
                 * INVENTARSI il pezzo mancante, e per questo arriva a tre casi
                 * su ottantotto: sa proporre solo cue. Ma l'interlocutore e' nella
                 * stanza, e dal gen427-429 una forma si insegna PARLANDO — quindi
                 * il pezzo non va indovinato, va CHIESTO.
                 *
                 * Qui il declino su una parola opaca smette di essere una
                 * domanda retorica («vuoi che lo impari?») e diventa una
                 * richiesta con la FRASE GIA' PRONTA da dire. Quali forme si
                 * possano offrire per una parola sola, e con che parole
                 * chiederle, sta in `word_teaching_offer/2`: una forma nuova si
                 * affaccia da sola nel messaggio, senza toccare questo file. */
                char teach[512]; teach[0] = '\0';
                size_t to = 0;
                /* La parola che sta al POSTO DELLA RELAZIONE, quando il turno
                 * ha la forma di una relazione binaria: il muro nomina la prima
                 * parola opaca, che nella forma «X ? Y» e' il soggetto, non la
                 * forma da insegnare. Chi la sceglie e' la KB. */
                char middle[KB_TERM_LEN] = "";
                {
                    const char *mq[2] = { "current_turn", NULL };
                    char mv[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "turn_gap_middle", mq, 2, mv, 1) == 1) {
                        char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mv[0]);
                        snprintf(middle, sizeof middle, "%s", kb_dequote(mb));
                    }
                }
                long cap = 2;
                {
                    const char *cq2[1] = { NULL };
                    char cv[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "teaching_offer_max", cq2, 1, cv, 1) > 0) {
                        char cb2[KB_TERM_LEN]; snprintf(cb2, sizeof cb2, "%s", cv[0]);
                        long v = strtol(kb_dequote(cb2), NULL, 10);
                        /* U3: zero e' una risposta, non un'assenza — il
                         * registro di chi parla dice di non offrire frasi. */
                        if (v >= 0) cap = v;
                    }
                }
                /* M13: QUALI forme offrire lo decide la KB guardando la forma
                 * del turno (`turn_teaching_offer/2`), non l'ordine in cui
                 * l'elenco e' scritto. Se la derivazione non produce nulla —
                 * perche' il turno non ha struttura pubblicata, o perche'
                 * nessuna regola combacia — resta l'elenco completo: una
                 * diagnosi assente non deve poter togliere l'offerta. */
                char offers[8][KB_TERM_LEN];
                const char *sq[2] = { "current_turn", NULL };
                size_t no = kb_match(b->kb, "turn_teaching_offer", sq, 2,
                                     offers, 8);
                if (no == 0) {
                    const char *oq[2] = { NULL, NULL };
                    no = kb_match(b->kb, "word_teaching_offer", oq, 2, offers, 8);
                }
                for (size_t oi = 0; oi < no && (long)oi < cap; oi++) {
                    const char *fq2[2] = { offers[oi], NULL };
                    char text[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "word_teaching_offer", fq2, 2, text, 1) != 1) continue;
                    char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", text[0]);
                    const char *phrase = kb_dequote(tb);
                    /* la parola entra nella frase dove la frase la chiede */
                    for (const char *p = phrase; *p && to + 1 < sizeof teach; ) {
                        if (!strncmp(p, "{topic}", 7)) {
                            to += (size_t)snprintf(teach + to, sizeof teach - to, "%s", sw);
                            p += 7;
                        } else if (!strncmp(p, "{middle}", 8)) {
                            to += (size_t)snprintf(teach + to, sizeof teach - to,
                                                   "%s", middle[0] ? middle : sw);
                            p += 8;
                        } else if (!strncmp(p, "{article}", 9)) {
                            /* gen506 — L'ARTICOLO E' CONCORDANZA, NON UNA LETTERA
                             *
                             * glm-test §6.2: «say «something is a eiffel»» — la
                             * «a» era scritta dentro il template. E' proprio il
                             * messaggio con cui parrot0 chiede di essere
                             * insegnato: sbagliarci la grammatica insegna male.
                             * `p0_indef_article` legge la KB (la stessa che il
                             * resto del motore usa per «a»/«an»), quindi una
                             * lingua o un'eccezione nuova e' un fatto. */
                            char art[16];
                            p0_indef_article(b, sw, art, sizeof art);
                            to += (size_t)snprintf(teach + to, sizeof teach - to,
                                                   "%s", art[0] ? art : "a");
                            p += 9;
                        } else teach[to++] = *p++;
                        teach[to] = '\0';
                    }
                    if (oi + 1 < no && (long)(oi + 1) < cap)
                        to += (size_t)snprintf(teach + to, sizeof teach - to, "; ");
                }
                char sw_said[KB_TERM_LEN];
                snprintf(sw_said, sizeof sw_said, "%s", sw);
                for (char *z = sw_said; *z; z++) if (*z == '_') *z = ' ';
                const KbResponseSlot slots[] = { {"topic", sw_said}, {"teach", teach} };
                kb_response_slots(b, teach[0] ? "fallback_gap_offer"
                                              : "fallback_gap_offer_plain",
                                  slots, 2, cand, sizeof cand);
            }
        } else {
            {
                const KbResponseSlot slots[] = { {"topic", sw} };
                kb_response_slots(b, "fallback_still_gap", slots, 1, cand, sizeof cand);
            }
        }
    }
    else if (strcmp(classic, b->last_reply) != 0) {
        /* Nessuna parola opaca da nominare: le parole c'erano tutte e a non
         * esserci e' il ponte. */
        machinery_gap_record(b, canon, raw);
        gap_record_as(b, canon, raw, "blind_wall");
        /* ── gen413: L'AUTOCORREZIONE AVVIENE QUI, NEL TURNO ─────────────────
         *
         * Questo ramo e' l'unico posto dove ha senso, e l'ancora del gen406 dice
         * perche': se nessuna parola era opaca, leggere non puo' colmare niente
         * — le parole c'erano tutte. L'unica mossa e' proporre, ed e' proprio
         * adesso che serve, non quando qualcuno lo chiede.
         *
         * Finora il ciclo funzionava ma andava INNESCATO: «prova a ripararti»
         * era un turno dell'utente. Un sistema che si ripara solo se glielo
         * chiedi non si sta riparando da solo. La porta e' sempre la stessa —
         * il prompt — quindi il tentativo va fatto sul muro, prima di
         * dichiararlo.
         *
         * E' sicuro per costruzione, non per fiducia: `repair_try` asserisce in
         * ipotetico, RIPONE il turno, e tiene solo cio' che lo fa rispondere.
         * Un tentativo fallito non lascia niente. Percio' il peggio che puo'
         * capitare e' lo stesso muro di prima, pagato un po' piu' caro.
         *
         * L'interruttore e' un fatto (`self_correct_on_wall/1`): spegnerlo non
         * richiede di ricompilare, e chi vuole il muro nudo lo puo' avere. */
        {
            const char *onq[] = { "on" };
            const char *busy[] = { "1" };
            if (kb_query(b->kb, "self_correct_on_wall", onq, 1) &&
                !kb_query(b->kb, "repairing", busy, 1) &&
                !kb_query(b->kb, "self_correcting", busy, 1)) {
                kb_set_origin(b->kb, KB_REFLECTIVE);
                kb_assert(b->kb, "self_correcting", busy, 1);
                kb_set_origin(b->kb, KB_SESSION);
                char learned[512]; learned[0] = '\0';
                const char *ra[1] = { "1" };
                kb_assert(b->kb, "repairing", ra, 1);
                int fixed = self_repair_target(b, canon, learned, sizeof learned);
                kb_retract(b->kb, "repairing", ra, 1);
                char again[900]; again[0] = '\0';
                if (fixed > 0) brain_respond(b, raw, again, sizeof again);
                kb_retract(b->kb, "self_correcting", busy, 1);
                /* Si tiene solo se il turno ORA risponde davvero: un ponte che
                 * sposta il muro da una frase all'altra non e' una riparazione. */
                if (fixed > 0 && again[0] && strcmp(again, classic) != 0) {
                    char msg[1100];
                    const KbResponseSlot sl[] = { {"bridge", learned}, {"answer", again} };
                    if (!kb_response_slots(b, "self_corrected_on_wall", sl, 2,
                                           msg, sizeof msg))
                        { const KbResponseSlot _rs[] = { { "again", again }, { "learned", learned } };
      kb_term_say(b, "x_i_was_missing_a_piece_and_taught_it_to_mys", _rs, 2, msg, sizeof msg);
                          put(msg, out, out_size); }
                    return;
                }
            }
        }
        put(classic, out, out_size);
        b->fallbacks++;
        return;
    }
    else {
        machinery_gap_record(b, canon, raw);
        gap_record_as(b, canon, raw, "blind_wall");
        kb_term_say(b, "wall_generic", NULL, 0, cand, sizeof cand);
    }
    /* Anti-ripetizione: ogni chiamata avanza il contatore della famiglia, quindi
     * richiedere la frase E' gia' il modo di chiederne un'altra. */
    for (size_t t = 0; t < WALL_TRIES && strcmp(cand, b->last_reply) == 0; t++)
        kb_term_say(b, "wall_generic", NULL, 0, cand, sizeof cand);
    put(cand, out, out_size);
    b->fallbacks++;
}

/* gen80: true if word `w` is a likely intent-marker that starts a sub-turn
 * after a discourse connector like "e"/"and" in a compound utterance. */
/* ── gen505x — «QUESTO TESTO E' UN'ACCETTAZIONE?», in un posto solo ────────
 *
 * Era una catena di nove `||` valutata sul turno intero, e quindi rispondeva
 * «si'» a «yes» e «no» a «yes, learn about it» (glm-test §3.6). Estratta qui
 * per poterla porre due volte — sul turno e sulla sua prima parola — senza
 * duplicare la congiunzione, che e' il mantra #5. Le classi restano quelle:
 * questa funzione non conosce nessuna parola. */
static int p0_is_confirmation(Brain *b, const char *t) {
    if (!b || !t || !*t) return 0;
    return lex_class_member(b, "99_registry_lex3877", t) ||
           lex_class_member(b, "99_registry_lex3877_2", t) ||
           lex_class_member(b, "99_registry_lex3878", t) ||
           lex_class_member(b, "99_registry_lex3878_2", t) ||
           lex_class_member(b, "stance_predicate", t) ||
           lex_class_member(b, "99_registry_lex3879_2", t) ||
           lex_class_member(b, "99_registry_lex3880", t) ||
           lex_class_member(b, "99_registry_lex3880_2", t) ||
           lex_prefix_member(b, "99_registry_lex3879_3", t) ||
           lex_prefix_member(b, "99_registry_lex3880_3", t) ||
           lex_class_member(b, "affirmation_word", t) ||
           lex_class_member(b, "assent_word", t) ||   /* gen506f: una conoscenza sola */
           strcmp(t, "s\u00ec") == 0;
}

static int is_intent_starter(Brain *b, const char *w) {
    /* gen335 round-3: KB-first migration — query intent_starter/1 from KB
     * instead of a hardcoded C array. The engine is fixed; the lexicon learns. */
    if (b && b->kb && w && *w) {
        char atom[64]; size_t j = 0;
        for (const char *c = w; *c && j + 1 < sizeof atom; c++)
            atom[j++] = (char)tolower((unsigned char)*c);
        atom[j] = 0;
        const char *args[] = {atom};
        return kb_query(b->kb, "intent_starter", args, 1);
    }
    return 0;
}

/* gen88: true if word `w` is a negation marker that should cause the sub-turn
 * to be suppressed (e.g., "dont answer", "non rispondere"). */
static int is_negation_marker(Brain *b, const char *w) {
    const char *q[] = { w };
    return b && b->kb && w && kb_query(b->kb, "negation_marker", q, 1);
}

/* gen80: split `canon` on discourse connectors where the second half starts
 * with an intent marker, dispatch each sub-turn, and join responses. Returns
 * 1 if decomposition was applied, 0 to use normal dispatch. */
/* ── 20 settembre 2026 — UNA DECOMPOSIZIONE ABBANDONATA NON LASCIA FATTI ───
 *
 * Reperto del filosofo razionale (docs/plans/the-rational-philosopher.md §D.1).
 *
 *     for the conversational move careful beginning say alpha and explain
 *     what is unclear.
 *
 * `decompose_and_dispatch` taglia su « and » e manda la PRIMA meta' al
 * registro intera, per davvero: la forma di lezione la legge e asserisce
 * `dialogue_move_text(careful_beginning, en, alpha)` — la resa TRONCATA. Poi
 * la seconda meta' non viene rivendicata da nessuno, la decomposizione si
 * annulla (`return 0`) e il turno intero viene dispatchato di nuovo, stavolta
 * con la resa giusta. La risposta e' corretta e in KB restano DUE lezioni, di
 * cui una falsa — ed e' quella che poi parla.
 *
 * Non e' un difetto di «and»: e' che una lettura ABBANDONATA aveva comunque
 * scritto. Qualunque modulo con un effetto — una lezione, un fatto personale,
 * una policy — lascia la meta' di se' dietro a ogni split che non regge. Una
 * decomposizione e' un'IPOTESI sul turno: finche' non e' accettata, i suoi
 * effetti non sono del mondo.
 *
 * Qui c'e' solo la meccanica: il giornale della KB (`kb_journal_*`) dice che
 * cosa e' entrato di nuovo, e l'annullamento lo ritira. Il C non sa quali
 * fatti, di quale modulo, ne' perche'. Le righe «=» (gia' noto) e «!»
 * (rifiutato) non si toccano: non le ha messe questa lettura. */
static void decompose_undo(KB *kb) {
    char (*lines)[KB_TERM_LEN] = NULL;
    size_t n = kb_journal_stop(kb, &lines);
    for (size_t i = 0; i < n; i++) {
        if (lines[i][0] != '+') continue;
        char row[KB_TERM_LEN]; snprintf(row, sizeof row, "%s", lines[i] + 1);
        char *lb = strchr(row, '(');
        if (!lb) continue;
        *lb = '\0';
        char *body = lb + 1;
        size_t bl = strlen(body);
        while (bl && (body[bl - 1] == ')' || body[bl - 1] == ' ')) body[--bl] = '\0';
        /* Gli argomenti sono separati da «, » AL LIVELLO ZERO: un testo citato
         * puo' contenere una virgola, e spezzarci sopra ritirerebbe un fatto
         * diverso da quello entrato. */
        const char *argv[KB_MAX_ARGS];
        char args[KB_MAX_ARGS][KB_TERM_LEN];
        size_t argc = 0, o = 0; int q = 0;
        args[0][0] = '\0';
        for (size_t k = 0; body[k] && argc < KB_MAX_ARGS; k++) {
            if (body[k] == '"') q = !q;
            if (!q && body[k] == ',' && body[k + 1] == ' ') {
                args[argc][o] = '\0'; argc++; o = 0; k++;
                if (argc < KB_MAX_ARGS) args[argc][0] = '\0';
                continue;
            }
            if (o + 1 < KB_TERM_LEN) args[argc][o++] = body[k];
        }
        if (argc < KB_MAX_ARGS) { args[argc][o] = '\0'; argc++; }
        if (q) continue;                 /* citazione non chiusa: non si indovina */
        for (size_t k = 0; k < argc; k++) argv[k] = args[k];
        kb_retract(kb, row, argv, argc);
    }
    free(lines);
}

static int decompose_and_dispatch(Brain *b, const char *canon, const char *input,
                                   char *out, size_t out_size) {
    if (b && b->kb) {
        char guards[32][KB_TERM_LEN];
        const char *gq[] = { "decompose", NULL };
        size_t ng = kb_match(b->kb, "compound_guard", gq, 2, guards, 32);
        for (size_t gi = 0; gi < ng; gi++)
            if (kb_cue_match(b, kb_dequote(guards[gi]), canon)) return 0;

        /* Some typed spans are atomic for discourse decomposition. The KB
         * assigns that policy to an open span role; adding a cue to the role
         * inherits it without a new literal or branch here. */
        InputSpan spans[64]; int ambiguous = 0;
        size_t ns = input_segment(b->kb, input, spans, 64, &ambiguous);
        if (!ambiguous) {
            for (size_t i = 0; i < ns; i++) {
                char type[KB_TERM_LEN];
                input_span_type(&spans[i], type, sizeof type);
                const char *policy[] = { type, "whole" };
                if (kb_query(b->kb, "decompose_span_policy", policy, 2))
                    return 0;
            }
        }
    }
    /* Don't decompose structured prompts — they have their own parser. */
    if (strncmp(canon, "premise:", 8) == 0 ||
        strncmp(canon, "label premise:", 14) == 0 ||
        strncmp(canon, "explain premise:", 16) == 0 ||!lex_prefix_member(b, "99_registry_lex1963", canon) == 0 ||!lex_prefix_member(b, "99_registry_lex1964", canon) == 0 ||!lex_prefix_member(b, "99_registry_lex1965", canon) == 0 ||
        kb_prefix_remainder(b, "sequence_learning_prefix", canon) != NULL)
        return 0;

    /* ⚠ gen505x — IL PUNTO COME SEPARATORE: PROVATO E ANNULLATO.
     *
     * «la seconda frase coordinata non viene letta mai» (glm-test §6.6) e' vero
     * e il punto sarebbe il confine giusto. Aggiungerlo funziona sui casi
     * positivi — «My name is Marco. I live in Turin.» passa da «Got it: your
     * name is Turin» a due fatti giusti, e `decompose.p0t` migliora 3/2 -> 4/1.
     *
     * Ma la POLARITA' non sopravvive al taglio:
     *
     *     socrates does not live in rome. He lives in athens.
     *       -> «Learned: socrates does not live in rome.
     *           Learned: socrates does not live in ATHENS.»
     *
     * cioe' la negazione della prima frase si scrive anche sulla seconda: un
     * fatto FALSO in KB, la classe peggiore. I casi positivi restano corretti,
     * quindi il difetto e' nella lettura della seconda meta', non nel taglio.
     *
     *   verdetto    annullato (2026-09-07, gen505x)
     *   ragione     la polarita' della prima frase contamina la seconda; NON e'
     *               `negate1/negate2`, che sopprimono un sotto-turno e non ne
     *               cambiano il segno
     *   condizione  la lettura del secondo sotto-turno, ancora non localizzata
     *   specie      prematuro — il confine e' giusto, manca che il segno resti
     *               dentro la sua frase
     *
     * Regola d'arresto 3: danno collaterale che scrive un fatto falso, si
     * annulla e si sale di livello. */
    const char *connectors[] = {" e ", " and ", " ed ", " ma ", " but ", NULL};
    const char *conn = NULL, *conn_text = NULL;
    size_t conn_len = 0;
    int is_but = 0;
    for (const char *const *c = connectors; *c; c++) {
        const char *pos = strstr(canon, *c);
        if (pos && (!conn || pos < conn)) {
            conn = pos; conn_len = strlen(*c); conn_text = *c;
            is_but = (strcmp(*c, " ma ") == 0 || strcmp(*c, " but ") == 0);
        }
    }
    if (!conn) return 0;

    const char *after = conn + conn_len;
    while (*after && isspace((unsigned char)*after)) after++;
    if (!*after) return 0;

    char first_word[64]; size_t fw = 0;
    while (after[fw] && !isspace((unsigned char)after[fw]) && fw + 1 < 64)
        { first_word[fw] = (char)tolower((unsigned char)after[fw]); fw++; }
    first_word[fw] = '\0';

    if (!is_intent_starter(b, first_word)) return 0;

    char sub1[256], sub2[256];
    size_t cpos = (size_t)(conn - canon);
    size_t len = strlen(canon);
    if (cpos >= sizeof sub1) cpos = sizeof sub1 - 1;
    memcpy(sub1, canon, cpos); sub1[cpos] = '\0';
    size_t s2len = len - cpos - conn_len;
    if (s2len >= sizeof sub2) s2len = sizeof sub2 - 1;
    memcpy(sub2, conn + conn_len, s2len); sub2[s2len] = '\0';

    /* gen240: peel a leading sequencer ("then", "also", "poi", …) off the second
     * sub-turn so "<acquire X> and THEN <use X>" dispatches the clean clause to its
     * module (e.g. "look up X and then tell me about X" -> acquire, then recall). */
    {
        /* The sequencers come from `sequencer/1` in lexicon.p0 — the same class
         * the rest of the engine reads — so one taught at runtime is peeled
         * here too. This was the third C copy of that list. */
        const char *seqvar[] = {NULL};
        char seqw[64][KB_TERM_LEN];
        size_t nseq = kb_match(b->kb, "sequencer", seqvar, 1, seqw, 64);
        for (;;) {
            char *s = sub2; while (*s == ' ' || *s == ',' || *s == '.') s++;
            size_t adv = 0;
            for (size_t k = 0; k < nseq; k++) {
                const char *w = kb_dequote(seqw[k]);
                size_t wl = strlen(w);
                if (strncmp(s, w, wl) == 0 && (s[wl] == ' ' || s[wl] == '\0'))
                    { adv = (size_t)(s - sub2) + wl; break; }
            }
            if (!adv) break;
            memmove(sub2, sub2 + adv, strlen(sub2 + adv) + 1);
        }
    }

    char r1[1024] = "", r2[1024] = "";
    int h1 = 0, h1_disc = 0, h2 = 0;
    int negate1 = 0, negate2 = 0;

    /* gen88: check if either sub-turn starts with a negation marker. */
    {
        char *sw[8]; char b1[256], b2[256];
        snprintf(b1, sizeof b1, "%s", sub1);
        snprintf(b2, sizeof b2, "%s", sub2);
        size_t n1 = split_words(b1, sw, 8);
        if (n1 > 0 && is_negation_marker(b, sw[0])) negate1 = 1;
        size_t n2 = split_words(b2, sw, 8);
        if (n2 > 0 && is_negation_marker(b, sw[0])) negate2 = 1;
    }

    /* ── gen505x — UNA SOTTO-FRASE PORTA IL PROPRIO GREZZO ───────────────────
     *
     * Le due meta' venivano dispatchate con la loro `norm` (sub1/sub2) ma con il
     * `raw` dell'INTERO turno. I lettori che leggono il grezzo — e sono quelli
     * dei fatti personali — vedevano quindi ancora tutte e due le frasi:
     *
     *     My name is Marco and I live in Turin  ->  «Nice to meet you, Turin!»
     *
     * cioe' lo split avveniva e non serviva a niente, perche' il valore veniva
     * ripescato dall'altra meta'. Reperto di Buffy, glm-test §3.4. */
    /* ⚠ E il grezzo va TAGLIATO, non canonicalizzato: passare `sub1` come raw
     * perde le maiuscole («Got it: your cat is luna»), e il grezzo e' proprio
     * il posto dove la superficie originale sopravvive. Il connettore compare
     * anche nel grezzo, quindi si taglia li'; se non lo si trova si resta al
     * comportamento storico (turno intero) invece di indovinare. */
    char raw1[256], raw2[256];
    const char *rin1 = input, *rin2 = input;
    {
        const char *rp = input ? strstr(input, conn_text) : NULL;
        if (rp) {
            size_t rl = (size_t)(rp - input);
            if (rl < sizeof raw1) {
                memcpy(raw1, input, rl); raw1[rl] = '\0';
                const char *r2s = rp + conn_len;
                while (*r2s && isspace((unsigned char)*r2s)) r2s++;
                snprintf(raw2, sizeof raw2, "%s", r2s);
                rin1 = raw1; rin2 = raw2;
            }
        }
    }
    /* Da qui in poi le due meta' vengono dispatchate PER DAVVERO: il giornale
     * apre, e ogni uscita senza accettare la decomposizione lo annulla. */
    if (b->kb) kb_journal_start_scoped(b->kb, KB_SESSION | KB_BASE);
    if (!is_but) {
        for (size_t i = 0; i < registry_len; i++) {
            if (negate1) break; /* gen88: skip negated sub-turn */
            if (registry[i].handle(b, sub1, rin1, r1, sizeof r1)) {
                h1 = 1;
                if (strcmp(registry[i].name, "discourse") == 0) h1_disc = 1;
                if (b) {
                    snprintf(b->last_reply, sizeof b->last_reply, "%s", r1);
                    snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
                }
                break;
            }
        }
        if (!h1 && !negate1) { if (b->kb) decompose_undo(b->kb); return 0; }
    } /* first sub-turn unclaimed → fall through to normal dispatch */

    for (size_t i = 0; i < registry_len; i++) {
        if (negate2) break; /* gen88: skip negated sub-turn */
        if (registry[i].handle(b, sub2, rin2, r2, sizeof r2)) {
            h2 = 1; break;
        }
    }
    if (!h2 && !negate2) { if (b->kb) decompose_undo(b->kb); return 0; }

    /* gen254: if the second half only earned repair's clarification ("who or
     * what does 'it' refer to?"), the WHOLE turn may still be answerable by a
     * downstream compound frame (mod_knowledge reads "capital of X, and what
     * year did it ..." in one piece). Prefer that full answer; keep the
     * half+clarification only when nothing downstream claims. */
    if (h1 && h2 && strstr(r2, "refer to?")) {
        char full[1024] = "";
        for (size_t i = 0; i < registry_len; i++) {
            if (strcmp(registry[i].name, "compose") == 0) continue;
            if (strcmp(registry[i].name, "repair") == 0) continue;
            if (registry[i].handle(b, canon, input, full, sizeof full)) {
                if (!strstr(full, "refer to?")) {
                    /* Accettata su tutto il turno: anche qui il giornale chiude. */
                    if (b->kb) { char (*keep)[KB_TERM_LEN] = NULL; kb_journal_stop(b->kb, &keep); free(keep); }
                    snprintf(out, out_size, "%s", full);
                    if (b) {
                        snprintf(b->last_reply, sizeof b->last_reply, "%s", full);
                        snprintf(b->last_module, sizeof b->last_module, "%s",
                                 registry[i].name);
                    }
                    return 1;
                }
                break;
            }
        }
    }

    /* gen349: a handler that reads the whole turn from `input` (e.g.
     * mod_wordproblem) answers both halves identically — emit it once, not
     * "15 dollars. 15 dollars.". */
    if (r1[0] && !strcmp(r1, r2))
        snprintf(out, out_size, "%s", r1);
    else
        snprintf(out, out_size, "%s%s%s", r1,
                 (r2[0] && r1[0]) ? " " : "", r2);
    /* Accettata: cio' che le due meta' hanno scritto e' del mondo. */
    if (b->kb) { char (*keep)[KB_TERM_LEN] = NULL; kb_journal_stop(b->kb, &keep); free(keep); }
    if (!is_but && h1 && !h1_disc) update_topics(b, sub1);
    return 1;
}

/* gen216 (docs/plans/the-linguistic-glue.md, G2 — first pull from glue-bench's gap map):
 * resolve a standalone entity pronoun to the most recent entity and RE-DISPATCH the
 * rewritten turn, so a reference carries across turns ("tell me about the heart" then
 * "what is it part of" -> "what is heart part of" -> circulatory). This is linguistic
 * glue as a DETERMINISTIC operation over real session state (b->last_entity), not an
 * emergent coherence field (PRINCIPLES anti-impostor). Conservative: runs only as a
 * FALLBACK when the turn as-is was not understood, and claims only if a real module
 * answers the resolved turn — so it never hijacks a turn that already works. Skips coref
 * itself to avoid re-entry. Mirror of pragma_peel. */
/* gen335 (long-conversation, R2 — F.'s steer: entities ACCUMULATE, so "not that one
 * but the one before" must resolve): the mentioned entities are an ORDERED HISTORY of
 * KB facts entity_mentioned(Name, Seq) — unbounded and queryable — NOT a single C
 * field (b->last_entity was the debt the plan names). A pronoun resolves to a POSITION
 * in that history (most recent by default; a back-reference "before"/"earlier"/"prima"
 * steps one earlier), open to more ordinals taught later. Seq lives in the REFLECTIVE
 * layer (entity_seq_max/1), never persisted. */
static long entity_max_seq(Brain *b, const char *name) {
    const char *q[2] = { name, NULL };
    char v[16][KB_TERM_LEN];
    size_t n = kb_match(b->kb, "entity_mentioned", q, 2, v, 16);
    long m = -1;
    for (size_t i = 0; i < n; i++) { long s = strtol(v[i], NULL, 10); if (s > m) m = s; }
    return m;
}
static long next_entity_seq(Brain *b) {
    const char *q[1] = { NULL };
    char v[1][KB_TERM_LEN]; long n = 0;
    if (kb_match(b->kb, "entity_seq_max", q, 1, v, 1) == 1) n = strtol(v[0], NULL, 10);
    long nx = n + 1;
    kb_set_origin(b->kb, KB_REFLECTIVE);
    if (n > 0) { char ob[24]; snprintf(ob, sizeof ob, "%ld", n);
                 const char *rq[1] = { ob }; kb_retract(b->kb, "entity_seq_max", rq, 1); }
    char nb[24]; snprintf(nb, sizeof nb, "%ld", nx);
    const char *na[1] = { nb }; kb_assert(b->kb, "entity_seq_max", na, 1);
    return nx;
}
/* gen514 — il nome del referente piu' recente (quello con `entity_seq_max`). */
static void top_entity_name(Brain *b, char *out, size_t out_size) {
    if (!out || out_size == 0) return;
    out[0] = '\0';
    if (!b || !b->kb) return;
    const char *sq[1] = { NULL }; char sv[1][KB_TERM_LEN];
    if (kb_match(b->kb, "entity_seq_max", sq, 1, sv, 1) != 1) return;
    const char *nq[2] = { NULL, sv[0] }; char nv[1][KB_TERM_LEN];
    if (kb_match(b->kb, "entity_mentioned", nq, 2, nv, 1) == 1)
        snprintf(out, out_size, "%s", kb_dequote(nv[0]));
}
/* Record a mentioned entity into the ordered KB history (lowercased). Skips a dup of
 * the current most-recent so a repeated mention does not spam the sequence. */
static void note_entity_seq(Brain *b, const char *raw_name) {
    if (!b || !b->kb || !raw_name) return;
    char low[KB_TERM_LEN]; size_t j = 0;
    /* ⚠ UN PRONOME NON E' UN REFERENTE.
     *
     * I candidati si raccoglievano per MAIUSCOLA, e la maiuscola di inizio frase
     * non e' un nome: «He reviewed the draft» registrava `he` nella storia del
     * discorso, e il turno dopo «Luca reviewed it» legava `it` a `he`,
     * producendo `reviewed(luca, he)`. Un riferimento che riferisce un
     * riferimento non individua niente: e' la stessa specie del pronome scritto
     * come entita', un passo piu' in la'.
     *
     * Quali superfici riferiscano e' conoscenza (`entity_pronoun/1`), quindi qui
     * non c'e' nessun elenco: c'e' la domanda. */
    { char probe[KB_TERM_LEN]; size_t k = 0;
      for (size_t i = 0; raw_name[i] && k + 1 < sizeof probe; i++) {
          unsigned char c = (unsigned char)raw_name[i];
          if (isalnum(c) || c == '_') probe[k++] = (char)tolower(c);
      }
      probe[k] = '\0';
      if (k && is_entity_pronoun(b, probe)) return; }
    for (size_t i = 0; raw_name[i] && j + 1 < sizeof low; i++) {
        unsigned char c = (unsigned char)raw_name[i];
        if (isalnum(c) || c == '_') low[j++] = (char)tolower(c);
    }
    low[j] = '\0';
    if (j < 2) return;
    /* L3/I1 — e quali parole, qui, non riferiscano lo dice la KB
     * (`not_a_referent_here/1`, discourse.p0): l'unita' di una quantita' ha la
     * maiuscola di un nome e non lo e'. */
    { const char *nq[1] = { low };
      if (kb_query(b->kb, "not_a_referent_here", nq, 1)) {
          p0_trace(b, "refer", "«%s» is not a referent here", low);
          return; } }
    const char *sq[1] = { NULL }; char sv[1][KB_TERM_LEN]; long top = 0;
    if (kb_match(b->kb, "entity_seq_max", sq, 1, sv, 1) == 1) top = strtol(sv[0], NULL, 10);
    if (entity_max_seq(b, low) == top && top > 0) return;    /* already most recent */
    long s = next_entity_seq(b);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    char sb[24]; snprintf(sb, sizeof sb, "%ld", s);
    const char *a[2] = { low, sb }; kb_assert(b->kb, "entity_mentioned", a, 2);
    p0_trace(b, "refer", "mentioned %s (seq %ld)", low, s);
}

static int coref_resolve(Brain *b, const char *canon, char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char nm[64][KB_TERM_LEN]; const char *q0[2] = { NULL, NULL };
    size_t nn = kb_match(b->kb, "entity_mentioned", q0, 2, nm, 64);
    if (nn == 0) return 0;
    char names[64][KB_TERM_LEN]; long seqs[64]; size_t nh = 0;
    for (size_t i = 0; i < nn && nh < 64; i++) {
        long s = entity_max_seq(b, nm[i]); if (s < 0) continue;
        snprintf(names[nh], KB_TERM_LEN, "%s", nm[i]); seqs[nh] = s; nh++;
    }
    for (size_t i = 1; i < nh; i++) {                 /* insertion sort, seq desc */
        char tn[KB_TERM_LEN]; snprintf(tn, sizeof tn, "%s", names[i]); long ts = seqs[i];
        size_t k = i;
        while (k > 0 && seqs[k - 1] < ts) {
            snprintf(names[k], KB_TERM_LEN, "%s", names[k - 1]); seqs[k] = seqs[k - 1]; k--;
        }
        snprintf(names[k], KB_TERM_LEN, "%s", tn); seqs[k] = ts;
    }

    char buf[256]; size_t len = strlen(canon);
    if (len == 0 || len >= sizeof buf) return 0;
    memcpy(buf, canon, len + 1);
    char *w[64]; size_t nw = split_words(buf, w, 64);
    if (nw < 2) return 0;                             /* a bare pronoun is not a query */
    size_t pidx = nw;
    for (size_t i = 0; i < nw; i++) {
        const char *t = w[i];
        if (lex_class_member(b, "entity_pronoun", t)||lex_class_member(b, "entity_pronoun", t)||lex_class_member(b, "entity_pronoun", t)||lex_class_member(b, "entity_pronoun", t)||
            lex_class_member(b, "entity_pronoun", t)||lex_class_member(b, "entity_pronoun", t)||lex_class_member(b, "entity_pronoun", t)) { pidx = i; break; }
    }
    if (pidx == nw) return 0;

    size_t offset = 0;                               /* ordinal into the history */
    /* TODO(kb-first, gen489) — ⛔ CATENA COMPILATA: QUESTA CONGIUNZIONE NON E' CONOSCENZA.
     * Le condizioni qui sotto sono legate da `&&`/`||` nel C. Anche quando ogni
     * singola condizione legge la KB, l'INSIEME — quali condizioni, quante, in
     * che ordine, con quale polarita' — resta compilato: a runtime si puo'
     * insegnare un MEMBRO di una classe che esiste, mai una FORMA nuova. Finche'
     * la catena e' qui, l'insieme delle forme che parrot0 riconosce e' CHIUSO e
     * nessuna lezione lo apre — F., 2026-09-03: «e' la catena di && che deve
     * diventare essa stessa una regola nella KB».
     * Forma di arrivo: `turn_pattern(Forma, cue|not_cue|word|text, Arg)` piu'
     * `turn_pattern_intent(Forma, Intento)` — il motore generico e la spiegazione
     * stanno in `src/brain/00-lex.c` sopra `p0_turn_pattern_holds`, l'esempio
     * lavorato in `tests/p0t/language/taught_turn_form.p0t`. Vedi mantra #19. */
    if (kb_cue_match(b, "99_registry_lex2189", canon)||kb_cue_match(b, "99_registry_lex2189_2", canon)||kb_cue_match(b, "99_registry_lex2189_3", canon)||kb_cue_match(b, "99_registry_lex2189_4", canon)||kb_cue_match(b, "99_registry_lex2190", canon))
        offset = 1;
    if (offset >= nh) return 0;
    const char *ent = names[offset];
    /* L2 stadio 3 (docs/plans/l2-upgrade.md) — L'ANTECEDENTE SI CHIEDE ALLA KB,
     * E LA SCELTA LASCIA UNA RICEVUTA. La recenza e' il ripiego; una correzione
     * del maestro su QUESTA frase, o una lezione («its» = il soggetto della sua
     * frase), la precede: quale vale lo decide `reading_antecedent/2`. Senza
     * ricevuta la scelta non si poteva contestare, e finiva dentro l'atomo. */
    char pron[KB_TERM_LEN]; snprintf(pron, sizeof pron, "%s", strip_edge_punct(w[pidx]));
    const char *reason = "most_recent";
    char taught_ent[KB_TERM_LEN] = "";
    if (p0_taught_antecedent(b, pron, taught_ent, sizeof taught_ent)) {
        ent = taught_ent; reason = "reading_antecedent";
    }

    char rw[256]; size_t off = 0; rw[0] = '\0';
    for (size_t i = 0; i < nw && off + 1 < sizeof rw; i++) {
        const char *tok = (i == pidx) ? ent : w[i];
        off += (size_t)snprintf(rw + off, sizeof rw - off, "%s%s", i ? " " : "", tok);
    }
    if (!rw[0] || strcmp(rw, canon) == 0) return 0;
    p0_antecedent_receipt(b, pron, ent, reason);
    {   /* e quale frase ne e' uscita */
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        char qc[KB_TERM_LEN], qr[KB_TERM_LEN];
        p0_quote_text(canon, qc, sizeof qc);
        p0_quote_text(rw, qr, sizeof qr);
        if (qc[0] && qr[0]) {
            const char *wa[2] = { qc, qr };
            kb_assert(b->kb, "reading_rewrite", wa, 2);
        }
        kb_set_origin(b->kb, prev);
    }

    /* L3/I0 (24 settembre 2026) — IL RILANCIO RISPETTA LE STESSE CESSIONI.
     * Rilanciare il turno riscritto su tutto il registro, senza chiedere a
     * nessuna facolta' se deve cedere, scavalcava ogni condotta dichiarata in
     * KB: «Acetone boils at 56 degrees Celsius; its boiling point is …»
     * tornava al lettore di codice dopo che, nel dispatch normale, quello aveva
     * ceduto (l3-upgrade.md §17, T3). Le cessioni sono le stesse della porta
     * condivisa; il trace dice chi cede e chi risponde nel rilancio. */
    for (size_t i = 0; i < registry_len; i++) {
        if (strcmp(registry[i].name, "coref") == 0) continue;     /* no re-entry */
        if (p0_faculty_yields(b, registry[i].name, "open", rw, rw)) {
            p0_trace(b, "faculty", "%s!yield (coref retry)", registry[i].name);
            continue;
        }
        if (registry[i].handle(b, rw, rw, out, out_size)) {
            p0_trace(b, "faculty", "=> %s answers (coref retry «%.80s»)", registry[i].name, rw);
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            return 1;
        }
    }
    return 0;
}

/* gen221 (the-linguistic-glue.md, G2 — symptom #5, "one interlocutor across
 * faculties"): bridge MEMORY into ARITHMETIC, the essay's deepest absence-symptom
 * (the sense of talking to several independent systems rather than one). When the
 * user has told us a numeric personal value ("remember my favorite number is 7",
 * stored KB-first as user_value/2) and a later turn computes with it ("what is my
 * favorite number plus 3"), resolve the "my <key>" reference to the value INFERRED
 * from KB memory, rewrite the turn, and re-dispatch so mod_arith computes it
 * ("what is 7 plus 3" -> "10."). The continuity is a DETERMINISTIC substitution
 * over real KB state, not an emergent coherence field (PRINCIPLES anti-impostor).
 * Conservative, mirroring correction_peel/coref_resolve: it fires only when (a) a
 * "my <key>" matches a remembered NUMERIC user_value, (b) an arithmetic operator
 * follows the key in the same turn (so a pure recall is left for mod_memory), and
 * (c) some module actually claims the rewritten turn. Runs as a PRE-dispatch
 * normalization so a content module cannot mis-claim the unresolved turn first. */
static int memref_resolve(Brain *b, const char *canon, char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char buf[256]; size_t len = strlen(canon);
    if (len == 0 || len >= sizeof buf) return 0;
    memcpy(buf, canon, len + 1);
    char *w[64]; size_t nw = split_words(buf, w, 64);
    size_t mi = nw;
    for (size_t i = 0; i < nw; i++) if (lex_class_member(b, "99_registry_lex2234", w[i])) { mi = i; break; }
    if (mi == nw || mi + 1 >= nw) return 0;

    /* the key is the run of words after "my", stopping at the first operator or
     * number — a key names a thing, it is not part of the computation. */
    size_t run = 0;
    while (mi + 1 + run < nw) {
        const char *t = w[mi + 1 + run];
        double dv;
        if (arith_op_char(b, t) || parse_value(t, &dv)) break;
        run++;
    }
    if (run == 0) return 0;
    /* an operator must follow the key (else it is a recall, not a computation). */
    if (mi + 1 + run >= nw || !arith_op_char(b, w[mi + 1 + run])) return 0;

    /* longest-first: the longest key prefix that names a stored value wins. */
    char value[KB_TERM_LEN]; int found = 0; size_t span = 0;
    for (size_t s = run; s >= 1 && !found; s--) {
        char key[128]; size_t off = 0; key[0] = '\0';
        for (size_t k = 0; k < s && off + 1 < sizeof key; k++)
            off += (size_t)snprintf(key + off, sizeof key - off,
                                    "%s%s", k ? "_" : "", w[mi + 1 + k]);
        const char *q[2] = { key, NULL };
        char res[1][KB_TERM_LEN];
        if (kb_match(b->kb, "user_value", q, 2, res, 1) == 1) {
            snprintf(value, sizeof value, "%s", res[0]);
            span = s; found = 1;
        }
    }
    if (!found) return 0;

    /* rewrite "... my <key> <rest>" as "... <value> <rest>" and re-dispatch. */
    char rw[256]; size_t off = 0; rw[0] = '\0';
    for (size_t i = 0; i < nw && off + 1 < sizeof rw; i++) {
        if (i == mi) {
            off += (size_t)snprintf(rw + off, sizeof rw - off, "%s%s", i ? " " : "", value);
            i += span;                          /* skip the "my <key>" span */
            continue;
        }
        off += (size_t)snprintf(rw + off, sizeof rw - off, "%s%s", i ? " " : "", w[i]);
    }
    if (!rw[0] || !strcmp(rw, canon)) return 0;

    for (size_t i = 0; i < registry_len; i++) {
        if (registry[i].handle(b, rw, rw, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            return 1;
        }
    }
    return 0;
}

/* gen222 (the-linguistic-glue.md, G2 — symptom #3, "over-literal"): the result of a
 * computation is carried as a discourse antecedent so a PRECISATION can continue it.
 * Stored KB-first (per F.'s steer) as last_result/1 in the REFLECTIVE layer — inferred
 * back from the KB, never held in a C field, and never persisted (it is transient
 * working memory, regenerated by the next computation). Records ONLY a bare numeric
 * answer ("12."), never a sentence ("Yes.", "5. (...)"). Single fact: the previous
 * value is retracted before the new one is asserted. */
static void note_arith_result(Brain *b, const char *out) {
    if (!b || !b->kb || !out) return;
    size_t n = strlen(out);
    if (n < 2 || out[n - 1] != '.') return;           /* a value reply ends in '.' */
    char tmp[64];
    if (n - 1 >= sizeof tmp) return;
    memcpy(tmp, out, n - 1); tmp[n - 1] = '\0';        /* drop the trailing period */
    for (const char *p = tmp; *p; p++)                 /* purely numeric, nothing else */
        if (!isdigit((unsigned char)*p) && *p != '-' && *p != '.') return;
    double v;
    if (!parse_value(tmp, &v)) return;

    char prev[1][KB_TERM_LEN]; const char *q[1] = { NULL };
    if (kb_match(b->kb, "last_result", q, 1, prev, 1) == 1) {
        const char *pr[] = { prev[0] };
        kb_retract(b->kb, "last_result", pr, 1);
    }
    kb_set_origin(b->kb, KB_REFLECTIVE);               /* transient: never saved */
    const char *a[] = { tmp };
    kb_assert(b->kb, "last_result", a, 1);
    kb_set_origin(b->kb, KB_SESSION);                  /* restore conversation default */
}

/* gen222 (the-linguistic-glue.md, G2 — symptom #3, "over-literal"): a PRECISATION that
 * continues the previous computation. "what is 2 plus 2" then "and times 3" must mean
 * "(2 plus 2) times 3" = 12, not a literal fragment parrot0 cannot parse. The implicit
 * left operand is the last result, INFERRED from KB memory (last_result/1); the turn is
 * rewritten "what is <last_result> <tail>" and re-dispatched so the arithmetic core
 * computes it (EN+IT: "e per 3" -> 12). Continuity as a DETERMINISTIC substitution over
 * real KB state, not an emergent field (PRINCIPLES anti-impostor). Conservative: fires
 * only when (a) a last_result exists, (b) after an optional connector the turn is PURELY
 * an arithmetic tail (operator, then numbers/operators/"by", nothing else — so a normal
 * "and tell me about X" is never hijacked), and (c) some module claims the rewrite.
 * Pre-dispatch, mirroring memref_resolve. */
/* ── gen387: LA DOMANDA DI SEGUITO CON IL SOGGETTO ELISO ────────────────────
 *
 * In conversazione reale la seconda domanda su un argomento non lo ripete:
 *
 *     you> quante sono le carte del poker   ->  A poker has 52 cards.
 *     you> e quanti giocatori               ->  Non capisco ancora.
 *
 * Non e' una lacuna di conoscenza — `game_players(poker, …)` c'e' e «how many
 * players in poker» risponde. Manca la continuita': il soggetto e' rimasto due
 * turni indietro. E' lo stesso sintomo del pronome implicito, in una forma piu'
 * dura, perche' qui non c'e' nemmeno un pronome da risolvere.
 *
 * Meccanismo gemello di `continue_resolve` (gen222), che fa esattamente questo
 * per le code aritmetiche: si sbuccia un connettore INIZIALE — obbligatorio,
 * cosi' scatta solo su una continuazione dichiarata e mai su una domanda nuova —
 * si verifica che il residuo non nomini gia' un'entita' propria, e si riscrive
 * il turno con l'entita' saliente in coda. Conservativo come i suoi fratelli:
 * rivendica solo se un modulo risponde davvero al turno riscritto, quindi non
 * dirotta mai un turno che gia' funziona. Glue come sostituzione deterministica
 * su stato reale, mai continuita' plausibile inventata (PRINCIPLES anti-impostore).
 *
 * Quali parole siano connettori e' conoscenza (`conjunction/1`), non un elenco. */
static int topic_continue_resolve(Brain *b, const char *canon,
                                  char *out, size_t out_size) {
    if (!b || !b->kb) return 0;

    /* L'ARGOMENTO SALIENTE. `last_entity` lo porta quando a rispondere e' stata
     * una facolta' che lo registra; ma non tutte lo fanno — «quante sono le
     * carte del poker» passa da mod_quantity, che risponde di poker e non lo
     * segna. Il topic non sopravviveva fra facolta', che e' esattamente il
     * sintomo «piu' sistemi indipendenti invece di un interlocutore».
     *
     * Finche' ogni facolta' non registra il proprio argomento, si ricade sul
     * TURNO PRECEDENTE: si cerca li' l'ultima entita' che la KB conosce. E'
     * stato reale e ispezionabile, non una continuita' inventata. */
    char topic[KB_TERM_LEN] = "";
    if (b->has_last_topic && b->last_topic[0])
        snprintf(topic, sizeof topic, "%s", b->last_topic);
    else if (b->has_last_entity && b->last_entity[0])
        snprintf(topic, sizeof topic, "%s", b->last_entity);
    else if (b->has_last_input && b->last_input_canon[0]) {
        char prev[256]; snprintf(prev, sizeof prev, "%s", b->last_input_canon);
        char *pw[64]; size_t npw = split_words(prev, pw, 64);
        for (size_t k = npw; k-- > 0; ) {
            char d[256];
            char *tk = strip_edge_punct(pw[k]);
            if (strlen(tk) < 3 || is_stopword(b, tk)) continue;
            if (kb_describe_entity(b->kb, tk, d, sizeof d)) {
                snprintf(topic, sizeof topic, "%s", tk);
                break;
            }
        }
    }
    if (!topic[0]) return 0;

    char buf[256]; size_t len = strlen(canon);
    if (len == 0 || len >= sizeof buf) return 0;
    memcpy(buf, canon, len + 1);
    char *w[64]; size_t nw = split_words(buf, w, 64);
    if (nw < 2) return 0;

    const char *cq[] = { strip_edge_punct(w[0]) };
    if (!kb_query(b->kb, "conjunction", cq, 1)) return 0;   /* serve un connettore */

    /* G4 — NE' DEVE GIA' RIFERIRLA.
     *
     * Questa guardia diceva gia' la cosa giusta — «il residuo non deve gia'
     * nominare un'entita'» — ma la verificava solo per le entita' NOMINATE
     * (`kb_describe_entity`). «E il secondo?» non nomina: RIFERISCE. Il residuo
     * passava la guardia, il topic saliente veniva appeso in coda, e nasceva
     * «the second mensola» — un turno che poi qualcuno rivendicava all'indietro
     * rispondendo «quaderno blue» a una domanda su un LUOGO.
     *
     * Le due ellissi sono duali e vanno lasciate lavorare ciascuna sulla sua:
     *
     *   soggetto eliso, relazione presente  →  «e quanti giocatori»  → qui
     *   referente presente, relazione elisa →  «e il secondo?»       → G4
     *
     * Riferire e' un modo di nominare, quindi la cura non e' una guardia nuova
     * accanto a questa: e' questa guardia con l'estensione che le mancava. Che
     * cosa conti come espressione che riferisce lo dice `referring_surface/1`,
     * ed e' la STESSA nozione che usa l'ereditarieta' della relazione. */
    if (p0_turn_refers(b, canon)) return 0;

    /* Il residuo non deve gia' nominare un'entita': «e parlami del bridge» e'
     * una domanda su un ALTRO argomento, non la continuazione di questo. */
    for (size_t k = 1; k < nw; k++) {
        char d[256];
        char *tk = strip_edge_punct(w[k]);
        if (strlen(tk) < 3) continue;
        if (kb_describe_entity(b->kb, tk, d, sizeof d)) return 0;
    }

    char residue[256]; size_t off = 0; residue[0] = '\0';
    for (size_t k = 1; k < nw && off + 1 < sizeof residue; k++)
        off += (size_t)snprintf(residue + off, sizeof residue - off,
                                "%s%s", k > 1 ? " " : "", strip_edge_punct(w[k]));
    if (!residue[0]) return 0;

    char rw[320];
    snprintf(rw, sizeof rw, "%s %s", residue, topic);
    for (size_t r = 0; r < registry_len; r++) {
        if (strcmp(registry[r].name, "repair") == 0) continue;
        if (registry[r].handle(b, rw, rw, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[r].name);
            return 1;
        }
    }
    return 0;
}

/* gen505y — LA RISPOSTA DI SEGUITO «PIU' PRECISAMENTE».
 *
 * Il turno porta solo una richiesta di precisione (precision_request_cue/1):
 * la questione e' quella di prima, e cio' che si chiede e' un valore piu'
 * specifico. La fonte piu' specifica che parrot0 possiede e' la memoria
 * profonda: se dell'ultima entita' nominata ha letto la pagina, la definizione
 * letta e' la precisazione; se non l'ha letta e la politica lo consente, la
 * legge ora; altrimenti dice onestamente che piu' preciso di cosi' non sa
 * essere. Nessuna frase, nessuna cue e nessuna politica vivono qui. */
static int precision_resolve(Brain *b, const char *canon, const char *raw,
                             char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char low[256];
    snprintf(low, sizeof low, "%s", raw && *raw ? raw : canon);
    for (char *c = low; *c; c++) *c = (char)tolower((unsigned char)*c);
    size_t ll = strlen(low);
    while (ll && (low[ll - 1] == '.' || low[ll - 1] == '!' || low[ll - 1] == '?' || low[ll - 1] == ' ')) low[--ll] = '\0';
    char (*cues)[KB_TERM_LEN] = NULL; size_t nc = 0;
    const char *cq[1] = { NULL };
    int hit = 0;
    if (kb_match_all(b->kb, "precision_request_cue", cq, 1, &cues, &nc)) {
        for (size_t i = 0; i < nc && !hit; i++) {
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cues[i]);
            const char *cue = kb_dequote(cb);
            /* solo la richiesta: il turno non porta altro contenuto */
            if (*cue && kb_text_has_surface(low, cue) && ll <= strlen(cue) + 6) hit = 1;
        }
    }
    free(cues);
    if (!hit) return 0;
    /* Di che cosa si parlava: l'ultima domanda dell'interlocutore nel registro
     * della conversazione (`utterance/3`), e in essa l'ultima parola piena —
     * preferendo una gia' letta dalla memoria profonda. */
    char topic_buf[KB_TERM_LEN] = "";
    char last_q[256] = "";
    if (b->has_last_input && b->last_input_raw[0])
        snprintf(last_q, sizeof last_q, "%s", b->last_input_raw);
    if (last_q[0]) {
        char qb[256]; snprintf(qb, sizeof qb, "%s", last_q);
        for (char *c = qb; *c; c++) *c = (char)tolower((unsigned char)*c);
        char *qw[64]; size_t qn = split_words(qb, qw, 64);
        for (size_t i = qn; i > 0; i--) {
            const char *t = strip_edge_punct(qw[i - 1]);
            if (!*t || is_stopword(b, t)) continue;
            if (!topic_buf[0]) snprintf(topic_buf, sizeof topic_buf, "%s", t);
            const char *tq[2] = { t, NULL };
            char tmp[1][KB_TERM_LEN];
            if (kb_match(b->kb, "topic_read", tq, 2, tmp, 1) == 1) {
                snprintf(topic_buf, sizeof topic_buf, "%s", t); break;
            }
        }
    }
    const char *topic = topic_buf[0] ? topic_buf : (b->last_entity[0] ? b->last_entity : NULL);
    if (!topic) return 0;
    char def[1][KB_TERM_LEN];
    const char *dq[2] = { topic, NULL };
    if (kb_match(b->kb, "topic_definition", dq, 2, def, 1) != 1) {
        if (kb_query(b->kb, "acquisition_move", (const char *[]){ "acquire" }, 1)) {
            char d2[512] = ""; int nf = 0;
            network_acquire(b, topic, d2, sizeof d2, &nf);
        } else if (kb_query(b->kb, "acquisition_move", (const char *[]){ "propose" }, 1)) {
            /* la politica chiede di CHIEDERE: l'offerta, con la domanda in sospeso */
            board_close_kind(b, "gap_offer");
            char qq[KB_TERM_LEN]; snprintf(qq, sizeof qq, "\"%s\"", last_q[0] ? last_q : canon);
            board_open(b, "gap_offer", topic, qq);
            const KbResponseSlot sl[] = { { "topic", topic } };
            kb_response_slots(b, "learn_gap_offer", sl, 1, out, out_size);
            return 1;
        } else if (kb_query(b->kb, "acquisition_move", (const char *[]){ "decline_named" }, 1)) {
            const KbResponseSlot sl[] = { { "topic", topic } };
            kb_response_slots(b, "acquisition_declined_network", sl, 1, out, out_size);
            return 1;
        }
        if (kb_match(b->kb, "topic_definition", dq, 2, def, 1) != 1) {
            const KbResponseSlot sl[] = { { "answer", b->last_reply } };
            kb_response_slots(b, "precision_no_more", sl, 1, out, out_size);
            return 1;
        }
    }
    char db[KB_TERM_LEN]; snprintf(db, sizeof db, "%s", def[0]);
    const KbResponseSlot sl[] = { { "def", kb_dequote(db) } };
    kb_response_slots(b, "precision_from_memory", sl, 1, out, out_size);
    return 1;
}

static int continue_resolve(Brain *b, const char *canon, char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char res[1][KB_TERM_LEN]; const char *q[1] = { NULL };
    if (kb_match(b->kb, "last_result", q, 1, res, 1) != 1) return 0;

    char buf[256]; size_t len = strlen(canon);
    if (len == 0 || len >= sizeof buf) return 0;
    memcpy(buf, canon, len + 1);
    char *w[64]; size_t nw = split_words(buf, w, 64);
    if (nw == 0) return 0;

    size_t i = 0;                                       /* skip a leading connector */
    while (i < nw && (lex_class_member(b, "sequencer", w[i]) || lex_class_member(b, "sequencer", w[i]) ||
                      lex_class_member(b, "sequencer", w[i]) || lex_class_member(b, "sequencer", w[i]) ||
                      lex_class_member(b, "sequencer", w[i]) || lex_class_member(b, "sequencer", w[i]) ||
                      lex_class_member(b, "sequencer", w[i]))) i++;
    if (i >= nw || !arith_op_char(b, w[i])) return 0;      /* must lead with an operator */

    int saw_num = 0;                                    /* rest must be a pure arith tail */
    for (size_t k = i; k < nw; k++) {
        double dv;
            if (arith_op_char(b, w[k]) || lex_class_member(b, "99_registry_lex2442", w[k])) continue;
        if (parse_value(w[k], &dv)) { saw_num = 1; continue; }
        return 0;
    }
    if (!saw_num) return 0;

    char residue[256]; size_t off = 0; residue[0] = '\0';
    for (size_t k = i; k < nw && off + 1 < sizeof residue; k++)
        off += (size_t)snprintf(residue + off, sizeof residue - off,
                                "%s%s", k > i ? " " : "", w[k]);
    char rw[256];
    snprintf(rw, sizeof rw, "what is %s %s", res[0], residue);

    for (size_t r = 0; r < registry_len; r++) {
        if (registry[r].handle(b, rw, rw, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", registry[r].name);
            return 1;
        }
    }
    return 0;
}

/* gen240 (universal-comprehension): the session CONVERSATION LOG. Every turn — what
 * the user said and what parrot0 replied — becomes session KB knowledge as
 * utterance(Seq, Speaker, "text") (Seq monotonic; Speaker user|self), so the
 * dialogue itself is queryable/inferable ("what was the last thing you said?",
 * "the first sentence I said"). Bounded: the oldest beyond a window is retracted.
 * Logged at end-of-turn, so a recall query sees up to the PREVIOUS turn (the
 * current question is not yet logged when it is being answered). */
#define CONV_LOG_WINDOW 80
static void conv_log_one(Brain *b, const char *speaker, const char *text) {
    if (!b || !b->kb || !text || !*text) return;
    /* gen417b: un turno RIPOSTO per verificare una riparazione non e'
     * conversazione. Senza questa riga, la verifica di non-regressione
     * inquinerebbe il log con i propri tentativi — e siccome legge il log per
     * decidere, si guarderebbe le mani mentre le muove.
     * 14 settembre 2026: la riparazione e' una delle ragioni per cui un turno
     * e' INTERNO; quali siano (anche la lettura della prosa) lo dice la KB,
     * `inner_turn` in discourse.p0. */
    if (kb_query(b->kb, "inner_turn", NULL, 0)) return;
    char t[KB_TERM_LEN]; size_t o = 0;
    for (const char *c = text; *c && o + 4 < sizeof t; c++) {  /* leave room for quotes */
        char ch = *c;
        if (ch == '"') ch = '\'';
        if (ch == '\n' || ch == '\r' || ch == '\t') ch = ' ';
        t[o++] = ch;
    }
    t[o] = '\0';
    if (o == 0) return;
    char seq[24]; snprintf(seq, sizeof seq, "%ld", ++b->utter_seq);
    char quoted[KB_TERM_LEN + 4]; snprintf(quoted, sizeof quoted, "\"%s\"", t);
    kb_set_origin(b->kb, KB_SESSION);
    const char *a[] = { seq, speaker, quoted };
    kb_assert(b->kb, "utterance", a, 3);
    if (b->utter_seq > CONV_LOG_WINDOW) {                 /* drop the one out of window */
        char old[24]; snprintf(old, sizeof old, "%ld", b->utter_seq - CONV_LOG_WINDOW);
        char sp[1][KB_TERM_LEN]; const char *qs[] = { old, NULL, NULL };
        if (kb_match(b->kb, "utterance", qs, 3, sp, 1) > 0) {
            char tx[1][KB_TERM_LEN]; const char *qt[] = { old, sp[0], NULL };
            if (kb_match(b->kb, "utterance", qt, 3, tx, 1) > 0) {
                const char *r[] = { old, sp[0], tx[0] };
                kb_retract(b->kb, "utterance", r, 3);
            }
        }
    }
}
static void conv_log(Brain *b, const char *input, const char *reply) {
    conv_log_one(b, "user", input);
    conv_log_one(b, "self", reply);
}

/* gen404: L'USCITA UNICA DI UN TURNO.
 *
 * `brain_respond` aveva undici punti di ritorno, ognuno con la stessa coppia di
 * chiusure copiata a mano. Finche' erano due effetti innocui la duplicazione
 * costava poco; appena si e' aggiunta la terza — chiudere la lacuna quando il
 * turno RISPONDE — e' costata un bug silenzioso: la lacuna si chiudeva solo sui
 * turni che arrivavano in fondo alla funzione, e una risposta prodotta da una
 * scorciatoia lasciava il registro sporco per sempre.
 *
 * La chiusura non e' un giudizio di nessuno: una lacuna di macchineria e'
 * decidibile proprio perche' la prova del rimedio e' che il turno che murava ora
 * risponde. Senza di essa il registro sarebbe monotono crescente — un elenco di
 * rimpianti invece di una misura. */
static int turn_size_violated(Brain *b, const char *norm, const char *reply);

static size_t turn_done(Brain *b, const char *canon, const char *input,
                        char *out, size_t out_size) {
    if (b && kb_inference_expired(b->kb, "turn_done")) return 0;
    if (b && b->kb) kb_saturation_commit(b->kb);
    /* ⛔ L'ULTIMO CANCELLO: cio' che il turno aveva escluso non esce.
     *
     * Il registro puo' declinare e passare al modulo dopo; gli stadi che
     * rivendicano prima del registro (i «lead») no — restituiscono e basta.
     * Qui passano TUTTI, quindi qui la promessa vale per tutti: se la risposta
     * viola la misura dichiarata dal turno, al suo posto va il gap.
     *
     * Un gap e' peggio di una risposta giusta e MOLTO meglio di una estranea:
     * un muro si vede, una risposta sicura no. */
    if (b && b->kb && out && *out && canon &&
        turn_size_violated(b, canon, out)) {
        char msg[320];
        kb_term_say(b, "size_constraint_unmet", NULL, 0, msg, sizeof msg);
        put(msg, out, out_size);
    }
    /* A result produced after a bounded enumeration may have been based on an
     * amputated view.  The KB decides which caps are consequential and which
     * response family says so; C only applies the general guard. */
    if (b && b->kb && out && *out) {
        char response[1][KB_TERM_LEN];
        const char *rq[1] = { NULL };
        int saturated = 0;
        char rows[32][KB_TERM_LEN];
        const char *sq[3] = { NULL, NULL, NULL };
        size_t ns = kb_match(b->kb, "saturated_read", sq, 3, rows, 32);
        for (size_t i = 0; i < ns; i++) {
            char arity[1][KB_TERM_LEN], cap[1][KB_TERM_LEN];
            const char *aq[3] = { rows[i], NULL, NULL };
            if (kb_match(b->kb, "saturated_read", aq, 3, arity, 1) != 1)
                continue;
            const char *cq[3] = { rows[i], arity[0], NULL };
            if (kb_match(b->kb, "saturated_read", cq, 3, cap, 1) != 1)
                continue;
            const char *gq[2] = { rows[i], cap[0] };
            if (kb_query(b->kb, "saturation_guard", gq, 2)) {
                saturated = 1; break;
            }
        }
        if (saturated && kb_match(b->kb, "saturation_response", rq, 1,
                                  response, 1) == 1) {
            char family[KB_TERM_LEN];
            snprintf(family, sizeof family, "%s", response[0]);
            if (kb_response_slots(b, kb_dequote(family), NULL, 0,
                                  out, out_size))
                snprintf(b->last_module, sizeof b->last_module,
                         "%s", "saturation_guard");
        }
    }
    /* gen510 — PASSO 4 DEL PIANO DI TRADUZIONE (gloss.p0, `translate_turn`):
     * la lettura ottenuta per ipotesi resta nel contesto della risposta. Se
     * c'e' e su quali parole lo decide `turn_reply_qualifies/3`, la frase la
     * famiglia `translation_preface`; un muro non ha niente da qualificare.
     * gen511: si dicono TUTTE le ipotesi usate, una frase per parola.
     * TODO(handoff gen510): le vie che rispondono senza passare da turn_done
     * (i `return strlen(out)` di brain_respond) non ricevono la premessa. */
    if (b && b->kb && out && *out && strcmp(b->last_module, "fallback") != 0) {
        const char *wq[3] = { "current_turn", NULL, NULL };
        char (*ws)[KB_TERM_LEN] = NULL; size_t nws = 0;
        char pre[2048]; size_t pl = 0; pre[0] = '\0';
        if (kb_match_all(b->kb, "turn_reply_qualifies", wq, 3, &ws, &nws)) {
            for (size_t k = 0; k < nws && pl + 1 < sizeof pre; k++) {
                const char *eq[3] = { "current_turn", ws[k], NULL };
                char en[1][KB_TERM_LEN];
                if (kb_match(b->kb, "turn_reply_qualifies", eq, 3, en, 1) != 1) continue;
                char wb[KB_TERM_LEN]; snprintf(wb, sizeof wb, "%s", ws[k]);
                const KbResponseSlot sl[] = {
                    { "word", kb_dequote(wb) }, { "en", kb_dequote(en[0]) }
                };
                char line[512];
                if (!kb_response_slots(b, "translation_preface", sl, 2, line, sizeof line) || !*line)
                    continue;
                pl += (size_t)snprintf(pre + pl, sizeof pre - pl, "%s ", line);
            }
        }
        free(ws);
        if (pl && pl < sizeof pre && strncmp(out, pre, pl) != 0) {
            char joined[4096];
            snprintf(joined, sizeof joined, "%s%s", pre, out);
            put(joined, out, out_size);
        }
    }
    note_arith_result(b, out);
    /* gen434: CHI ha risposto, e — se nessuno ha registrato un esito — che il
     * turno e' stato considerato RISPOSTO. E' la terza gamba della derivazione,
     * ed e' quella che rende visibile la classe silenziosa: un turno «risposto»
     * da una facolta' della famiglia dei template e' un sospetto, non un
     * successo (docs/plans/fix-patterns.md, forma G). */
    if (b && b->kb) {
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        if (b->last_module[0]) {
            const char *ma[2] = { "current_turn", b->last_module };
            kb_assert(b->kb, "turn_module", ma, 2);
        }
        const char *oq[2] = { "current_turn", NULL };
        char seen[1][KB_TERM_LEN];
        if (kb_match(b->kb, "turn_outcome", oq, 2, seen, 1) == 0) {
            const char *oa[2] = { "current_turn", "answered" };
            kb_assert(b->kb, "turn_outcome", oa, 2);
        }
        kb_set_origin(b->kb, prev);
    }
    if (b && b->kb && strcmp(b->last_module, "fallback") != 0)
        machinery_gap_close(b, canon);
    /* 15 novembre 2026 — IL SEGUITO DEL TURNO (lo strato dopo il dispatch).
     *
     * Una risposta puo' non essere l'ultima cosa che il turno deve fare: una
     * lezione appena arrivata puo' aver reso leggibile la domanda su cui
     * parrot0 si era fermato, e riporla e' il passo che finora faceva chi lo
     * addestra (dossier 2026-11-15, §1.3). Qui c'e' UNA domanda alla KB —
     * `turn_continuation(current_turn, Frase)`: c'e' una frase da ridirsi
     * adesso? — e la meccanica: ridirsela come turno annidato, tenere il
     * seguito solo se regge (lo stesso criterio di `reread`), comporlo con la
     * risposta attraverso un template. QUANDO un turno abbia un seguito, quale
     * frase, e come si dica, e' conoscenza (discourse.p0 §10): una ragione
     * nuova domani — riprendere un'impresa, onorare un'offerta — e' una riga. */
    if (b && b->kb && out && *out && b->respond_depth == 1) {
        char follow[1][KB_TERM_LEN];
        const char *fq[2] = { "current_turn", NULL };
        if (kb_match(b->kb, "turn_continuation", fq, 2, follow, 1) == 1) {
            char fb[KB_TERM_LEN]; snprintf(fb, sizeof fb, "%s", follow[0]);
            const char *said = kb_dequote(fb);
            char first[P0_TURN_MAX]; snprintf(first, sizeof first, "%s", out);
            char inner[P0_TURN_MAX]; inner[0] = '\0';
            p0_trace(b, "follow", "re-posing «%s»", said);
            char *outer_view = b->active_turn_norm; b->active_turn_norm = NULL;
            size_t rn = *said ? brain_respond(b, said, inner, sizeof inner) : 0;
            b->active_turn_norm = outer_view;
            int holds = rn && inner[0] && !reply_is_wall(b, inner);
            p0_trace(b, "follow", "%s: %.120s", holds ? "holds" : "does not hold", inner);
            if (holds) {
                KbResponseSlot sl[2] = { { "reply", first }, { "answer", inner } };
                char joined[P0_TURN_MAX];
                if (kb_response_slots(b, "turn_continued", sl, 2, joined, sizeof joined) && *joined)
                    put(joined, out, out_size);
                else
                    put(first, out, out_size);
            } else {
                put(first, out, out_size);
            }
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        }
    }
    /* 16 settembre 2026 — LA CONDOTTA SULL'ESPRESSIONE (insegnamento
     * super-umano, U1). Prima che la risposta lasci il motore — UNA volta, al
     * livello esterno, cosi' i turni annidati non la trasformano due volte —
     * la KB e' consultata: `reply_conduct(Testo, Uscita)` (reply-conduct.p0).
     * Che cosa trasformare, in che cosa e quando e' conoscenza insegnata
     * parlando («from now on say the word CAVALLO instead of the word NO»);
     * qui c'e' solo la domanda. */
    if (b && b->kb && out && *out && b->respond_depth == 1) {
        char quoted[P0_TURN_MAX + 4];
        size_t qi = 0; quoted[qi++] = '"';
        for (const char *c = out; *c && qi + 2 < sizeof quoted; c++)
            quoted[qi++] = (*c == '"') ? '\'' : *c;
        quoted[qi++] = '"'; quoted[qi] = '\0';
        char shaped[1][KB_TERM_LEN];
        const char *cq[2] = { quoted, NULL };
        if (kb_match(b->kb, "reply_conduct", cq, 2, shaped, 1) == 1) {
            char *v = shaped[0]; size_t vl = strlen(v);
            if (vl >= 2 && v[0] == '"' && v[vl - 1] == '"') { v[vl - 1] = '\0'; v++; }
            if (*v && strcmp(v, out) != 0) {
                put(v, out, out_size);
                snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            }
        }
    }
    /* L3/I2 (25 settembre 2026, l3-upgrade.md §21) — I CONTABILI DOPO LA
     * RISPOSTA. `bookkeeper/1` corre prima del dispatch e non vede cio' che le
     * facolta' leggono nel turno; un'osservazione che confronta la lettura con
     * cio' che e' rimasto non letto deve venire dopo. Stessa forma: la KB
     * dichiara i contabili (`after_reply_bookkeeper/1`) e che cosa fanno
     * (`turn_after_reply/2`); qui si enumerano a ogni livello: una frase di
     * prosa o una clausola rilette come turni annidati sono unita' di
     * osservazione quanto il turno intero (l3-upgrade.md §23). */
    /* 28 settembre 2026 — NESSUN TETTO. Era `keepers[16]`: al diciassettesimo
     * contabile dichiarato in KB il motore ne spegneva in silenzio uno
     * qualsiasi (tre, con F5 e L4-7: `interlocutor_world_note` non girava e
     * nessuna traccia lo diceva). La lista la fa crescere la KB. */
    if (b && b->kb && b->respond_depth >= 1) {
        char (*keepers)[KB_TERM_LEN] = NULL;
        size_t nk = 0;
        const char *any[1] = { NULL };
        if (!kb_match_all(b->kb, "after_reply_bookkeeper", any, 1, &keepers, &nk)) nk = 0;
        /* 29 settembre 2026 — CHI OSSERVA CIO' CHE IL TURNO HA SCRITTO VIENE
         * DOPO CHI SCRIVE. L'ordine dei contabili era quello di caricamento
         * dei file: `interlocutor_world_note` (user-situations.p0) girava prima
         * della lezione (language-lessons.p0) e non vedeva la condizione
         * scritta nel mondo di chi parla. La KB dichiara gli osservatori
         * (`after_reply_observer/1`); qui si accodano. */
        {
            char (*obs)[KB_TERM_LEN] = NULL; size_t no = 0;
            if (kb_match_all(b->kb, "after_reply_observer", any, 1, &obs, &no) && no) {
                char (*all)[KB_TERM_LEN] = realloc(keepers, (nk + no) * sizeof *all);
                if (all) {
                    memcpy(all + nk, obs, no * sizeof *all);
                    keepers = all; nk += no;
                }
            }
            free(obs);
        }
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_SESSION);
        for (size_t i = 0; i < nk; i++) {
            const char *one[] = { "current_turn", keepers[i] };
            /* 26 settembre 2026 — quanto costa OGNI contabile, nel trace a
             * livello 2: il profilo diceva solo «turn_after_reply 6,7 s». */
            struct timespec t0, t1; clock_gettime(CLOCK_MONOTONIC, &t0);
            unsigned long v0 = kb_profile_visits(b->kb);
            int held = kb_query(b->kb, "turn_after_reply", one, 2);
            clock_gettime(CLOCK_MONOTONIC, &t1);
            double ms = (double)(t1.tv_sec - t0.tv_sec) * 1000.0 + (double)(t1.tv_nsec - t0.tv_nsec) / 1e6;
            if (held) p0_trace(b, "after_reply", "%s observed", keepers[i]);
            p0_trace_at(b, 2, "after_reply", "%s: %.1f ms, %lu visite ai fatti", keepers[i], ms,
                        kb_profile_visits(b->kb) - v0);
        }
        kb_set_origin(b->kb, prev);
        free(keepers);
    }
    /* 28 settembre 2026 — E UNA RISPOSTA PUO' AVERE UN SEGUITO. Il gemello in
     * coda di `turn_reply_qualifies`: la KB puo' voler aggiungere qualcosa dopo
     * cio' che ha risposto — una domanda che la risposta stessa ha fatto nascere
     * (la scoperta di un ponte fra predicati, kb/core/bridges.p0). Che cosa
     * aggiungere, quando e con quali parole e' `turn_reply_follows/2`; qui si
     * accoda soltanto. Solo al livello esterno: una frase riletta come turno
     * annidato non riceve domande. Viene DOPO i contabili: il seguito nasce da
     * cio' che il turno ha scritto, e il contabile che lo osserva lo conserva
     * una volta sola — la domanda legge la conservazione, non rifa' la ricerca. */
    if (b && b->kb && out && *out && b->respond_depth == 1 &&
        strcmp(b->last_module, "fallback") != 0) {
        const char *fq[2] = { "current_turn", NULL };
        char (*fs)[KB_TERM_LEN] = NULL; size_t nfs = 0;
        if (kb_match_all(b->kb, "turn_reply_follows", fq, 2, &fs, &nfs)) {
            char joined[4096];
            size_t jl = (size_t)snprintf(joined, sizeof joined, "%s", out);
            for (size_t k = 0; k < nfs && jl + 2 < sizeof joined; k++) {
                char fb[KB_TERM_LEN]; snprintf(fb, sizeof fb, "%s", fs[k]);
                const char *txt = kb_dequote(fb);
                if (!*txt || strstr(joined, txt)) continue;
                jl += (size_t)snprintf(joined + jl, sizeof joined - jl, " %s", txt);
            }
            if (strcmp(joined, out) != 0) put(joined, out, out_size);
        }
        free(fs);
    }
    /* L4 0-bis — il turno ACCADE in un mondo, e finisce li': fuori da un turno
     * (una domanda del banco, un salvataggio, il prossimo boot) si torna al
     * mondo di parrot0. I contabili qui sopra hanno gia' scritto nel mondo del
     * turno. */
    if (b && b->kb && b->respond_depth == 1) kb_set_context(b->kb, NULL);
    conv_log(b, input, out);
    return strlen(out);
}

/* ── gen386: IL VINCOLO POSTO PRIMA PLASMA LA RISPOSTA DOPO ─────────────────
 *
 * E' l'ultimo dei cinque sintomi di the-linguistic-glue.md, qualitativo dal
 * gen222: «risposte corrette ma fuori contesto». "keep it short" veniva
 * riconosciuto e CONFERMATO — «Got it: I will keep it short.» — e poi la
 * risposta successiva era lunga come prima. Il vincolo era registrato e mai
 * applicato: peggio che ignorarlo, perche' prometteva.
 *
 * Qui il vincolo attivo si legge dalla KB (`active_constraint/1`, fatto di
 * sessione: persiste, si interroga, si ritira parlando) e la FORMA che impone e'
 * conoscenza a due livelli — quale operazione (`constraint_shape/2`) e con quale
 * misura (`constraint_limit/3`). Il motore sa solo eseguire operazioni generali
 * su un testo: prendere la prima frase, tenere N parole. Un vincolo nuovo —
 * "una riga sola", "niente elenchi" — e' una manciata di fatti.
 *
 * Applicato in UN punto, dopo il dispatch, perche' brain_respond ha undici
 * uscite e un vincolo che vale solo per alcune non e' un vincolo. */
static void apply_active_constraint(Brain *b, char *out, size_t out_size) {
    if (!b || !b->kb || !out || !*out) return;

    char cons[4][KB_TERM_LEN];
    const char *cq[1] = { NULL };
    size_t nc = kb_match(b->kb, "active_constraint", cq, 1, cons, 4);
    for (size_t i = 0; i < nc; i++) {
        /* Un vincolo di FORMA non deve mutilare una risposta il cui contenuto e'
         * per sua natura un elenco richiesto: «che cosa ricordi di me?» chiede
         * tutto, e accorciarlo toglie proprio cio' che era stato domandato.
         * L'esenzione e' un fatto sulla FACOLTA' che ha risposto, non un caso
         * speciale nel codice: `constraint_exempt(Vincolo, Modulo)`. */
        if (b->last_module[0]) {
            const char *eq[2] = { cons[i], b->last_module };
            if (kb_query(b->kb, "constraint_exempt", eq, 2)) continue;
        }
        char shape[1][KB_TERM_LEN];
        const char *sq[2] = { cons[i], NULL };
        if (kb_match(b->kb, "constraint_shape", sq, 2, shape, 1) != 1) continue;
        char opbuf[KB_TERM_LEN];
        snprintf(opbuf, sizeof opbuf, "%s", shape[0]);
        const char *op = kb_dequote(opbuf);

        long limit = 0;
        {
            char lim[1][KB_TERM_LEN];
            const char *lq[3] = { cons[i], "words", NULL };
            if (kb_match(b->kb, "constraint_limit", lq, 3, lim, 1) == 1)
                limit = atol(lim[0]);
        }

        if (!strcmp(op, "first_sentence")) {
            /* La prima frase e' gia' una risposta completa: accorciare cosi'
             * non tronca un pensiero a meta', che e' il modo sbagliato di
             * obbedire a "sii breve". */
            for (size_t k = 0; out[k]; k++) {
                int stop = (out[k] == '.' && (out[k+1] == '\0' || out[k+1] == ' '));
                /* Il punto e virgola separa due risposte complete nelle
                 * descrizioni della KB ("X e' A; X e' B"): la prima e' gia'
                 * una risposta intera, ed e' un confine migliore di un taglio a
                 * numero di parole, che cade a meta' sintagma. */
                if (out[k] == ';') {
                    if (k && out[k-1] == '.') out[k] = '\0';   /* non raddoppiare il punto */
                    else { out[k] = '.'; out[k+1] = '\0'; }
                    break;
                }
                if (stop) { out[k+1] = '\0'; break; }
            }
        }
        if (limit > 0) {
            size_t words = 0;
            for (size_t k = 0; out[k]; k++) {
                if (out[k] == ' ') {
                    words++;
                    if ((long)words >= limit) {
                        /* si taglia a parola intera e si chiude la frase */
                        out[k] = '\0';
                        size_t l = strlen(out);
                        while (l && (out[l-1] == ',' || out[l-1] == ';')) out[--l] = '\0';
                        if (l && out[l-1] != '.' && l + 4 < out_size)
                            snprintf(out + l, out_size - l, " ...");
                        break;
                    }
                }
            }
        }
    }
}

static size_t brain_respond_dispatch(Brain *b, const char *input,
                                     char *out, size_t out_size);

/* gen396: project the ONE universal input into the KB.  input_segment already
 * owns the fixed byte mechanics; every boundary, role and cue it returns was
 * selected by live KB evidence.  This adapter merely reifies that result and
 * asks the KB whether the spans compose a complete response plan.  It knows no
 * conditional connector, natural-language predicate, register or branch form. */
static int turn_quote(const char *src, size_t start, size_t len,
                      char *out, size_t out_size) {
    if (!src || !out || out_size < 3) return 0;
    size_t end = start + len;
    while (start < end && isspace((unsigned char)src[start])) start++;
    while (end > start && isspace((unsigned char)src[end - 1])) end--;
    if (end - start + 3 > out_size) return 0;
    size_t o = 0;
    out[o++] = '"';
    for (size_t i = start; i < end; i++)
        out[o++] = src[i] == '"' ? '\'' : src[i];
    out[o++] = '"';
    out[o] = '\0';
    return 1;
}

/* gen396: the word-shaped tokens of ONE span, as facts.
 *
 * Word boundaries are byte mechanics, which is why they are here; WHICH token a
 * turn is about is not, which is why nothing here chooses one. The historical
 * state consumer kept only the last identifier of the question span and asked
 * the evaluator about that, so «what is total in the end» threw away the name it
 * had just been given. Publishing every candidate lets the KB decide by JOIN —
 * against what the trace actually binds — instead of by position.
 *
 * A run is any alphanumeric/underscore sequence, so `7` is published beside
 * `total`. The first cut only published identifier-shaped runs, which was the C
 * deciding a LEXICAL CLASS — and a declared obligation («expected 7») needs the
 * numeral that the filter dropped. Which words are names and which are values is
 * now a KB question, answered by the only operator that has to tell them apart:
 * a token an obligation can compare against is one arithmetic accepts.
 *
 * The token is stored QUOTED, like turn_span_surface. That is not cosmetic: a
 * bare atom makes the turn's own words look like KB terms, and the informed wall
 * — which names the first word it holds no facts about — then finds "facts"
 * about every word of the sentence it is failing on. Working memory records what
 * was SAID; only a rule may promote a surface to a term. */
#define TURN_MAX_TOKENS 24
static void turn_publish_tokens(Brain *b, const char *surface,
                                const InputSpan *span, const char *index,
                                const char *pred, size_t token_limit) {
    size_t start = span->start + (span->cue_len > span->len ? span->len
                                                            : span->cue_len);
    size_t end = span->start + span->len;
    /* gen419b — I SEPARATORI DICHIARATI TENGONO INSIEME IL TOKEN.
     *
     * gen399 aveva gia' scoperto la regola su un carattere: un punto FRA DUE
     * CIFRE appartiene al numero, altrimenti «3.14» si spezzava e «which is
     * greater» rispondeva «41». Lo stesso vale per i due punti di «14:30» e per
     * i trattini di «2024-02-28» — e la differenza e' che quei separatori sono
     * gia' dichiarati in KB dal transcoder (`transcode_shape/3`).
     *
     * Quindi la regola si generalizza senza cablare un secondo carattere: una
     * notazione nuova aggiunge una riga di KB e il tokenizzatore la segue. Se un
     * token non si tiene insieme, il transcoder non lo vede mai. */
    char seps[16]; size_t nsep = 0;
    {
        char shapes[16][KB_TERM_LEN];
        const char *nq[3] = { NULL, NULL, NULL };
        size_t ns = kb_match(b->kb, "transcode_shape", nq, 3, shapes, 16);
        for (size_t i = 0; i < ns && nsep + 1 < sizeof seps; i++) {
            const char *sq[3] = { shapes[i], NULL, NULL };
            char sv[1][KB_TERM_LEN];
            if (kb_match(b->kb, "transcode_shape", sq, 3, sv, 1) != 1) continue;
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", sv[0]);
            const char *sc = kb_dequote(sb);
            if (sc && *sc && !memchr(seps, sc[0], nsep)) seps[nsep++] = sc[0];
        }
    }
    char joiners[16]; size_t njoin = 0;
    {
        char jr[16][KB_TERM_LEN];
        const char *jq[1] = { NULL };
        size_t nj = kb_match(b->kb, "word_joiner", jq, 1, jr, 16);
        for (size_t i = 0; i < nj && njoin < sizeof joiners; i++) {
            const char *jc = jr[i];
            size_t jl = strlen(jc);
            if (jl >= 3 && jc[0] == '"' && jc[jl - 1] == '"') { jc++; jl -= 2; }
            if (jl == 1) joiners[njoin++] = jc[0];
        }
    }
    /* §28.8 — `number_sign/1` (code.c): un segno a inizio parola, davanti a
     * una cifra, appartiene al numero («-39»). */
    char signs[8]; size_t nsign = 0;
    {
        char sr[8][KB_TERM_LEN];
        const char *sq[1] = { NULL };
        size_t ns = kb_match(b->kb, "number_sign", sq, 1, sr, 8);
        for (size_t i = 0; i < ns && nsign < sizeof signs; i++) {
            const char *sc = sr[i];
            size_t sl = strlen(sc);
            if (sl >= 3 && sc[0] == '"' && sc[sl - 1] == '"') { sc++; sl -= 2; }
            if (sl == 1) signs[nsign++] = sc[0];
        }
        memcpy(p0_number_signs, signs, nsign);   /* per strip_edge_punct */
        p0_number_nsigns = nsign;
    }
    size_t k = 0;
    /* gen512 — UNA LETTERA ACCENTATA E' UNA LETTERA. I byte >= 0x80 sono
     * sempre parte di un carattere UTF-8, cioe' di una lettera come «é» o
     * «ó»: trattati da separatori, «muéstrame» e «código» arrivavano al frame
     * del turno come «mu», «strame», «c», «digo», e nessuna regola KB sui token
     * li poteva vedere (vale per l'italiano: «è», «perché», «città»). */
#define P0_WORDCH(c) (isalnum((unsigned char)(c)) || (c) == '_' || (unsigned char)(c) >= 0x80)
    for (size_t p = start; p < end && k < token_limit; ) {
        int signed_num = nsign && memchr(signs, surface[p], nsign) && p + 1 < end &&
                         isdigit((unsigned char)surface[p + 1]) &&
                         (p == start || !P0_WORDCH(surface[p - 1]));
        if (!P0_WORDCH(surface[p]) && !signed_num) { p++; continue; }
        size_t t = p;
        if (signed_num) p++;
        /* gen399: un punto FRA DUE CIFRE appartiene al numero. Spezzando «3.14»
         * in «3» e «14» la memoria di lavoro non registrava piu' cio' che il
         * turno aveva detto — e «which is greater, 3.14 or 3.41?» rispondeva
         * «41», che e' un pezzo di una parola. Il confine e' stretto apposta: il
         * punto di fine frase non ha una cifra dopo, quindi resta un confine. */
        /* stessa definizione di carattere di parola dell'inizio: con `isalnum`
         * qui «muéstrame» si fermava a «mu», la «é» apriva un token vuoto e il
         * ciclo, senza avanzare, riempiva il tetto di token vuoti — il resto del
         * turno («python») non veniva pubblicato affatto (gen512). */
        while (p < end && (P0_WORDCH(surface[p]) ||
                           ((surface[p] == '.' || memchr(seps, surface[p], nsep)) &&
                            p > t && p + 1 < end &&
                            isdigit((unsigned char)surface[p - 1]) &&
                            isdigit((unsigned char)surface[p + 1])) ||
                           /* RI-017: `word_joiner/1` fra due lettere (code.c) */
                           (njoin && memchr(joiners, surface[p], njoin) &&
                            p > t && p + 1 < end &&
                            isalpha((unsigned char)surface[p - 1]) &&
                            isalpha((unsigned char)surface[p + 1])))) p++;
        if (p == t) { p++; continue; }   /* un token vuoto non esiste: si avanza */
        char tok[KB_TERM_LEN];
        if (!turn_quote(surface, t, p - t, tok, sizeof tok)) continue;
        char pos[24];
        snprintf(pos, sizeof pos, "%zu", k++);
        const char *args[] = { "current_turn", index, pos, tok };
        kb_assert(b->kb, pred, args, 4);
    }
}


/* ── §6.5 — LEGGERE LA IR INVECE DI RISCANSIONARE LA STRINGA ───────────────
 *
 * 21 settembre 2026. Il piano conta le riscansioni come il collo della banda
 * 61-75: finche' ogni consumatore rilegge la stringa per conto proprio, non
 * c'e' un DOVE stabile su cui una lezione possa dire qualcosa. Misurate: 340,
 * di cui 182 DECIDONO qualcosa (confronto su token o classe lessicale) e 158
 * compongono o contano. Sono le 182 a dover migrare.
 *
 * ⛔ Non si migrano cambiando il confine di `split_words`: provato, e il piolo
 * r300 della prosa e' crollato da 45/62 a 6/62 mentre OGNI suite .p0t restava
 * verde. I consumatori dipendono dalla semantica a spazi bianchi, e vanno
 * spostati UNO ALLA VOLTA con il banco della prosa come cancello.
 *
 * Questo e' l'attrezzo che rende meccanico ogni passo: le parole del turno
 * COME LA IR LE VEDE, in ordine. Chi lo usa smette di avere un'opinione
 * propria su dove finisce una parola. */
size_t p0_turn_ir_words(Brain *b, char out[][KB_TERM_LEN], size_t max) {
    if (!b || !b->kb || !out || !max) return 0;
    size_t n = 0;
    for (size_t i = 1; i <= max; i++) {
        char idx[24]; snprintf(idx, sizeof idx, "%zu", i);
        const char *q[3] = { "current_turn", idx, NULL };
        char row[1][KB_TERM_LEN];
        if (kb_match(b->kb, "input_node_atom", q, 3, row, 1) != 1) break;
        char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", row[0]);
        snprintf(out[n++], KB_TERM_LEN, "%s", kb_dequote(rb));
        if (n >= max) break;
    }
    return n;
}
/* ── gen513 — UNA PAROLA NON E' UN TOKEN, ED E' UN NODO DELLA IR ───────────
 *
 * «how many words does the text have?» rispondeva 311 su un testo di 299
 * parole. Non era un errore di conto: il flusso di token spezza dove la
 * lingua non spezza — «0.1%» fa due token, «soil's» ne fa due — perche' quel
 * flusso serve a leggere, e per leggere e' giusto cosi'. Ma chi chiede quante
 * parole ci sono intende le parole, e una risposta precisa alla domanda
 * sbagliata resta una risposta sbagliata.
 *
 * Qui si pubblica il flusso delle PAROLE: le corse separate da cio' che la KB
 * dichiara separatore (`word_separator/1`, kb/core/grammar.p0). Il C non sa
 * che cosa separi una parola — lo chiede — e una lingua che separa altrimenti
 * si insegna senza ricompilare. Le posizioni sono consecutive da zero, cosi'
 * il conto si fa in KB senza ricorsione (text-structure.p0).
 *
 * ⚠ E le parole sono NODI DELLA IR — `node(word, word, root)` — non un
 * predicato tutto loro. La prima stesura pubblicava `text_surface_token/4`, e
 * F. l'ha chiamata per nome: una seconda struttura accanto a quella che c'e'
 * gia'. Un livello nuovo dell'IR e' un livello nuovo dell'IR: chi legge i nodi
 * di clausola legge con le stesse regole anche questi, e chi domani vorra' il
 * livello dei sintagmi non dovra' inventarsi un terzo posto dove metterlo. */
static size_t turn_publish_words(Brain *b, const char *surface,
                                 const char *scope, size_t id_base) {
    if (!b || !b->kb || !surface || !scope) return 0;
    char seps[32]; size_t nsep = 0;
    {
        char rows[16][KB_TERM_LEN];
        const char *q[1] = { NULL };
        size_t n = kb_match(b->kb, "word_separator", q, 1, rows, 16);
        for (size_t i = 0; i < n && nsep + 1 < sizeof seps; i++) {
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", rows[i]);
            const char *sc = kb_dequote(sb);
            for (const char *c = sc; *c && nsep + 1 < sizeof seps; c++)
                if (!memchr(seps, *c, nsep)) seps[nsep++] = *c;
        }
    }
    /* Lo spazio in tutte le sue forme resta meccanica: che un a capo separi due
     * parole non e' una tesi sulla lingua. Quali ALTRI caratteri separino si'. */
#define P0_WORDSEP(c) (isspace((unsigned char)(c)) || memchr(seps, (c), nsep))
    /* 20 settembre 2026 — DUE FLUSSI DI TOKEN NON POSSONO AVERE DUE REGOLE DI
     * CONFINE DIVERSE.
     *
     * `turn_publish_tokens` sa dal gen399 che «un punto FRA DUE CIFRE appartiene
     * al numero»; questo flusso non lo sapeva, e spezzava «2.7» in «2» e «7».
     * Effetto misurato sulla prosa: «US$2.7 trillion (a 2020 estimate)» arrivava
     * alla IR come «us», «2», «7», quindi nessuna regola poteva legare il valore
     * al suo anno, e la frase finiva catturata in superficie invece che letta.
     * Ogni statistica di una prosa enciclopedica passa di qui.
     *
     * Non e' vocabolario: e' lo stesso confine, detto una volta sola. Il C
     * continua a NON sapere quali caratteri separino — lo chiede alla KB
     * (`word_separator/1`) — e sa soltanto che una cifra a destra e una a
     * sinistra tengono insieme cio' che sta in mezzo. */
#define P0_DIGIT_GLUE(s, p, t, end) \
    ((p) > (t) && (p) + 1 < (end) && \
     isdigit((unsigned char)(s)[(p) - 1]) && isdigit((unsigned char)(s)[(p) + 1]))
    size_t k = 0;
    size_t slen = strlen(surface);
    for (size_t p = 0; p < slen; ) {
        while (p < slen && P0_WORDSEP(surface[p]) &&
               !P0_DIGIT_GLUE(surface, p, (size_t)0, slen)) p++;
        if (p >= slen) break;
        size_t t = p;
        while (p < slen && (!P0_WORDSEP(surface[p]) ||
                            P0_DIGIT_GLUE(surface, p, t, slen))) p++;
        char tok[KB_TERM_LEN];
        if (!turn_quote(surface, t, p - t, tok, sizeof tok))
            continue;
        char id[24], node[KB_TERM_LEN], range[KB_TERM_LEN];
        snprintf(id, sizeof id, "%zu", id_base + k++);
        snprintf(node, sizeof node, "node(word, word, root)");
        snprintf(range, sizeof range, "range(%zu, %zu)", t, p - t);
        const char *args[] = { scope, id, node, range };
        kb_assert(b->kb, "input_node", args, 4);
        const char *sf[] = { scope, id, tok };
        kb_assert(b->kb, "input_node_surface", sf, 3);
    }
#undef P0_DIGIT_GLUE
#undef P0_WORDSEP
    return k;
}

/* gen396: the state a span ENDS IN, as facts.
 *
 * The evaluator is fixed mechanics and stays fixed: it is asked what the trace
 * leaves bound, never which binding the turn wants. The KB decides that a span
 * role HAS a state model at all (`span_state_model/2`), so retracting one fact
 * turns the whole projection off at runtime — the C names no register, no
 * language and no question. */
#define TURN_MAX_BINDINGS 16
static void turn_publish_state(Brain *b, const char *surface,
                               const InputSpan *span, const char *index) {
    const char *model[] = { span->role, NULL };
    char kind[1][KB_TERM_LEN];
    if (!span->role[0] ||
        kb_match(b->kb, "span_state_model", model, 2, kind, 1) != 1) return;
    if (span->len >= 65536) return;
    char *trace = malloc(span->len + 1);
    if (!trace) return;
    memcpy(trace, surface + span->start, span->len);
    trace[span->len] = '\0';

    char names[TURN_MAX_BINDINGS][KB_TERM_LEN];
    long vals[TURN_MAX_BINDINGS];
    size_t nb = code_eval_state_bindings(trace, names, vals, TURN_MAX_BINDINGS);
    free(trace);
    for (size_t i = 0; i < nb; i++) {
        /* Quoted for the same reason the tokens are: a binding NAME observed in
         * a snippet is surface the turn carried, not a term the KB knows. */
        char name[KB_TERM_LEN], value[64];
        snprintf(name, sizeof name, "\"%s\"", names[i]);
        snprintf(value, sizeof value, "\"%ld\"", vals[i]);
        const char *args[] = { "current_turn", index, name, value };
        kb_assert(b->kb, "turn_span_binding", args, 4);
    }
}

/* gen393: WHICH KB-declared surfaces occur in this turn, as facts.
 *
 * The turn's own words are already published (turn_span_token); what was missing
 * is the other half of a frame — which surface the KB itself declares, and that
 * the turn contains. Finding a declared string inside a byte range is mechanics,
 * which is why it is here; WHICH strings are worth looking for is knowledge,
 * which is why the C reads them from `turn_cue_registry(Relation, Position)` and
 * knows no cue, language, relation or domain. A new registry is one fact.
 *
 * The frame is materialized for EVERY turn, before any first-match dispatch.
 * That is the gen393 gate: a faculty must be able to consume a frame instead of
 * recognizing the sentence again, and a frame that only some surfaces produce
 * would leave the others with a private path.
 *
 * The cue is stored QUOTED, for the same reason turn_span_token is. Published
 * bare, the turn's own words start looking like KB terms: the informed wall —
 * which names the first word it holds no facts about — found "capital" inside
 * this very fact and fell back to the generic wall on the sentence it was
 * failing. Working memory records what was SEEN; only a rule may promote a
 * surface to a term, and `turn_cue_form/3` is that rule. */
#define TURN_MAX_CUES 512
/* Pubblica le regole morte come fatti interrogabili. Vedi la chiamata. */
static void dead_rules_publish(Brain *b) {
    if (!b || !b->kb) return;
    static char heads[256][KB_TERM_LEN];
    static char missing[256][KB_TERM_LEN];
    size_t n = kb_dead_rules(b->kb, heads, missing, 256);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    for (size_t i = 0; i < n; i++) {
        const char *a[2] = { heads[i], missing[i] };
        kb_assert(b->kb, "dead_rule", a, 2);
        /* La vista unaria e' un FATTO, non una regola. `findall` su un predicato
         * derivato non raccoglieva niente e la risposta spariva in silenzio —
         * la stessa famiglia del bug di cattura del gen382o. Un elenco che
         * qualcuno dovra' scorrere e' meglio che sia materializzato. */
        const char *u[1] = { heads[i] };
        kb_assert(b->kb, "inert_rule", u, 1);
    }
    /* Il CONTO lo pubblica il motore, che ce l'ha gia'. Farlo contare alla KB
     * con `count_list` su un elenco di centinaia di elementi significa una
     * ricorsione profonda quanto l'elenco, e il turno non tornava affatto. */
    {
        char num[32];
        snprintf(num, sizeof num, "%zu", n);
        const char *c[1] = { num };
        kb_assert(b->kb, "inert_rule_count", c, 1);
    }
    kb_set_origin(b->kb, KB_SESSION);
}

/* La richiesta di ripararsi e' una cue come tutte le altre: sta nella KB. */
/* ── LA RIPARAZIONE DI SUPERFICIE, FATTA DA PARROT0 SU SE STESSO ───────────
 *
 * F., 2026-09-03: «voglio che LUI autorilevi la lacuna e la corregga» — non uno
 * strumento offline che la trova per lui, perche' uno strumento offline lo
 * esegue qualcun altro e non e' crescita.
 *
 * `docs/plans/universal-comprehension.md` §10 dice come si riconosce la specie
 * di una lacuna: **si prova la frase minimamente diversa, e la distanza fra cio'
 * che funziona e cio' che non funziona E' il tipo di lacuna**. Un carattere =
 * variante di superficie. Quel test lo puo' eseguire parrot0 stesso, su un muro,
 * perche' sa canonicalizzare e sa ri-dispacciare.
 *
 * Qui lo esegue: su un turno che nessuno ha capito, cerca una superficie
 * DICHIARATA di cui il turno contenga la forma spogliata degli accenti, la
 * ripristina, e riprova. Se un modulo vero risponde, la lacuna era di specie 1 —
 * e allora la riparazione viene SCRITTA (`surface_variant/2`), cosi' il turno
 * dopo e' un colpo diretto invece di una seconda riparazione.
 *
 * ⚠ Perche' e' dinamico e non un elenco: le superfici da cui parte sono quelle
 * che la KB ha ADESSO. Una locuzione accentata insegnata oggi e' riparabile
 * oggi, e nessuno deve enumerare niente.
 *
 * ⚠ Perche' non travolge nulla: corre SOLO dopo che ogni modulo ha declinato, e
 * rivendica solo se la forma riparata ottiene una risposta vera. Un turno che
 * gia' funziona non la incontra mai — e' la stessa disciplina di `coref_resolve`.
 *
 * Quali relazioni portino superfici e' conoscenza (`surface_bearing_relation/1`):
 * una relazione nuova entra con una riga di KB, non con un ramo qui. */
/* ⚠ LE LETTERE EQUIVALENTI SONO CONOSCENZA, non una tabella qui.
 *
 * La prima versione di questa funzione portava dentro di se' à→a, è→e, ì→i… —
 * cioe' l'alfabeto di UNA lingua cablato nel motore. F. l'ha chiesto prima che
 * costasse: «fammi capire come lo vuoi fare, deve essere KB-first». Con la
 * tabella in C, aggiungere lo spagnolo (ñ), il portoghese (ã, ç) o il tedesco
 * (ä, ö, ü) costava una ricompilazione — ed e' esattamente il mantra #2.
 *
 * `equivalent_letter(Segno, Base)` sta in KB. Il motore qui non conosce nessun
 * alfabeto: sostituisce coppie che gli vengono date. */
static void p0_strip_accents(Brain *b, const char *in, char *out, size_t outsz) {
    if (!b || !b->kb || !in || !out || outsz == 0) { if (out && outsz) out[0] = '\0'; return; }
    char (*signs)[KB_TERM_LEN] = NULL;
    size_t nsigns = 0;
    const char *q[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, "equivalent_letter", q, 2, &signs, &nsigns)) {
        snprintf(out, outsz, "%s", in);
        free(signs);
        return;
    }
    size_t o = 0;
    for (const char *p = in; *p && o + 1 < outsz; ) {
        int hit = 0;
        for (size_t k = 0; k < nsigns && !hit; k++) {
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", signs[k]);
            const char *sign = kb_dequote(sb);
            size_t l = strlen(sign);
            if (!l || strncmp(p, sign, l) != 0) continue;
            const char *bq[2] = { signs[k], NULL };
            char base[1][KB_TERM_LEN];
            if (kb_match(b->kb, "equivalent_letter", bq, 2, base, 1) != 1) continue;
            char bb[KB_TERM_LEN]; snprintf(bb, sizeof bb, "%s", base[0]);
            const char *rep = kb_dequote(bb);
            size_t rl = strlen(rep);
            if (o + rl + 1 >= outsz) { hit = 1; break; }
            memcpy(out + o, rep, rl); o += rl; p += l; hit = 1;
        }
        if (!hit) out[o++] = *p++;
    }
    out[o] = '\0';
    free(signs);
}

/* Una AZIONE di compensazione, non un sottosistema. Vedi `p0_compensate`. */
static int action_repair_surface(Brain *b, const char *canon, const char *input,
                                 char *out, size_t out_size) {
    if (!b || !b->kb || !input || !*input) return 0;
    /* ⚠ Si cerca nel turno GREZZO, non nella forma canonica: le superfici
     * dichiarate sono nella lingua di chi parla, mentre la canonicalizzazione ha
     * gia' tradotto («cosa» -> «what»), quindi nella forma canonica la
     * superficie italiana non c'e' piu'. Cercarla li' era cercarla dove non
     * poteva essere. */
    char lowered[512];
    { size_t li = 0;
      for (const char *p = input; *p && li + 1 < sizeof lowered; p++)
          lowered[li++] = (char)tolower((unsigned char)*p);
      lowered[li] = '\0'; }
    canon = lowered;
    (void)0;
    char (*rels)[KB_TERM_LEN] = NULL;
    size_t nr = 0;
    const char *rq[1] = { NULL };
    if (!kb_match_all(b->kb, "surface_bearing_relation", rq, 1, &rels, &nr) || nr == 0) {
        free(rels);
        return 0;
    }
    char repaired[512] = "";
    char bare_hit[KB_TERM_LEN] = "", full_hit[KB_TERM_LEN] = "";
    for (size_t i = 0; i < nr && !repaired[0]; i++) {
        char (*surfaces)[KB_TERM_LEN] = NULL;
        size_t ns = 0;
        const char *sq[2] = { NULL, NULL };
        /* la superficie sta in seconda posizione per le relazioni binarie e in
         * prima per le unarie: si prova la forma piu' comune e si ripiega. */
        if (!kb_match_all(b->kb, rels[i], sq, 2, &surfaces, &ns) || ns == 0) {
            free(surfaces); surfaces = NULL; ns = 0;
            const char *uq[1] = { NULL };
            if (!kb_match_all(b->kb, rels[i], uq, 1, &surfaces, &ns)) { free(surfaces); continue; }
        }
        for (size_t j = 0; j < ns && !repaired[0]; j++) {
            char sb[KB_TERM_LEN];
            snprintf(sb, sizeof sb, "%s", surfaces[j]);
            const char *full = kb_dequote(sb);
            if (!*full) continue;
            char bare[KB_TERM_LEN];
            p0_strip_accents(b, full, bare, sizeof bare);
            if (strcmp(bare, full) == 0) continue;      /* nessun accento: niente da riparare */
            const char *at = strstr(canon, bare);
            if (!at) continue;
            size_t pre = (size_t)(at - canon);
            if (pre + strlen(full) + strlen(at + strlen(bare)) + 1 >= sizeof repaired)
                continue;
            memcpy(repaired, canon, pre);
            repaired[pre] = '\0';
            snprintf(repaired + pre, sizeof repaired - pre, "%s%s",
                     full, at + strlen(bare));
            snprintf(bare_hit, sizeof bare_hit, "%s", bare);
            snprintf(full_hit, sizeof full_hit, "%s", full);
        }
        free(surfaces);
    }
    free(rels);
    if (!repaired[0] || strcmp(repaired, canon) == 0) return 0;

    char probe[900] = "";
    if (!brain_respond(b, repaired, probe, sizeof probe) || !probe[0]) return 0;
    {   /* «e' ancora un muro?» lo dice la KB (`wall_marker/1`), che e' gia' il
         * modo in cui parrot0 riconosce le proprie rese: inventarne un secondo
         * creerebbe due idee di muro destinate a divergere. */
        char low[900]; size_t li = 0;
        for (const char *p = probe; *p && li + 1 < sizeof low; p++)
            low[li++] = (char)tolower((unsigned char)*p);
        low[li] = '\0';
        char marks[32][KB_TERM_LEN];
        const char *mq[1] = { NULL };
        size_t nm = kb_match(b->kb, "wall_marker", mq, 1, marks, 32);
        for (size_t i = 0; i < nm; i++) {
            char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", marks[i]);
            const char *m = kb_dequote(mb);
            if (*m && strstr(low, m)) return 0;    /* riparata e ancora muro */
        }
    }

    /* La riparazione si IMPARA: il turno dopo dev'essere un colpo diretto, non
     * una seconda riparazione. Una capacita' che si riconquista ogni volta non
     * e' stata acquisita. */
    {
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_SESSION);
        char qb[KB_TERM_LEN], qf[KB_TERM_LEN];
        snprintf(qb, sizeof qb, "\"%s\"", bare_hit);
        snprintf(qf, sizeof qf, "\"%s\"", full_hit);
        const char *va[2] = { qb, qf };
        if (!kb_query(b->kb, "surface_variant", va, 2))
            kb_assert(b->kb, "surface_variant", va, 2);
        kb_set_origin(b->kb, prev);
    }
    put(probe, out, out_size);
    (void)input;
    return 1;
}

/* ── L'ESECUTORE DEI PIANI DI COMPENSAZIONE ────────────────────────────────
 *
 * `docs/plans/autocrescita-v3.md` descrive il ciclo per intero:
 *
 *     turno -> arresto TIPIZZATO -> piano di compensazione -> azione mirata
 *           -> REPLAY dello stesso turno -> attribuzione causale
 *           -> promozione minima oppure rollback
 *
 * e pone il vincolo che conta: «l'autocorrezione non deve essere un sottosistema
 * speciale, deve essere un caso riflessivo della pianificazione ordinaria».
 *
 * ⛔ Lo strato dichiarativo esiste da gen442 ed e' completo — `turn_arrest`,
 * `compensation_obligation`, `compensation_step`, `compensation_plan`,
 * `compensation_stop`, tutto in `kb/core/arrests.p0`. Ma sopra
 * `turn_compensation_obligation` c'e' scritto, dal giorno in cui e' nato:
 *
 *     «Primo consumer per gen442: OGGI NON ESEGUE UNA COMPENSAZIONE.»
 *
 * Nessuno eseguiva il piano. Ecco perche' ogni riparazione finora e' nata come
 * ramo speciale in C invece che come passo di un piano: il rappresentare c'era,
 * l'eseguire no, e il ciclo non si chiudeva mai.
 *
 * Questo e' l'esecutore, e resta minimo di proposito. Non sceglie: chiede alla
 * KB quali azioni compensano la specie di arresto in corso (`compensates/2`), le
 * prova nell'ordine dichiarato, e si ferma alla prima che fa RIPARTIRE il turno.
 * Il motore possiede soltanto le PRIMITIVE — come `chars/2` o `apply/2` — mentre
 * quali esistano, per quale arresto e in quale ordine e' interamente conoscenza.
 *
 * Un'azione nuova che riusi una primitiva esistente e' una riga di KB. */
static int p0_compensate(Brain *b, const char *canon, const char *input,
                         char *out, size_t out_size) {
    if (!b || !b->kb || !canon) return 0;
    char (*actions)[KB_TERM_LEN] = NULL;
    size_t na = 0;
    const char *aq[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, "compensates", aq, 2, &actions, &na) || na == 0) {
        free(actions);
        return 0;
    }
    int done = 0;
    for (size_t i = 0; i < na && !done; i++) {
        char ab[KB_TERM_LEN];
        snprintf(ab, sizeof ab, "%s", actions[i]);
        const char *action = kb_dequote(ab);
        /* Le PRIMITIVE del motore. Quali azioni esistano lo dice la KB; come si
         * eseguono lo sa il motore, come per ogni builtin. Una primitiva nuova
         * si aggiunge qui una volta e poi vive di conoscenza. */
        if (strcmp(action, "repair_surface") == 0)
            done = action_repair_surface(b, canon, input, out, out_size);
    }
    free(actions);
    return done;
}

static int repair_requested(Brain *b, const char *canon, const char *input) {
    if (!b || !b->kb) return 0;
    char cues[12][KB_TERM_LEN];
    const char *q[1] = { NULL };
    size_t n = kb_match(b->kb, "self_repair_cue", q, 1, cues, 12);
    for (size_t i = 0; i < n; i++) {
        const char *needle = kb_dequote(cues[i]);
        if (*needle && (cue(canon, needle) || (input && cue(input, needle))))
            return 1;
    }
    return 0;
}

/* ── gen410: PROPONI E PROVA — il ciclo che chiude una lacuna da solo ──────
 *
 * Barriera C del piano (question-emergence.md), e i pezzi c'erano tutti da
 * prima: `KB_HYPOTHETICAL` per asserire senza impegno, `kb_retract_origin` per
 * ritirare, il registro delle lacune del gen404 per sapere COSA riprovare,
 * l'ancora del gen406 per sapere dove si e' fermato, e le forme-ponte del
 * gen409 per sapere che cosa proporre. Mancava solo che qualcuno li mettesse in
 * fila.
 *
 * Il ciclo, per ogni lacuna aperta:
 *
 *   1. genera i CANDIDATI — i prefissi del turno, da due a cinque parole, piu'
 *      il turno intero. Non e' una scelta furba: una cue e' quasi sempre
 *      l'apertura di cio' che si dice, e le aperture di un turno sono poche;
 *   2. per ogni forma-ponte dichiarata, ASSERISCE il candidato in ipotetico;
 *   3. RIPONE il turno che murava;
 *   4. se ora risponde, `turn_done` ritira la lacuna da solo (gen404) — quindi
 *      la verifica non e' un giudizio di nessuno: si guarda se il fatto e'
 *      sparito. Il candidato viene promosso a indotto e si passa alla lacuna
 *      successiva;
 *   5. altrimenti si ritira e non e' mai esistito.
 *
 * Il caso che l'ha fatto nascere e' una conversazione vera di F.: «siamo in
 * spiaggia» funzionava e «siamo al mare» no, per una cue che manca. E la stessa
 * riga chiude «dove hai fallito» — la superficie con cui parrot0 racconta le
 * proprie lacune, che era un frasario come tutti gli altri.
 *
 * Il costo e' un turno per tentativo, quindi questo NON gira dentro una
 * conversazione ordinaria: si chiede, oppure lo innesca il sogno. */
#define REPAIR_MAX_TRIES 240

static size_t repair_candidates(const char *turn, char out[][KB_TERM_LEN],
                                size_t max) {
    char buf[KB_TERM_LEN];
    snprintf(buf, sizeof buf, "%s", turn);
    char *w[32];
    size_t nw = split_words(buf, w, 32);
    size_t n = 0;
    for (size_t k = 2; k <= 5 && k <= nw && n < max; k++) {
        size_t o = 0;
        out[n][0] = '\0';
        for (size_t i = 0; i < k; i++)
            o += (size_t)snprintf(out[n] + o, KB_TERM_LEN - o, "%s%s",
                                  i ? " " : "", strip_edge_punct(w[i]));
        if (out[n][0]) n++;
    }
    if (n < max && nw > 5) snprintf(out[n++], KB_TERM_LEN, "%s", turn);
    return n;
}

/* I valori del SECONDO argomento che un registro usa gia'. Un ponte a due
 * argomenti («questa cue significa quell'operazione») non si inventa: si prova
 * a comportarsi come una cue che quel registro ha gia'. */
static size_t repair_second_args(Brain *b, const char *reg,
                                 char out[][KB_TERM_LEN], size_t max) {
    char firsts[24][KB_TERM_LEN];
    const char *q[2] = { NULL, NULL };
    size_t nf = kb_match(b->kb, reg, q, 2, firsts, 24);
    size_t n = 0;
    for (size_t i = 0; i < nf && n < max; i++) {
        char val[1][KB_TERM_LEN];
        const char *vq[2] = { firsts[i], NULL };
        if (kb_match(b->kb, reg, vq, 2, val, 1) < 1) continue;
        int dup = 0;
        for (size_t j = 0; j < n; j++) if (!strcmp(out[j], val[0])) dup = 1;
        if (!dup) snprintf(out[n++], KB_TERM_LEN, "%s", val[0]);
    }
    return n;
}

/* gen410 — UN NUOVO MEMBRO DI UNA CLASSE DEVE ASSOMIGLIARE ALLA CLASSE.
 *
 * La verifica «ora il turno risponde» e' necessaria e NON basta, e il caso che
 * l'ha dimostrato e' istruttivo: proponendo `setting_cue("dove hai")` la domanda
 * «dove hai fallito» improvvisamente rispondeva — «Ci siamo, siamo in fallito»
 * — cioe' veniva letta come la dichiarazione di un luogo. Il ponte passava la
 * prova e diceva una sciocchezza. E' la falsificazione scritta nel piano: una
 * proposta che chiude il muro rispondendo a caso e' peggio del muro.
 *
 * Il criterio in piu' e' quello che questo progetto usa dappertutto: una cue
 * nuova e' un nuovo MEMBRO di una classe, e un membro assomiglia alla classe.
 * «siamo al» sta con «siamo a» e «siamo in»; «dove hai» sta con «dove ti sei
 * fermato», non con le dichiarazioni di luogo. Condividere la prima parola con
 * una cue che il registro ha gia' e' grezzo, falsificabile e discrimina
 * esattamente questi due casi. */
static int repair_fits_class(Brain *b, const char *reg, const char *cand) {
    char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cand);
    char *cw[8];
    if (split_words(cb, cw, 8) == 0) return 0;
    const char *head = strip_edge_punct(cw[0]);
    if (!*head) return 0;
    char rows[64][KB_TERM_LEN];
    const char *q1[1] = { NULL };
    size_t n = kb_match(b->kb, reg, q1, 1, rows, 64);
    if (n == 0) {
        const char *q2[2] = { NULL, NULL };
        n = kb_match(b->kb, reg, q2, 2, rows, 64);
    }
    for (size_t i = 0; i < n; i++) {
        char eb[KB_TERM_LEN];
        snprintf(eb, sizeof eb, "%s", kb_dequote(rows[i]));
        char *ew[8];
        if (split_words(eb, ew, 8) == 0) continue;
        if (!strcmp(strip_edge_punct(ew[0]), head)) return 1;
    }
    return 0;
}

/* gen417b — «SE RISPONDE E NIENT'ALTRO REGREDISCE».
 *
 * La seconda meta' del criterio di gen410, mai implementata. Da sola, la prima
 * — «il turno adesso risponde» — non distingue una riparazione da un
 * dirottamento, e accendere l'autocorrezione faceva ricomparire il difetto da
 * una famiglia di cue dopo l'altra: gap_report_cue, poi gap_stop_cue, poi
 * bridge_ask_cue. Sedici famiglie: dichiararle una per una sarebbe chiudere casi
 * a mano.
 *
 * Il vincolo giusto non guarda la famiglia del ponte, guarda l'EFFETTO: si
 * ripongono i turni recenti che gia' rispondevano, e se una risposta cambia il
 * ponte si ritira. Il materiale c'e' — parrot0 tiene il log della conversazione
 * come conoscenza (`utterance/3`) — e questa e' la prima volta che gli serve per
 * decidere invece che per raccontare.
 *
 * I turni si FOTOGRAFANO prima di riporli: `brain_respond` fa crescere il log, e
 * iterare su una lista che si allunga mentre la si legge non finirebbe mai. */
#define REPAIR_CANARIES 4
static int repair_breaks_past(Brain *b, const char *under_repair) {
    if (!b || !b->kb) return 0;
    char turns[REPAIR_CANARIES][KB_TERM_LEN];
    char befores[REPAIR_CANARIES][KB_TERM_LEN];
    size_t nc = 0;
    for (long n = b->utter_seq; n > 1 && nc < REPAIR_CANARIES; n--) {
        char ns[24]; snprintf(ns, sizeof ns, "%ld", n - 1);
        const char *uq[3] = { ns, "user", NULL };
        char txt[1][KB_TERM_LEN];
        if (kb_match(b->kb, "utterance", uq, 3, txt, 1) != 1) continue;
        char rs[24]; snprintf(rs, sizeof rs, "%ld", n);
        const char *rq[3] = { rs, "self", NULL };
        char rep[1][KB_TERM_LEN];
        if (kb_match(b->kb, "utterance", rq, 3, rep, 1) != 1) continue;
        char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", txt[0]);
        char rb[KB_TERM_LEN]; snprintf(rb, sizeof rb, "%s", rep[0]);
        const char *tt = kb_dequote(tb);
        /* IL TURNO IN RIPARAZIONE NON E' CANARINO DI SE STESSO. Compare nel log
         * con il suo muro, e riposto adesso risponde — che e' lo scopo. Contarlo
         * come regressione faceva rifiutare ogni riparazione buona (misurato:
         * self_repair.p0t, sei assert rossi). */
        if (under_repair && !strcmp(tt, under_repair)) continue;
        snprintf(turns[nc], KB_TERM_LEN, "%s", tt);
        snprintf(befores[nc], KB_TERM_LEN, "%s", kb_dequote(rb));
        nc++;
    }
    for (size_t i = 0; i < nc; i++) {
        char now[900]; now[0] = '\0';
        unsigned long fb = b->fallbacks;
        brain_respond(b, turns[i], now, sizeof now);
        /* SOLO I TURNI CHE GIA' RISPONDEVANO fanno da canarino. Un turno che era
         * gia' un muro non ha niente da preservare — e per giunta il ripiego
         * varia apposta la frase per non ripetersi, quindi confrontarlo con se
         * stesso darebbe sempre «regredito» e nessuna riparazione passerebbe
         * mai (misurato: self_repair.p0t, sei assert rossi). */
        if (b->fallbacks != fb) continue;
        /* il log normalizza virgolette e a capo: si confronta sulla stessa forma */
        for (char *c = now; *c; c++) {
            if (*c == '"') *c = '\'';
            else if (*c == '\n' || *c == '\r' || *c == '\t') *c = ' ';
        }
        if (strncmp(now, befores[i], strlen(befores[i])) != 0) return 1;
    }
    return 0;
}

static int repair_try(Brain *b, const char *gapq, const char *turn,
                      const char *reg, const char *const *args, size_t argc) {
    kb_set_origin(b->kb, KB_HYPOTHETICAL);
    int ok = kb_assert(b->kb, reg, args, argc);
    kb_set_origin(b->kb, KB_SESSION);
    if (!ok) return 0;
    char reply[2048];
    brain_respond(b, turn, reply, sizeof reply);
    const char *ga[1] = { gapq };
    if (!kb_query(b->kb, "machinery_gap", ga, 1)) {
        /* gen417b: ha risposto — ma la meta' del criterio che conta di piu' e'
         * l'altra. Se una risposta che gia' funzionava e' cambiata, questo non
         * e' un ponte: e' un dirottamento, e va ritirato come se non fosse mai
         * esistito. */
        if (repair_breaks_past(b, turn)) {
            kb_retract(b->kb, reg, args, argc);
            return 0;
        }
        /* Ha risposto e non ha rotto niente: il candidato smette di essere
         * un'ipotesi. */
        kb_retract(b->kb, reg, args, argc);
        kb_set_origin(b->kb, KB_INDUCED);
        kb_assert(b->kb, reg, args, argc);
        /* Il marcatore che distingue il lavoro del ciclo dal resto
         * dell'induzione: i fatti estratti dalla prosa sono conoscenza sul
         * mondo e vanno altrove, questi sono macchineria che parrot0 si e'
         * insegnato. */
        const char *lb[2] = { reg, args[0] };
        kb_assert(b->kb, "learned_bridge", lb, 2);
        kb_set_origin(b->kb, KB_SESSION);
        return 1;
    }
    kb_retract(b->kb, reg, args, argc);
    return 0;
}

/* `only` non NULL = ripara SOLO quella lacuna (gen413).
 *
 * Serve all'autocorrezione sul muro, che avviene dentro il turno: riparare li'
 * tutte le lacune aperte fa diafonia — il turno che ha murato riceve la risposta
 * di un'altra frase, murata dieci turni prima. Misurato su arith.p0t, dove «tell
 * me about c» tornava indietro con il ponte di un'altra lacuna addosso. */
static int self_repair_target(Brain *b, const char *only, char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    char gaps[16][KB_TERM_LEN];
    const char *gq[1] = { NULL };
    size_t ng = kb_match(b->kb, "machinery_gap", gq, 1, gaps, 16);
    if (!ng) return 0;

    char regs[24][KB_TERM_LEN];
    const char *bq[2] = { "cue", NULL };
    size_t nr = kb_match(b->kb, "bridge_shape", bq, 2, regs, 24);

    size_t tries = 0, fixed = 0, o = 0;
    if (out_size) out[0] = '\0';
    for (size_t g = 0; g < ng && tries < REPAIR_MAX_TRIES; g++) {
        char gapq[KB_TERM_LEN];
        snprintf(gapq, sizeof gapq, "%s", gaps[g]);
        if (only) {                       /* una sola lacuna: quella del turno */
            char bare[KB_TERM_LEN];
            snprintf(bare, sizeof bare, "%s", gapq);
            if (strcmp(kb_dequote(bare), only) != 0) continue;
        }
        /* gen418 — IL RIMEDIO SI SCEGLIE PER FORMA DI LACUNA.
         *
         * Finora il ciclo provava le cue su qualunque lacuna, anche dove non
         * possono funzionare per costruzione: una forma incompleta (gen416) non
         * si ripara insegnando una cue — le manca uno SLOT, non un aggancio.
         * Provarci comunque brucia i tentativi e, peggio, puo' far passare per
         * caso un ponte che non c'entra.
         *
         * Quale rimedio per quale forma e' un fatto (`remedy_for/2`): oggi mappa
         * la sola `reachability` sulle cue, che e' la verita' di adesso, e una
         * forma nuova con il suo rimedio costa una riga. Una lacuna la cui forma
         * non ha rimedio dichiarato viene SALTATA — e saltarla dicendolo e'
         * meglio che ripararla a caso. */
        {
            const char *kq[2] = { gapq, NULL };
            char kind[1][KB_TERM_LEN];
            if (kb_match(b->kb, "gap_kind", kq, 2, kind, 1) == 1) {
                char kb2[KB_TERM_LEN];
                snprintf(kb2, sizeof kb2, "%s", kind[0]);
                const char *rq2[2] = { kb_dequote(kb2), "cue" };
                if (!kb_query(b->kb, "remedy_for", rq2, 2)) continue;
            }
        }
        /* Il turno da riporre e' quello VERO, non la sua canonicalizzazione:
         * una riparazione verificata contro una traduzione non e' una
         * riparazione. La lacuna e' indicizzata sul canon — due modi di dire la
         * stessa cosa sono la stessa lacuna — e `gap_source` conserva come e'
         * stata detta davvero. */
        char turn[KB_TERM_LEN];
        {
            const char *sq[2] = { gapq, NULL };
            char src[1][KB_TERM_LEN];
            if (kb_match(b->kb, "gap_source", sq, 2, src, 1) > 0)
                snprintf(turn, sizeof turn, "%s", kb_dequote(src[0]));
            else
                snprintf(turn, sizeof turn, "%s", kb_dequote(gapq));
        }
        char cand[8][KB_TERM_LEN];
        size_t nc = repair_candidates(turn, cand, 8);
        int done = 0;
        for (size_t r = 0; r < nr && !done && tries < REPAIR_MAX_TRIES; r++) {
            char reg[KB_TERM_LEN];
            snprintf(reg, sizeof reg, "%s", kb_dequote(regs[r]));
            /* l'arita' non e' dichiarata: si guarda quella che il registro usa */
            char probe[1][KB_TERM_LEN];
            const char *p1[1] = { NULL };
            int unary = kb_match(b->kb, reg, p1, 1, probe, 1) > 0;
            char vals[8][KB_TERM_LEN];
            size_t nv = unary ? 0 : repair_second_args(b, reg, vals, 8);
            for (size_t c = 0; c < nc && !done && tries < REPAIR_MAX_TRIES; c++) {
                char quoted[KB_TERM_LEN];
                snprintf(quoted, sizeof quoted, "\"%s\"", cand[c]);
                if (!repair_fits_class(b, reg, cand[c])) continue;
                /* gen417c — UN PONTE CHE COPRE TUTTO IL TURNO NON E' UN PONTE.
                 *
                 * `setting_cue("ci sistemiamo al")` e' un pezzo del turno: copre
                 * anche «ci sistemiamo al bivacco», che nessuno ha mai detto.
                 * `bridge_ask_cue("what is gold")` e' il turno INTERO: non
                 * generalizza niente, timbra quella frase dentro un registro e
                 * la fa rispondere da un modulo che non c'entra.
                 *
                 * E' il criterio di falsificazione che il piano si e' dato —
                 * «una per superficie invece che una per classe» — applicato al
                 * candidato invece che al risultato: non si aspetta di scoprire
                 * che il ciclo ha compilato un frasario, gli si impedisce di
                 * cominciare. Vale per tutte e sedici le famiglie di cue senza
                 * nominarne nessuna, che e' la differenza fra un vincolo e
                 * sedici casi chiusi a mano. */
                {
                    size_t lc = strlen(cand[c]), lt = strlen(turn);
                    if (lc >= lt) continue;
                }
                /* gen417 — LA PERTINENZA, come requisito di registro.
                 *
                 * La verifica di gen410 chiede «il turno adesso risponde?», e
                 * quella domanda da sola non distingue una riparazione da un
                 * DIROTTAMENTO. Misurato: davanti a un muro, il ciclo proponeva
                 * `gap_report_cue("what is gold")` — il turno «rispondeva», con
                 * «Nothing walled on me yet», che e' la risposta di un'altra
                 * domanda. Una risposta falsa data con sicurezza e' peggio del
                 * muro che sostituisce (MANTRA #7), ed e' per questo che
                 * l'autocorrezione sul muro e' rimasta spenta.
                 *
                 * Il criterio: certe famiglie di ponte hanno un REGISTRO, e
                 * possono essere proposte solo per turni di quel registro. Un
                 * cue di auto-resoconto non si insegna su una domanda sul mondo.
                 * Quale famiglia richieda quale registro e' un fatto
                 * (`bridge_needs_register/2`), e il registro del turno lo
                 * riconosce lo stesso meccanismo di gen415. */
                {
                    const char *nq[2] = { reg, NULL };
                    char need[1][KB_TERM_LEN];
                    if (kb_match(b->kb, "bridge_needs_register", nq, 2, need, 1) == 1) {
                        char nb2[KB_TERM_LEN];
                        snprintf(nb2, sizeof nb2, "%s", need[0]);
                        const char *want = kb_dequote(nb2);
                        char tb[400]; snprintf(tb, sizeof tb, "%s", turn);
                        char *tw[64];
                        size_t tn = split_words(tb, tw, 64);
                        char got[KB_TERM_LEN];
                        if (!register_of_turn(b, tw, tn, got, sizeof got) ||
                            strcmp(got, want) != 0)
                            continue;      /* fuori registro: non e' pertinente */
                    }
                }
                if (unary) {
                    const char *a[1] = { quoted };
                    tries++;
                    if (repair_try(b, gapq, turn, reg, a, 1)) {
                        done = 1;
                        o += (size_t)snprintf(out + o, out_size - o,
                                              "%s%s(\"%s\")", fixed ? ", " : "",
                                              reg, cand[c]);
                        fixed++;
                    }
                } else {
                    for (size_t v = 0; v < nv && !done &&
                                       tries < REPAIR_MAX_TRIES; v++) {
                        const char *a[2] = { quoted, vals[v] };
                        tries++;
                        if (repair_try(b, gapq, turn, reg, a, 2)) {
                            done = 1;
                            o += (size_t)snprintf(out + o, out_size - o,
                                                  "%s%s(\"%s\", %s)",
                                                  fixed ? ", " : "", reg,
                                                  cand[c], vals[v]);
                            fixed++;
                        }
                    }
                }
            }
        }
    }
    return (int)fixed;
}

/* Il ciclo come atto invocabile: vedi brain.h. Marca la propria durata con
 * `repairing/1`, cosi' che un ponte trovato PROPONENDO si distingua nel
 * registro da uno trovato leggendo o portato da qualcun altro — sono tre eventi
 * diversi, e solo il primo dice che il processo cammina da solo. */
/* gen411 — IL REGISTRO DELLE LACUNE SOPRAVVIVE AL PROCESSO.
 *
 * Un processo autonomo che riparte da zero a ogni avvio non ha nessuna agenda
 * su cui lavorare: e' il blocco vero fra «il ciclo funziona se glielo chiedi» e
 * «il ciclo gira da solo». Le lacune vanno in un file PROPRIO e non nell'albero
 * curato — `/save` instrada nella KB curata, ed e' giusto per la conoscenza ma
 * sbagliato per un registro di lavoro, che e' effimero per natura e non e'
 * qualcosa che parrot0 SA: e' qualcosa che parrot0 DEVE FARE.
 *
 * Si scrivono anche le sorgenti, perche' un ponte si prova riponendo il turno
 * vero: una lacuna senza la propria forma originale e' irreparabile. */
const char *brain_gaps_path(void);
int brain_gaps_save(Brain *b);
const char *brain_bridges_path(void);
int brain_bridges_save(Brain *b);

const char *brain_gaps_path(void) {
    const char *p = p0env("PARROT0_GAPS");
    return (p && *p) ? p : "kb/learning/gaps.p0";
}

int brain_gaps_save(Brain *b) {
    if (!b || !b->kb) return -1;
    char gaps[128][KB_TERM_LEN];
    const char *gq[1] = { NULL };
    size_t n = kb_match(b->kb, "machinery_gap", gq, 1, gaps, 128);
    const char *path = brain_gaps_path();
    if (n == 0) { remove(path); return 0; }
    FILE *f = fopen(path, "w");
    if (!f) return -1;
    fprintf(f, "%% gaps.p0 — il registro di lavoro del processo autonomo (gen411).\n");
    fprintf(f, "%% Scritto dal motore, non a mano: sono i turni che hanno murato e\n");
    fprintf(f, "%% aspettano un ponte. Non e' conoscenza — e' un'agenda.\n");
    for (size_t i = 0; i < n; i++) {
        fprintf(f, "machinery_gap(%s).\n", gaps[i]);
        const char *sq[2] = { gaps[i], NULL };
        char src[1][KB_TERM_LEN];
        if (kb_match(b->kb, "gap_source", sq, 2, src, 1) > 0)
            fprintf(f, "gap_source(%s, %s).\n", gaps[i], src[0]);
        /* gen414: e di che FORMA e'. Senza, il registro dice che qualcosa e'
         * fallito ma non che cosa serva per ripararlo, e il rimedio torna a
         * essere uno solo per tutti. */
        char kind[1][KB_TERM_LEN];
        if (kb_match(b->kb, "gap_kind", sq, 2, kind, 1) > 0)
            fprintf(f, "gap_kind(%s, %s).\n", gaps[i], kind[0]);
    }
    fclose(f);
    return (int)n;
}

/* gen411 — I PONTI IMPARATI SOPRAVVIVONO AL PROCESSO.
 *
 * Senza questo, il bilancio del sogno era una misura FALSA: le lacune si
 * azzeravano dentro il giro e tornavano tutte alla conversazione successiva,
 * perche' cio' che il ciclo aveva imparato viveva solo in memoria. Un processo
 * autonomo il cui effetto non sopravvive al processo non e' un processo.
 *
 * Vanno in un file proprio, come le lacune e per la stessa ragione: sono
 * INDOTTI, non curati. Nessuno li ha scritti, si possono ritirare, e chi guarda
 * l'albero della conoscenza dev'essere in grado di distinguerli da cio' che una
 * persona ha deciso. Promuoverli a conoscenza ufficiale e' un'altra decisione,
 * ed e' la generazione successiva. */
const char *brain_bridges_path(void) {
    const char *p = p0env("PARROT0_BRIDGES");
    return (p && *p) ? p : "kb/learning/bridges.p0";
}

int brain_bridges_save(Brain *b) {
    if (!b || !b->kb) return -1;
    /* Si scrive cio' che il ciclo ha PROMOSSO, non «tutto cio' che e' indotto»:
     * l'induzione comprende anche i fatti estratti dalla prosa, che sono
     * conoscenza sul mondo e vanno altrove. `learned_bridge/2` e' il marcatore
     * che il ciclo lascia sul proprio lavoro. */
    char preds[64][KB_TERM_LEN];
    const char *q[2] = { NULL, NULL };
    size_t n = kb_match(b->kb, "learned_bridge", q, 2, preds, 64);
    if (!n) return 0;
    FILE *f = fopen(brain_bridges_path(), "a");
    if (!f) return -1;
    int w = 0;
    for (size_t i = 0; i < n; i++) {
        char cues[16][KB_TERM_LEN];
        const char *cq[2] = { preds[i], NULL };
        size_t nc = kb_match(b->kb, "learned_bridge", cq, 2, cues, 16);
        for (size_t k = 0; k < nc; k++) {
            fprintf(f, "%s(%s).\n", kb_dequote(preds[i]), cues[k]);
            w++;
        }
    }
    fclose(f);
    return w;
}

static int self_repair(Brain *b, char *out, size_t out_size) {
    return self_repair_target(b, NULL, out, out_size);
}

int brain_self_repair(Brain *b, char *out, size_t out_size) {
    if (!b || !brain_kb(b)) return 0;
    const char *ra[1] = { "1" };
    kb_assert(b->kb, "repairing", ra, 1);
    int n = self_repair(b, out, out_size);
    kb_retract(b->kb, "repairing", ra, 1);
    return n;
}

/* gen419 — IL TRANSCODER: da token opaco a termine strutturato.
 *
 * Le procedure su orari, date e complessi (procedures.p0) sanno calcolare, ma
 * non servono a niente finche' «14:30» resta un token opaco: tracciato pezzo per
 * pezzo, parrot0 aveva l'aritmetica, le unita' di tempo e la relazione «un'ora ha
 * 60 minuti», e cadeva perche' nessuno leggeva quel token come una QUANTITA'.
 *
 * Qui un token che ha la forma dichiarata diventa un termine: `14:30` ->
 * `time(14, 30)`, `2024-02-28` -> `date(2024, 2, 28)`, e il fatto
 * `transcoded("14:30", time(14,30))` lo mette a disposizione di qualunque regola.
 * Il motore non sa che cosa sia un orario: sa spezzare un token su un separatore
 * e contarne i pezzi. QUALI forme esistano e' un fatto (`transcode_shape/3`),
 * quindi una notazione nuova — un'altra lingua, un altro formato di data — costa
 * una riga di KB.
 *
 * Additivo: pubblica fatti e non toglie niente. Un token che non ha nessuna forma
 * dichiarata resta esattamente quello che era. */
/* La forza NETTA del turno (atti dichiarati meno i blocchi insegnati,
 * `turn_force/2` in turn-frames.p0), congelata come fatto.
 *
 * ⚠ 20 settembre 2026 — SI CONGELA DUE VOLTE, E LA SECONDA E' QUELLA CHE
 * CONTA. Una delle letture di «questo turno chiede» e' il ruolo `query` degli
 * SPAN, che il segmentatore pubblica piu' avanti in questa stessa funzione:
 * congelando solo prima, un turno come «what is the opposite of hot» (senza
 * «?») restava senza forza per tutto il turno. La KB lo sapeva —
 * `turn_force(current_turn, question)` era dimostrabile — e nessun consumatore
 * poteva vederlo, perche' tutti leggono il fatto congelato. Risultato: la
 * forma di lezione `teach_opposite` rivendicava la domanda e rispondeva
 * «Held: the opposite of what is hot» (basics.p0t, rosso dal gen507/71).
 * Le asserzioni sono idempotenti: la seconda chiamata aggiunge le letture che
 * prima non esistevano ancora. */
static void turn_freeze_forces(Brain *b) {
    char (*forces)[KB_TERM_LEN] = NULL; size_t nf = 0;
    const char *fq[2] = { "current_turn", NULL };
    if (kb_match_all(b->kb, "turn_force", fq, 2, &forces, &nf)) {
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        for (size_t i = 0; i < nf; i++) {
            char fb[KB_TERM_LEN]; snprintf(fb, sizeof fb, "%s", forces[i]);
            const char *f = kb_dequote(fb);
            if (!*f) continue;
            const char *fa[2] = { "current_turn", f };
            kb_assert(b->kb, "turn_illocution", fa, 2);
            p0_trace(b, "read.turn", "force %s\n", f);
        }
        kb_set_origin(b->kb, prev);
    }
    free(forces);
}

static void turn_publish_transcodes(Brain *b, const char *surface) {
    if (!b || !b->kb || !surface) return;
    char shapes[16][KB_TERM_LEN];
    const char *nq[3] = { NULL, NULL, NULL };
    size_t ns = kb_match(b->kb, "transcode_shape", nq, 3, shapes, 16);
    if (!ns) return;
    char buf[512];
    snprintf(buf, sizeof buf, "%s", surface);
    char *w[64];
    size_t nw = split_words(buf, w, 64);
    for (size_t i = 0; i < nw; i++) {
        char tok[KB_TERM_LEN];
        snprintf(tok, sizeof tok, "%s", w[i]);
        char *t = strip_edge_punct(tok);
        if (!*t) continue;
        for (size_t k = 0; k < ns; k++) {
            char fn[KB_TERM_LEN];
            snprintf(fn, sizeof fn, "%s", shapes[k]);
            const char *sepq[3] = { fn, NULL, NULL };
            char sep[1][KB_TERM_LEN];
            if (kb_match(b->kb, "transcode_shape", sepq, 3, sep, 1) != 1) continue;
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", sep[0]);
            const char *sc = kb_dequote(sb);
            if (!sc || !*sc) continue;
            const char *cntq[3] = { fn, sep[0], NULL };
            char cnt[1][KB_TERM_LEN];
            if (kb_match(b->kb, "transcode_shape", cntq, 3, cnt, 1) != 1) continue;
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cnt[0]);
            long want = strtol(kb_dequote(cb), NULL, 10);
            if (want < 2 || want > KB_MAX_ARGS) continue;
            /* spezza il token e pretende che ogni pezzo sia un numero */
            char work[KB_TERM_LEN]; snprintf(work, sizeof work, "%s", t);
            char term[KB_TERM_LEN];
            size_t o = (size_t)snprintf(term, sizeof term, "%s(", fn);
            long parts = 0; int ok = 1;
            char *p = work;
            while (p && *p && ok) {
                char *q = strchr(p, sc[0]);
                if (q) *q = '\0';
                if (!*p) { ok = 0; break; }
                for (const char *d = p; *d; d++)
                    if (!isdigit((unsigned char)*d)) { ok = 0; break; }
                if (!ok) break;
                long v = strtol(p, NULL, 10);   /* toglie gli zeri iniziali */
                o += (size_t)snprintf(term + o, sizeof term - o, "%s%ld",
                                      parts ? ", " : "", v);
                parts++;
                p = q ? q + 1 : NULL;
            }
            if (!ok || parts != want || o + 2 >= sizeof term) continue;
            snprintf(term + o, sizeof term - o, ")");
            char quoted[KB_TERM_LEN];
            snprintf(quoted, sizeof quoted, "\"%s\"", t);
            const char *a[2] = { quoted, term };
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_SESSION);
            kb_assert(b->kb, "transcoded", a, 2);
            kb_set_origin(b->kb, prev);
            break;                       /* una forma sola per token */
        }
    }
}

/* gen489 — CIO' CHE SI PUO' OMETTERE DENTRO UNA SUPERFICIE E' CONOSCENZA.
 *
 * Misurato al gen488, e segnalato da F. come P0.0 di `LEARN_TODO.md`:
 *
 *     which is bigger, 3 or 5           ->  5.
 *     which of these is bigger, 3 or 5  ->  Skin.
 *     which one is bigger, 3 or 5       ->  Skin.
 *
 * La cue e' una stringa CONTIGUA (`cue()` e' `strstr`), quindi due parole
 * interposte — «of these», «one» — la spezzano; la domanda numerica non viene
 * riconosciuta, un'altra facolta' prende il turno e risponde una cosa FALSA.
 * E' il caso peggiore del mantra #7: peggio di un muro, perche' sembra una
 * risposta.
 *
 * La correzione per istanza sarebbe stata una cue in piu' per ogni variante —
 * un frasario, il mantra #2 al contrario. Qui il motore fa invece UNA cosa
 * generale e cieca alla lingua: costruisce una SECONDA lettura del turno in cui
 * le locuzioni omissibili non ci sono, e cerca le cue in entrambe. Quali
 * locuzioni siano omissibili e' un fatto — `elidable_phrase/1` — quindi una
 * variante nuova, in qualunque lingua e per qualunque registro di cue, costa una
 * riga di KB e zero motore, e ritrarla la toglie nello stesso turno.
 *
 * Vale per TUTTI i registri, non per quello numerico: e' il produttore
 * universale, e vede le cue di chiunque. E non toglie niente — la superficie
 * originale resta cercata per prima — quindi aumenta cio' che parrot0 vede
 * senza ridurre cio' che vedeva (il criterio di evoluzione di `MANTRA.md`). */
static int turn_word_boundary(const char *s, size_t at, size_t len) {
    if (at > 0 && !isspace((unsigned char)s[at - 1])) return 0;
    char after = s[at + len];
    return after == '\0' || isspace((unsigned char)after) ||
           strchr(",.;:!?", after) != NULL;
}

static void turn_elide_phrase(char *s, const char *phrase) {
    size_t plen = strlen(phrase);
    if (plen == 0) return;
    for (char *hit = strstr(s, phrase); hit; hit = strstr(hit, phrase)) {
        size_t at = (size_t)(hit - s);
        if (!turn_word_boundary(s, at, plen)) { hit += 1; continue; }
        /* Si porta via anche UNO spazio adiacente, altrimenti resta un doppio
         * spazio e la lettura elisa non combacia con nessuna cue. */
        size_t cut = plen;
        if (isspace((unsigned char)s[at + cut])) cut++;
        else if (at > 0 && isspace((unsigned char)s[at - 1])) { hit--; at--; cut++; }
        memmove(s + at, s + at + cut, strlen(s + at + cut) + 1);
    }
}

static void turn_elide_surface(Brain *b, const char *surface,
                               char *out, size_t out_size) {
    snprintf(out, out_size, "%s", surface);
    if (!b || !b->kb) return;
    char (*ph)[KB_TERM_LEN] = NULL;
    size_t np = 0;
    const char *q[1] = { NULL };
    if (!kb_match_all(b->kb, "elidable_phrase", q, 1, &ph, &np)) { free(ph); return; }
    for (size_t k = 0; k < np; k++) {
        char pat[KB_TERM_LEN];
        snprintf(pat, sizeof pat, "%s", ph[k]);
        const char *p = kb_dequote(pat);
        if (*p) turn_elide_phrase(out, p);
    }
    free(ph);
}

static void turn_publish_cues(Brain *b, const char *surface) {
    /* gen432 — I REGISTRI SI ENUMERANO TUTTI, senza tetto.
     *
     * Erano letti con un tetto di SEDICI, e i registri dichiarati sono diciotto:
     * i due piu' recenti non venivano pubblicati e le loro cue non combaciavano
     * mai. Nessun errore, nessun avviso — la stessa specie di difetto della riga
     * della sterlina e dei frame al passato: conoscenza dichiarata che non puo'
     * funzionare, e che non si lamenta.
     *
     * Un tetto fisso su una lista che la KB fa crescere e' sempre una bomba a
     * tempo: `kb_match_all` esiste apposta per non averne uno. */
    char (*regs)[KB_TERM_LEN] = NULL;
    size_t nr = 0;
    const char *rq[2] = { NULL, NULL };
    /* La seconda lettura del turno, senza le locuzioni omissibili: si costruisce
     * UNA volta per turno e serve tutti i registri. */
    char elided[512];
    turn_elide_surface(b, surface, elided, sizeof elided);
    /* gen506c — LE CUE SI CERCANO NEL TURNO INTERO. `surface` e' il turno
     * normalizzato in 256 byte: un turno del banco di comprensione e' piu'
     * lungo, e il «?» in coda — la cue che lo fa leggere come domanda o come
     * turno composto — restava fuori dalla finestra. La vista intera esiste
     * gia' (`active_turn_norm`, la stessa che la cessione congiunta usa dal
     * gen502): qui la si consulta. */
    const char *full = (b->active_turn_norm && *b->active_turn_norm) ? b->active_turn_norm : surface;
    /* gen510 — e anche la forma CANONICA del turno intero. Una lezione si legge
     * sul turno canonico, quindi un indizio insegnato in italiano («cosa
     * succede») entra in KB gia' tradotto («what succede»): confrontato solo con
     * la superficie detta non combaciava mai, e la lezione restava muta. */
    /* Calcolata al primo bisogno e solo per i registri che la KB dichiara
     * canonici (`turn_cue_canonical/1`): un turno qualunque non la paga. */
    char cfull[512]; cfull[0] = '\0';
    int cfull_done = 0;
    if (!kb_match_all(b->kb, "turn_cue_registry", rq, 2, &regs, &nr)) { free(regs); return; }
    for (size_t i = 0; i < nr; i++) {
        char reg[KB_TERM_LEN];
        snprintf(reg, sizeof reg, "%s", kb_dequote(regs[i]));
        if (!*reg) continue;
        char pos[4][KB_TERM_LEN];
        const char *pq[2] = { regs[i], NULL };
        if (kb_match(b->kb, "turn_cue_registry", pq, 2, pos, 4) == 0) continue;
        /* The registry may be a binary or a ternary relation; kb_match_all
         * collects the first unbound slot either way. Trying both keeps the KB
         * free to point at whichever relation actually carries the surfaces,
         * without the arity becoming a second thing to declare. A relation with
         * ground rows is also markedly cheaper to enumerate than a derived view:
         * this runs on every turn, so the C reads facts and lets the KB do the
         * deciding — publishing is seeing, filtering is understanding. */
        /* L'arita' del registro non e' una seconda cosa da dichiarare: si prova
         * quella unaria, poi la binaria, poi la ternaria, e la prima che porta
         * righe vince. Un elenco di superfici puo' essere `cue/1`, `cue/2` con
         * una classe davanti o `cue/3` con classe e valore — sono tutte forme
         * legittime della stessa idea, e chiedere alla KB di annunciare quale
         * sia significherebbe farle dichiarare la propria implementazione. */
        char (*rows)[KB_TERM_LEN] = NULL;
        size_t nrows = 0;
        const char *aq[3] = { NULL, NULL, NULL };
        size_t tries[3] = { 1, 2, 3 };
        for (size_t t = 0; t < 3 && nrows == 0; t++) {
            free(rows); rows = NULL; nrows = 0;
            if (!kb_match_all(b->kb, reg, aq, tries[t], &rows, &nrows)) { rows = NULL; nrows = 0; }
        }
        if (nrows == 0) { free(rows); continue; }
        char posbuf[KB_TERM_LEN];
        snprintf(posbuf, sizeof posbuf, "%s", pos[0]);
        int second = strcmp(kb_dequote(posbuf), "2") == 0;
        {
            const char *cq[1] = { regs[i] };
            if (!cfull_done && kb_query(b->kb, "turn_cue_canonical", cq, 1)) {
                brain_canonical(b, full, cfull, sizeof cfull);
                cfull_done = 1;
            }
        }
        for (size_t k = 0; k < nrows && k < TURN_MAX_CUES; k++) {
            if (!second) {
                char probe[KB_TERM_LEN];
                snprintf(probe, sizeof probe, "%s", rows[k]);
                const char *needle = kb_dequote(probe);
                if (!*needle || (!cue(surface, needle) && !cue(elided, needle) && !cue(full, needle) &&
                                 !(cfull[0] && cue(cfull, needle)))) continue;
                char quoted[KB_TERM_LEN];
                if (!turn_quote(needle, 0, strlen(needle), quoted, sizeof quoted))
                    continue;
                const char *args[] = { "current_turn", reg, quoted };
                kb_assert(b->kb, "turn_cue", args, 3);
                continue;
            }
            /* Position 2: the first argument names a class, the second carries
             * the surface. Enumerating per class keeps the same indexed path. */
            char (*inner)[KB_TERM_LEN] = NULL;
            size_t ninner = 0;
            const char *iq[2] = { rows[k], NULL };
            if (!kb_match_all(b->kb, reg, iq, 2, &inner, &ninner)) { free(inner); continue; }
            for (size_t j = 0; j < ninner; j++) {
                char probe[KB_TERM_LEN];
                snprintf(probe, sizeof probe, "%s", inner[j]);
                const char *needle = kb_dequote(probe);
                if (!*needle || (!cue(surface, needle) && !cue(elided, needle) && !cue(full, needle) &&
                                 !(cfull[0] && cue(cfull, needle)))) continue;
                char quoted[KB_TERM_LEN];
                if (!turn_quote(needle, 0, strlen(needle), quoted, sizeof quoted))
                    continue;
                const char *args[] = { "current_turn", reg, quoted };
                kb_assert(b->kb, "turn_cue", args, 3);
            }
            free(inner);
        }
        free(rows);
    }
    free(regs);
}
/* gen512 — LE PREMESSE DEL TURNO SONO ASSUNTE MENTRE SI RISPONDE.
 *
 * «Marco e' stato punto da uno scorpione e Luca da una zanzara: chi dei due e'
 * in pericolo?» porta nel turno stesso le premesse della domanda. Non sono
 * conoscenza del mondo da salvare — sono l'ipotesi entro cui la domanda ha
 * senso. Quali premesse il turno porta lo dice la KB (`turn_premise/2`,
 * letto dall'IR del turno in situation.p0); qui c'e' solo la
 * meccanica: asserirle con provenienza ipotetica prima che il piano risponda,
 * e ritirarle subito dopo. E' il percorso storico del sillogismo in un turno
 * (`KB_HYPOTHETICAL`), reso generale: la forma delle premesse non e' piu' «if
 * …, is …?» scritta nel C, ma cio' che la KB sa leggere. */
typedef struct TurnPremise {
    char pred[KB_TERM_LEN], args[2][KB_TERM_LEN];
    size_t arity;
    struct TurnPremise *next;
} TurnPremise;

/* Record only newly introduced facts. Existing hypotheses belong to their
 * caller, and derived/base/session facts must retain their original owner. */
static int turn_assume_fact(Brain *b, TurnPremise **scope, const char *pred,
                            const char *const *args, size_t arity) {
    if (kb_query_origin(b->kb, ~0, pred, args, arity)) return 0;
    TurnPremise *p = calloc(1, sizeof *p);
    if (!p) return 0;
    snprintf(p->pred, sizeof p->pred, "%s", pred);
    p->arity = arity;
    for (size_t i = 0; i < arity; i++)
        snprintf(p->args[i], sizeof p->args[i], "%s", args[i]);
    if (!kb_assert(b->kb, pred, args, arity)) { free(p); return 0; }
    p->next = *scope;
    *scope = p;
    return 1;
}

/* gen512 (decimo giro): UNA chiamata sola. La KB dice ogni premessa come un
 * termine («stung_by(marco, scorpion_of_marco)», «scorpion(scorpion_of_marco)»)
 * in `turn_premise/2`; prima il C enumerava predicato, soggetto e oggetto con
 * sette chiamate, e ognuna ricalcolava la lettura dello scenario (misurato:
 * 275 ms su 734). Le viste materializzate non aiutavano: si costruiscono solo
 * a una domanda di primo livello, e la lettura e' sempre dentro una prova. */
static int turn_premise_parse(const char *term, char *pred,
                              char args[2][KB_TERM_LEN], size_t *arity) {
    const char *lp = strchr(term, '(');
    const char *rp = term ? strrchr(term, ')') : NULL;
    if (!lp || !rp || rp < lp) return 0;
    size_t pl = (size_t)(lp - term);
    if (!pl || pl >= KB_TERM_LEN) return 0;
    memcpy(pred, term, pl); pred[pl] = '\0';
    char inner[KB_TERM_LEN];
    size_t il = (size_t)(rp - lp - 1);
    if (il >= sizeof inner) return 0;
    memcpy(inner, lp + 1, il); inner[il] = '\0';
    *arity = 0;
    char *p = inner;
    while (*p && *arity < 2) {
        while (*p == ' ') p++;
        char *c = strchr(p, ',');
        if (c) *c = '\0';
        size_t l = strlen(p);
        while (l && p[l - 1] == ' ') p[--l] = '\0';
        if (!l) return 0;
        snprintf(args[(*arity)++], KB_TERM_LEN, "%s", p);
        if (!c) break;
        p = c + 1;
    }
    return *arity > 0;
}

static int turn_assume_premises(Brain *b, TurnPremise **scope) {
    if (!b || !b->kb) return 0;
    char (*rows)[KB_TERM_LEN] = NULL; size_t n = 0;
    const char *q[2] = { "current_turn", NULL };
    if (!kb_match_all(b->kb, "turn_premise", q, 2, &rows, &n)) n = 0;
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_HYPOTHETICAL);
    int added = 0;
    for (size_t i = 0; i < n; i++) {
        char pred[KB_TERM_LEN], args[2][KB_TERM_LEN]; size_t arity = 0;
        char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", rows[i]);
        if (!turn_premise_parse(kb_dequote(tb), pred, args, &arity)) continue;
        const char *fa[2] = { args[0], args[1] };
        added += turn_assume_fact(b, scope, pred, fa, arity);
    }
    free(rows);
    kb_set_origin(b->kb, prev);
    if (added) p0_trace(b, "read.turn", "assumed %d premise(s)", added);
    return added;
}

static int turn_plan_answer(Brain *b, char *out, size_t out_size) {
    const char *candidate[] = { "current_turn" };
    if (!kb_query(b->kb, "turn_plan_candidate", candidate, 1)) return 0;
    char replies[1][KB_TERM_LEN];
    const char *q[] = { "current_turn", NULL };
    /* A turn that can name its own arrest gets the first chance to speak.
     * This is an open KB protocol, not a C list of states: the engine knows no
     * gap kind, policy, language or wording.  Without the separate query, a
     * relation-shaped missing-value turn must traverse every ordinary
     * turn_response/2 family and can spend the bounded solver budget before
     * reaching the rule that honestly names what is missing. */
    /* 14 settembre 2026 — UNA RISPOSTA PIU' LUNGA DI UN ATOMO.
     * `turn_priority_response/2` restituisce un termine (512 byte), e la
     * risposta a un problema — che cosa e' necessario, che cosa e' escluso,
     * che cosa resta indeterminato — non ci sta. La KB puo' darla in PARTI
     * ordinate, `turn_response_part(Turn, Ordine, Testo)`: il motore le mette
     * in fila e non sa che cosa dicano. Testi uguali nello stesso ordine si
     * dicono una volta (kb_match deduplica). */
    {
        char (*orders)[KB_TERM_LEN] = NULL; size_t no = 0;
        const char *pq[3] = { "current_turn", NULL, NULL };
        if (kb_match_all(b->kb, "turn_response_part", pq, 3, &orders, &no) && no > 0) {
            long *ov = calloc(no, sizeof *ov);
            size_t nov = 0;
            for (size_t i = 0; ov && i < no; i++) {
                long v = strtol(kb_dequote(orders[i]), NULL, 10);
                int seen = 0;
                for (size_t k = 0; k < nov && !seen; k++) if (ov[k] == v) seen = 1;
                if (!seen) ov[nov++] = v;
            }
            for (size_t i = 1; i < nov; i++) {
                long v = ov[i]; size_t k = i;
                while (k > 0 && ov[k - 1] > v) { ov[k] = ov[k - 1]; k--; }
                ov[k] = v;
            }
            size_t off = 0; out[0] = '\0';
            for (size_t i = 0; ov && i < nov && off + 1 < out_size; i++) {
                char num[32]; snprintf(num, sizeof num, "%ld", ov[i]);
                const char *tq[3] = { "current_turn", num, NULL };
                char (*texts)[KB_TERM_LEN] = NULL; size_t nt = 0;
                if (!kb_match_all(b->kb, "turn_response_part", tq, 3, &texts, &nt)) nt = 0;
                for (size_t t = 0; t < nt && off + 1 < out_size; t++) {
                    const char *txt = kb_dequote(texts[t]);
                    if (!*txt) continue;
                    off += (size_t)snprintf(out + off, out_size - off, "%s%s", off ? "\n" : "", txt);
                }
                free(texts);
            }
            free(ov);
            free(orders);
            if (out[0]) return 1;
        } else free(orders);
    }
    size_t nr = kb_match(b->kb, "turn_priority_response", q, 2, replies, 1);
    if (nr == 1) {
        /* PR14 (26 settembre 2026): `kb_dequote` toglie la virgoletta finale sul
         * posto, quindi una seconda chiamata sullo stesso buffer non riconosce
         * piu' la stringa citata e lascia quella iniziale («"Non ho una
         * proposta attiva…»). Si toglie una volta sola, su una copia. */
        char unq[KB_TERM_LEN];
        snprintf(unq, sizeof unq, "%s", replies[0]);
        const char *said = kb_dequote(unq);
        p0_trace(b, "plan", "turn_priority_response answers «%.160s»", said);
        /* solo col trace profondo: la prova costa una ricerca in piu' */
        if (p0_trace_deep(b)) {
            char deps[24][KB_TERM_LEN];
            const char *dq[2] = { replies[0], NULL };
            size_t nd = kb_match(b->kb, "turn_priority_support", dq, 2, deps, 24);
            if (nd == 0) p0_trace(b, "plan", "(no derivation recorded for this answer)");
            for (size_t i = 0; i < nd; i++) p0_trace(b, "plan", "depends on %s", deps[i]);
        }
        put(said, out, out_size);
        return 1;
    }
    nr = kb_match(b->kb, "turn_response", q, 2, replies, 1);
    if (nr != 1) return 0;
    /* 23 settembre 2026 — col profilo di /debug acceso, PERCHE' questa
     * risposta: la prova in una riga (`kb_explain`), come fatto del turno. Senza,
     * una risposta sbagliata del piano di turno non diceva quale delle sue
     * ottanta regole l'aveva prodotta (RI-016). */
    /* PR14: una copia da togliere dalle virgolette, una volta sola; `replies[0]`
     * resta citato per la ricerca della prova qui sotto. */
    char unq_r[KB_TERM_LEN];
    snprintf(unq_r, sizeof unq_r, "%s", replies[0]);
    const char *said_r = kb_dequote(unq_r);
    p0_trace(b, "plan", "turn_response answers «%.160s»", said_r);
    {   /* una sola prova per risposta: sempre, perche' il turno che sbaglia
         * e' quello che non si sapeva di dover guardare */
        char deps[24][KB_TERM_LEN];
        const char *dq[2] = { replies[0], NULL };
        size_t nd = kb_match(b->kb, "turn_response_support", dq, 2, deps, 24);
        if (nd == 0) p0_trace(b, "plan", "(no derivation recorded for this answer)");
        for (size_t i = 0; i < nd; i++) p0_trace(b, "plan", "depends on %s", deps[i]);
    }
    put(said_r, out, out_size);
    return 1;
}

/* `raw` e' il turno COME L'HA SCRITTO l'interlocutore: serve solo a contare le
 * parole di un testo. La normalizzazione stacca «20%» in «20 %» — giusto per
 * leggere, sbagliato per rispondere «quante parole ci sono». */
static int universal_turn_lead(Brain *b, const char *surface, const char *raw,
                               char *out, size_t out_size) {
    if (!b || !b->kb || !surface || !*surface) return 0;
    p0_trace(b, "read.turn", "publish «%s»\n", surface);
    /* gen513 — SESSANTAQUATTRO SPAN BASTANO A UNA RIGA, NON A UN PARAGRAFO.
     * Un lead di enciclopedia ne produce di piu', e oltre il tetto il turno
     * restava senza token e senza forza: nessuna regola KB poteva leggerlo, e
     * il testo non veniva nemmeno diviso in frasi. */
    InputSpan spans[256];
    int ambiguous = 0;
    size_t ns = input_segment(b->kb, surface, spans, 256, &ambiguous);
    p0_trace(b, "read.turn", "spans=%zu ambiguous=%d\n", ns, ambiguous);
    if (ambiguous || ns == 0) {
        /* gen512: senza segmentazione il turno resta senza token e senza
         * forza, e ogni regola KB sui token tace. Si dice perche'. */
        p0_trace(b, "read.turn", "not published: %s\n", ambiguous ? "ambiguous segmentation" : "no span");
        return 0;
    }

    kb_retract_pred(b->kb, "turn_span");
    kb_retract_pred(b->kb, "turn_span_cue");
    kb_retract_pred(b->kb, "turn_span_surface");
    kb_retract_pred(b->kb, "turn_span_token");
    kb_retract_pred(b->kb, "turn_surface_token");
    kb_retract_pred(b->kb, "turn_span_binding");
    kb_retract_pred(b->kb, "turn_cue");
    kb_retract_pred(b->kb, "turn_illocution");   /* gen513: la forza e' del turno */
    kb_retract_match(b->kb, "turn_clause_result", (const char *[]){"current_turn", NULL, NULL}, 3);
    kb_retract_match(b->kb, "turn_clause_source", (const char *[]){"current_turn", NULL, NULL}, 3);
    kb_retract_pred(b->kb, "turn_pattern_match"); /* 15 settembre 2026: le forme insegnate */
    /* 15 settembre 2026 — L'ORIGO (origo.p0): il motore pubblica l'orologio e
     * una finestra di calendario come FATTI, a ogni turno. Che cosa siano
     * «domani» o «oggi» e' conoscenza (day_word_offset/2); qui solo il tempo
     * di sistema, che nessuna KB puo' sapere da sola. */
    kb_retract_pred(b->kb, "clock_time");
    kb_retract_pred(b->kb, "calendar_day");
    {
        time_t now = time(NULL);
        struct tm lt; localtime_r(&now, &lt);
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        char hh[8], mm[8]; snprintf(hh, sizeof hh, "%d", lt.tm_hour); snprintf(mm, sizeof mm, "%d", lt.tm_min);
        const char *ct[2] = { hh, mm };
        kb_assert(b->kb, "clock_time", ct, 2);
        static const char *const wd[] = { "sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday" };
        for (int off = -1; off <= 7; off++) {
            time_t t = now + (time_t)off * 86400;
            struct tm d; localtime_r(&t, &d);
            char offs[8], date[16]; snprintf(offs, sizeof offs, "%d", off);
            strftime(date, sizeof date, "%Y-%m-%d", &d);
            const char *cd[3] = { offs, date, wd[d.tm_wday] };
            kb_assert(b->kb, "calendar_day", cd, 3);
        }
        kb_set_origin(b->kb, prev);
    }
    input_structure_clear(b->kb, "current_turn");
    kb_set_origin(b->kb, KB_REFLECTIVE);
    /* Keep the entire token stream beside segmented payloads. A cue belongs
     * to the original utterance too; another reading may need its words.
     * Reuse the tokenizer, with the input length as its natural upper bound. */
    InputSpan whole = {0};
    whole.len = strlen(surface);
    turn_publish_tokens(b, surface, &whole, "0", "turn_surface_token", whole.len);
    turn_publish_cues(b, surface);
    /* 26 settembre 2026 — le viste invalidate (dai token del turno, come
     * `turn_word_at`, o da una lezione del turno prima) si rifanno QUI,
     * all'ingresso, una volta: dentro una risoluzione una vista spenta si
     * ricalcola a ogni domanda (span_atom 166 000 volte in un turno;
     * verb_reading_form 2,4 milioni di passi dopo una lezione, misurati).
     * `kb_views_refresh`, non `kb_views_warm`: quello ricarica il registro e
     * svuota tutte le viste (4-6 s a ogni turno, misurato). */
    kb_views_refresh(b->kb);
    /* ── gen513 — LA FORZA DEL TURNO SI CALCOLA UNA VOLTA, E SI PUBBLICA ──────
     *
     * `turn_illocution/2` e' gia' una RIPUBBLICAZIONE («il livello in piu' non
     * e' cerimonia», turn-frames.p0): finora pero' era una REGOLA, quindi ogni
     * consumatore la ri-derivava da capo. Su un turno di una riga e' gratis; su
     * un paragrafo no — e non e' solo costo: la stessa domanda dava due
     * risposte diverse a due momenti diversi dello stesso turno.
     *
     * Misurato con la scala della prosa, testo di 2267 byte: subito dopo la
     * pubblicazione `compound_statement` VALE; trenta righe piu' in basso, al
     * cancello che decide se dividere il paragrafo in frasi, NON vale piu' —
     * perche' nel frattempo la KB e' cresciuta e la ri-derivazione non arriva
     * in fondo. Effetto: i paragrafi lunghi non venivano piu' divisi.
     *
     * Qui la forza si materializza: si deriva una volta, sul turno appena
     * pubblicato, e si lascia come FATTO. Tutti i consumatori successivi
     * leggono la stessa cosa, e la leggono in O(1). La conoscenza resta dov'era
     * — quali forze esistano e quando valgano e' sempre `turn_declared_act` in
     * KB — cambia solo che non la si ricalcola addosso a un turno che cresce. */
    /* 15 settembre 2026 (F.: «spostare la forza interlocutiva dentro la KB e
     * renderla addestrabile via prompt verbali») — le FORME insegnate parlando
     * (`turn_pattern/3`, evaluatore p0_turn_pattern_holds) si pubblicano come
     * fatti del frame, `turn_pattern_match(current_turn, Forma)`, PRIMA che la
     * forza si congeli: cosi' `turn_declared_act($T, $F) :- turn_pattern_force
     * ($Forma, $F), turn_pattern_match($T, $Forma)` (turn-frames.p0) vede la
     * lezione dal turno dopo. Il C non sa quali forme esistano: le chiede. */
    {
        char (*pats)[KB_TERM_LEN] = NULL; size_t np = 0;
        const char *pq[2] = { NULL, NULL };
        char (*unp)[KB_TERM_LEN] = NULL; size_t nun = 0;
        if (kb_match_all(b->kb, "turn_pattern_unforce", pq, 2, &unp, &nun)) {
            /* le forme che TOLGONO una forza si valutano come le altre */
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_REFLECTIVE);
            for (size_t i = 0; i < nun; i++) {
                if (i && !strcmp(unp[i], unp[i - 1])) continue;
                char pb[KB_TERM_LEN]; snprintf(pb, sizeof pb, "%s", unp[i]);
                const char *pat = kb_dequote(pb);
                size_t seen = 0;
                if (*pat && p0_turn_pattern_holds(b, pat, surface, &seen) && seen) {
                    const char *ma[2] = { "current_turn", pat };
                    kb_assert(b->kb, "turn_pattern_match", ma, 2);
                }
            }
            kb_set_origin(b->kb, prev);
        }
        free(unp);
        if (kb_match_all(b->kb, "turn_pattern_force", pq, 2, &pats, &np)) {
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_REFLECTIVE);
            /* Si giudica la superficie pubblicata, cosi' com'e': chiamare qui
             * brain_canonical rientrava nella lettura del turno durante la
             * riproduzione di una parafrasi («x means y») e il turno restava
             * appeso (misurato, 15 settembre 2026). La frase insegnata resta
             * grezza dalla parte della lezione (slot di forma `mention`). */
            const char *judged = surface;
            for (size_t i = 0; i < np; i++) {
                if (i && !strcmp(pats[i], pats[i - 1])) continue;
                char pb[KB_TERM_LEN]; snprintf(pb, sizeof pb, "%s", pats[i]);
                const char *pat = kb_dequote(pb);
                size_t seen = 0;
                if (*pat && p0_turn_pattern_holds(b, pat, judged, &seen) && seen) {
                    const char *ma[2] = { "current_turn", pat };
                    kb_assert(b->kb, "turn_pattern_match", ma, 2);
                    p0_trace(b, "read.turn", "taught form %s holds\n", pat);
                }
            }
            kb_set_origin(b->kb, prev);
        }
        free(pats);
    }
    turn_freeze_forces(b);
    turn_publish_transcodes(b, surface);
    /* ── gen513 — IL TESTO RESTA, IL TURNO PASSA ─────────────────────────────
     *
     * «Di che cosa parlava?» arrivava DOPO la prosa, e a quel punto
     * `current_turn` descriveva la domanda: la risposta era «il testo ha 1
     * frase e 7 parole» — cioe' la domanda stessa, contata giustamente e
     * inutilmente. Un testo letto deve restare interrogabile finche' non ne
     * arriva un altro, e resta nella stessa forma con cui e' stato letto: la
     * IR, in uno scope suo.
     *
     * Che cosa MERITI di essere trattenuto non lo decide il C: lo chiede alla
     * KB con `turn_is_text/1` (kb/core/text-structure.p0), che oggi dice «un
     * turno che porta prosa, o che ha piu' di una frase» e domani puo' dire
     * altro senza ricompilare. Qui c'e' solo la porta. */
    /* ⚠ Solo il turno PIU' ESTERNO. Un turno composto rilegge le proprie
     * clausole con `brain_respond` annidati, e ognuna ripubblicava lo scope:
     * il testo trattenuto finiva per essere l'ultima clausola letta — «il testo
     * ha 4 parole», cioe' una frase sola di tre. Il testo e' quello che
     * l'interlocutore ha scritto, non il frammento che il lettore si e' ritagliato. */
    int retain_text = 0;
    if (b->respond_depth <= 1) {
        const char *tq[] = { "current_turn" };
        retain_text = kb_query(b->kb, "turn_is_text", tq, 1);
        if (retain_text) {
            input_structure_clear(b->kb, "last_text");
            p0_trace(b, "read.text", "trattenuto\n");
        }
    }
    size_t ir_base = 0, text_base = 0;   /* gen513: gli id dell'IR sono dello scope */
    for (size_t i = 0; i < ns; i++) {
        char index[24], type[KB_TERM_LEN];
        char text[KB_TERM_LEN], payload[KB_TERM_LEN];
        snprintf(index, sizeof index, "%zu", i);
        input_span_type(&spans[i], type, sizeof type);
        if (!turn_quote(surface, spans[i].start, spans[i].len,
                        text, sizeof text)) continue;
        size_t cue_len = spans[i].cue_len;
        if (cue_len > spans[i].len) cue_len = spans[i].len;
        if (!turn_quote(surface, spans[i].start + cue_len,
                        spans[i].len - cue_len, payload, sizeof payload))
            continue;
        const char *span_args[] = { "current_turn", index, type, payload };
        const char *surface_args[] = { "current_turn", index, text };
        const char *cue_args[] = { "current_turn", index,
                                   spans[i].cue[0] ? spans[i].cue : "\"\"" };
        kb_assert(b->kb, "turn_span", span_args, 4);
        kb_assert(b->kb, "turn_span_surface", surface_args, 3);
        kb_assert(b->kb, "turn_span_cue", cue_args, 3);
        ir_base += input_structure_publish(b->kb, surface, &spans[i],
                                          "current_turn", ir_base);
        if (retain_text)
            text_base += input_structure_publish(b->kb, surface, &spans[i],
                                                 "last_text", text_base);
        if (retain_text && i + 1 == ns) {
            kb_set_origin(b->kb, KB_REFLECTIVE);
            turn_publish_words(b, raw && *raw ? raw : surface,
                               "last_text", text_base);
        }
        turn_publish_tokens(b, surface, &spans[i], index, "turn_span_token", TURN_MAX_TOKENS);
        turn_publish_state(b, surface, &spans[i], index);
    }
    /* Gli span esistono ORA: la forza si rilegge, perche' il ruolo `query` di
     * uno span e' una delle letture che la dichiarano (vedi turn_freeze_forces). */
    turn_freeze_forces(b);

    /* Resolve the accumulated hierarchy once and let the KB materialize its
     * unique semantic observation.  This call names only the open observation
     * protocol: words, languages, operators and word orders remain KB facts. */
    {
        /* Le entita' della clausola si chiedono alla KB una volta per
         * pubblicazione e si registrano: le domande di vicinanza dei frame le
         * rileggono invece di rivalutarle (input-structure.p0). */
        {
            const char *any3[] = { "current_turn", NULL, NULL };
            const char *any2[] = { "current_turn", NULL };
            kb_retract_match(b->kb, "input_entity_cached", any3, 3);
            kb_retract_match(b->kb, "input_entities_observed", any2, 2);
            char lang[1][KB_TERM_LEN];
            const char *lq[] = { "current_turn", NULL };
            if (kb_match(b->kb, "turn_language_observed", lq, 2, lang, 1) == 1) {
                char (*items)[KB_TERM_LEN] = NULL; size_t ni = 0;
                const char *iq[] = { "current_turn", lang[0], NULL };
                if (kb_match_all(b->kb, "input_entity_item", iq, 3, &items, &ni)) {
                    for (size_t i = 0; i < ni; i++) {
                        const char *fa[] = { "current_turn", lang[0], items[i] };
                        kb_assert(b->kb, "input_entity_cached", fa, 3);
                    }
                    const char *oa[] = { "current_turn", lang[0] };
                    kb_assert(b->kb, "input_entities_observed", oa, 2);
                }
                free(items);
            }
        }
        char observed[1][KB_TERM_LEN];
        const char *q[] = { "current_turn", NULL };
        if (kb_match(b->kb, "input_frame_observe", q, 2, observed, 1) == 1)
            p0_trace(b, "ir", "frame observed: %s", observed[0]);
        else {
            char set[1][KB_TERM_LEN];
            if (kb_match(b->kb, "input_frame_set", q, 2, set, 1) == 1)
                p0_trace(b, "ir", "no single frame observed: %s", set[0]);
            else
                p0_trace(b, "ir", "no single frame observed");
        }
        /* Observation is pure with respect to world knowledge. The declared
         * after-reply bookkeeper commits only after the reader's verdict. */
    }
    kb_set_origin(b->kb, KB_SESSION);
    /* L4 0-bis (29 settembre 2026, F.) — IN QUALE MONDO ACCADE IL TURNO. Lo
     * dice la KB (`turn_context/2`: il possessivo di prima persona apre il
     * mondo di chi parla); da qui leggere e scrivere avvengono li'. Il C non sa
     * che cosa sia un mondo: chiede quale, e lo passa alla KB. Si decide appena
     * le parole del turno esistono, PRIMA di ogni lettore: una lezione letta
     * qui sotto («my way of …») scriveva nel mondo di parrot0 perche' la
     * domanda arrivava dopo, nel dispatch. */
    if (b->kb && b->respond_depth <= 1) {
        char cx[1][KB_TERM_LEN];
        const char *cq[2] = { "current_turn", NULL };
        if (kb_match(b->kb, "turn_context", cq, 2, cx, 1) == 1) kb_set_context(b->kb, cx[0]);
    }

    /* gen394: la CONTABILITA' del turno, e non e' una terza domanda per caso.
     *
     * Il motore ne faceva due — «questo turno appartiene a un piano?» e «qual e'
     * la risposta?» — ed entrambe devono restare pure: una risposta non puo'
     * dipendere da un effetto avvenuto mentre la si cercava. Ma una
     * conversazione deve ricordare anche cio' a cui NON ha risposto, e quel
     * turno esce di qui senza che nessuno gli chieda niente: il frame declina
     * apposta, per lasciare la parola al percorso storico.
     *
     * Questa terza domanda e' il posto dove la KB registra cio' che vuole
     * ricordare del turno. Il risultato non e' una risposta e viene ignorato: il
     * C non sa che cosa venga registrato, ne' se qualcosa lo sia.
     *
     * Si ENUMERA invece di chiedere se esista, e la differenza e' tutto il
     * punto: una domanda di esistenza si ferma al primo contabile che risponde,
     * quindi il secondo non lavorerebbe mai. Registrare un'issue aperta e
     * registrare uno stato descritto sono compiti indipendenti dello stesso
     * turno, e nessuno dei due e' il seguito dell'altro. */
    /* 14 settembre 2026 — il tetto era 16 e i contabili sono 19: gli ultimi
     * caricati (source-questions.p0) non lavoravano, in silenzio. */
    char keepers[64][KB_TERM_LEN];
    const char *any[1] = { NULL };
    size_t nk = kb_match(b->kb, "bookkeeper", any, 1, keepers, 64);
    for (size_t i = 0; i < nk; i++) {
        const char *one[] = { "current_turn", keepers[i] };
        /* 30 settembre 2026 (llm-challenge, giro 3) — quanto costa OGNI
         * contabile, a profondita' 2: il profilo diceva «805 ms, 46 chiamate»
         * senza dire di chi. */
        struct timespec bk0; clock_gettime(CLOCK_MONOTONIC, &bk0);
        kb_query(b->kb, "turn_bookkeeping", one, 2);
        struct timespec bk1; clock_gettime(CLOCK_MONOTONIC, &bk1);
        double bk_ms = (double)(bk1.tv_sec - bk0.tv_sec) * 1000.0 +
                       (double)(bk1.tv_nsec - bk0.tv_nsec) / 1e6;
        if (bk_ms >= 5.0)
            p0_trace_at(b, 2, "bookkeeping", "%s: %.1f ms", keepers[i], bk_ms);
    }

    /* gen512 — anche il piano di turno ha una condotta di cessione, e la
     * dichiara come ogni facolta' (`faculty_yield*` sul nome `turn_plan`).
     * «write the python code for Newton's first law» veniva CHIARITO («not
     * sure what you mean by first»): l'ordinale sta dentro un nome, e una
     * richiesta di produzione si serve, non si chiarisce. La forza e' gia'
     * pubblicata qui sopra, con i token del turno. */
    if (p0_faculty_yields(b, "turn_plan", "open", surface, surface)) return 0;
    TurnPremise *scope = NULL;
    turn_assume_premises(b, &scope);
    int rc = turn_plan_answer(b, out, out_size);
    while (scope) {
        TurnPremise *next = scope->next;
        const char *args[] = { scope->args[0], scope->args[1] };
        kb_retract(b->kb, scope->pred, args, scope->arity);
        free(scope);
        scope = next;
    }
    return rc;
}

/* ── 20 settembre 2026 (F.) — IL DUMP DELLA LETTURA, TUTTO IN UN COLPO ──────
 *
 * F.: «un /debug dump_ir=on accelererebbe di molto la scoperta di
 * comportamenti non allineati: un tracciato ricco da cui estrarre
 * incongruenze, invece di muoversi punto per punto come un debug umano».
 *
 * Qui il motore stampa TUTTO cio' che ha pubblicato sul turno: gli span e i
 * loro ruoli, i nodi della IR con gli offset, le cue, la forza, chi ha
 * parlato. Quali predicati siano «la lettura del turno» e' conoscenza
 * (`turn_reading_predicate/1`, kb/core/debug.p0): aggiungerne uno domani e'
 * una riga, e il dump lo mostra senza ricompilare. */
/* F., 23 settembre 2026: «perche' non possiamo evolvere /debug per scovare
 * questi problemi? e' sempre la caccia al filo d'Arianna». Il filo c'era gia':
 * il dispatch registra chi cede (`!yield`), chi declina e chi risponde, ma lo
 * leggeva solo /why. Qui diventa conoscenza interrogabile, a pezzi ordinati
 * che stanno in un termine: la sonda che lo mostra e' una riga di debug.p0. */
void brain_publish_dispatch_path(Brain *b, const char *turn) {
    if (!b || !b->kb || !b->has_trace) return;
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    kb_retract_match(b->kb, "turn_faculty_path",
                     (const char *[]){ "current_turn", NULL }, 2);
    char chunk[400]; size_t off = 0; chunk[0] = '\0';
    /* La traccia la scrive solo il dispatch principale: se il turno l'ha
     * risolto un pre-dispatch, quella che c'e' e' di un turno precedente, e
     * mostrarla senza dirlo manderebbe a cercare nel posto sbagliato. */
    if (turn && *turn) {
        char canon[512]; brain_canonical(b, turn, canon, sizeof canon);
        if (strcmp(canon, b->last_input_canon) != 0)
            off = (size_t)snprintf(chunk, sizeof chunk,
                "(not this turn: the main dispatch did not run; last ran on «%.120s»)",
                b->last_input_canon);
    }
    for (size_t i = 0; i <= b->trace_declined_n; i++) {
        const char *name = i < b->trace_declined_n ? b->trace_declined[i] : NULL;
        char piece[64];
        if (name) snprintf(piece, sizeof piece, "%s", name);
        else snprintf(piece, sizeof piece, "=> %s", b->trace_winner);
        if (off && off + strlen(piece) + 2 >= sizeof chunk) {
            char q[KB_TERM_LEN]; snprintf(q, sizeof q, "\"%s\"", chunk);
            kb_assert(b->kb, "turn_faculty_path", (const char *[]){ "current_turn", q }, 2);
            off = 0; chunk[0] = '\0';
        }
        off += (size_t)snprintf(chunk + off, sizeof chunk - off, "%s%s", off ? " " : "", piece);
    }
    if (off) {
        char q[KB_TERM_LEN]; snprintf(q, sizeof q, "\"%s\"", chunk);
        kb_assert(b->kb, "turn_faculty_path", (const char *[]){ "current_turn", q }, 2);
    }
    kb_set_origin(b->kb, prev);
}

void brain_turn_dump(Brain *b) {
    if (!b || !b->kb) return;
    char preds[64][KB_TERM_LEN];
    const char *lq[1] = { NULL };
    size_t np = kb_match(b->kb, "turn_reading_predicate", lq, 1, preds, 64);
    fprintf(stderr, "\n[ir] ── lettura del turno: %zu predicati dichiarati ──\n", np);
    for (size_t i = 0; i < np; i++) {
        char pb[KB_TERM_LEN]; snprintf(pb, sizeof pb, "%s", preds[i]);
        const char *pred = kb_dequote(pb);
        if (!*pred) continue;
        enum { IR_ROWS = 512 };
        static char rows[IR_ROWS][KB_TERM_LEN];
        size_t n = kb_dump_pred(b->kb, pred, rows, IR_ROWS);
        for (size_t r = 0; r < n; r++) fprintf(stderr, "[ir] %s\n", rows[r]);
        if (n == IR_ROWS) fprintf(stderr, "[ir] %s … (tetto %d)\n", pred, IR_ROWS);
        /* ⚠ Un predicato DERIVATO non ha fatti: la sua lettura esiste solo
         * quando la si chiede. Un dump che mostrasse «nessun fatto» mentirebbe
         * — e mi ha gia' ingannato una volta, con `input_node_atom` (20
         * settembre 2026). Quindi qui si ENUMERA, colonna dopo colonna. */
        size_t derived = 0;
        for (size_t a = 1; a <= 4 && !n; a++) {
            if (!kb_rules_for_head(b->kb, pred, a)) continue;
            char c1[64][KB_TERM_LEN];
            const char *q1[4] = { NULL, NULL, NULL, NULL };
            size_t n1 = kb_match(b->kb, pred, q1, a, c1, 64);
            for (size_t i = 0; i < n1; i++) {
                if (a == 1) {
                    fprintf(stderr, "[ir] %s(%s)  [derivato]\n", pred, c1[i]);
                    derived++;
                    continue;
                }
                char c2[64][KB_TERM_LEN];
                const char *q2[4] = { c1[i], NULL, NULL, NULL };
                size_t n2 = kb_match(b->kb, pred, q2, a, c2, 64);
                for (size_t j = 0; j < n2; j++) {
                    if (a == 2) {
                        fprintf(stderr, "[ir] %s(%s, %s)  [derivato]\n", pred, c1[i], c2[j]);
                        derived++;
                        continue;
                    }
                    char c3[64][KB_TERM_LEN];
                    const char *q3[4] = { c1[i], c2[j], NULL, NULL };
                    size_t n3 = kb_match(b->kb, pred, q3, a, c3, 64);
                    for (size_t k = 0; k < n3; k++) {
                        if (a == 3) {
                            fprintf(stderr, "[ir] %s(%s, %s, %s)  [derivato]\n",
                                    pred, c1[i], c2[j], c3[k]);
                            derived++;
                            continue;
                        }
                        char c4[64][KB_TERM_LEN];
                        const char *q4[4] = { c1[i], c2[j], c3[k], NULL };
                        size_t n4 = kb_match(b->kb, pred, q4, a, c4, 64);
                        for (size_t m = 0; m < n4; m++) {
                            fprintf(stderr, "[ir] %s(%s, %s, %s, %s)  [derivato]\n",
                                    pred, c1[i], c2[j], c3[k], c4[m]);
                            derived++;
                        }
                    }
                }
            }
        }
        if (!n && !derived) fprintf(stderr, "[ir] %s: niente\n", pred);
    }
    fprintf(stderr, "[ir] ── fine ──\n");
}

const char *brain_last_module(Brain *b) {
    return (b && b->last_module[0]) ? b->last_module : "(nessuno)";
}

/* ── LA MISURA CHE IL TURNO DICHIARA ────────────────────────────────────────
 *
 * `size_constraint(Unita', Cue)` dice che una cue annuncia una misura, e
 * `size_unit_counts(Unita')` come si conta. Nessuna parola nel C: il numero lo
 * legge `word_count_cue/2` o un numerale, l'unita' la dice la KB.
 *
 * Ritorna 1 se il turno dichiara una misura e la risposta la sfora. Sforare per
 * DIFETTO non e' violare: «in one sentence» risposto con mezza frase e' una
 * risposta corta, non una risposta sbagliata. */
static size_t p0_count_units(Brain *b, const char *unit, const char *text) {
    if (!b || !b->kb || !unit || !text) return 0;
    char seps[8][KB_TERM_LEN];
    const char *sq[2] = { unit, NULL };
    size_t nsep = kb_match(b->kb, "size_unit_separator", sq, 2, seps, 8);
    size_t n = 0;
    if (nsep == 0) return 0;
    int in_unit = 0;
    for (const char *c = text; *c; c++) {
        int is_sep = 0;
        for (size_t i = 0; i < nsep && !is_sep; i++) {
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", seps[i]);
            const char *sep = kb_dequote(sb);
            if (*sep && strchr(sep, *c)) is_sep = 1;
        }
        if (is_sep) { if (in_unit) { n++; in_unit = 0; } }
        else in_unit = 1;
    }
    if (in_unit) n++;
    return n;
}

static int turn_size_violated(Brain *b, const char *norm, const char *reply) {
    if (!b || !b->kb || !norm || !reply || !*reply) return 0;
    char (*units)[KB_TERM_LEN] = NULL;
    size_t nu = 0;
    const char *uq[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, "size_constraint", uq, 2, &units, &nu)) return 0;
    int violated = 0;
    for (size_t i = 0; i < nu && !violated; i++) {
        char cues[32][KB_TERM_LEN];
        const char *cq[2] = { units[i], NULL };
        size_t nc = kb_match(b->kb, "size_constraint", cq, 2, cues, 32);
        for (size_t j = 0; j < nc && !violated; j++) {
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cues[j]);
            const char *cue_s = kb_dequote(cb);
            if (!*cue_s || !strstr(norm, cue_s)) continue;
            /* quante: il numero e' quello che la cue stessa dichiara */
            const char *nq[2] = { NULL, cues[j] };
            char nums[4][KB_TERM_LEN];
            if (kb_match(b->kb, "size_constraint_count", nq, 2, nums, 4) == 0)
                continue;
            long want = strtol(nums[0], NULL, 10);
            if (want <= 0) continue;
            size_t got = p0_count_units(b, units[i], reply);
            if (got > (size_t)want) violated = 1;
        }
    }
    free(units);
    return violated;
}

/* Il trace del turno si SCRIVE nel file di PARROT0_TURN_LOG a turno chiuso: una
 * sezione per turno, in append, leggibile con un editor. */
static void p0_trace_flush(Brain *b, const char *input) {
    const char *path = getenv("PARROT0_TURN_LOG");
    if (!b || !path || !*path) return;
    FILE *f = fopen(path, "a");
    if (!f) return;
    fprintf(f, "=== turn %lu: %s\n", (unsigned long)b->turns, input ? input : "");
    for (size_t i = 0; i < b->n_turn_trace; i++)
        fprintf(f, "L%d %s\n", b->turn_trace_level ? b->turn_trace_level[i] : 1, b->turn_trace[i]);
    if (b->dropped_turn_trace)
        fprintf(f, "(… %zu righe oltre il tetto di %d)\n", b->dropped_turn_trace, P0_TRACE_CAP);
    fclose(f);
}

size_t brain_trace_count(Brain *b) { return b ? b->n_turn_trace : 0; }
const char *brain_trace_line(Brain *b, size_t i) {
    return (b && i < b->n_turn_trace) ? b->turn_trace[i] : NULL;
}
size_t brain_trace_dropped(Brain *b) { return b ? b->dropped_turn_trace : 0; }
int brain_trace_level(Brain *b, size_t i) {
    return (b && b->turn_trace_level && i < b->n_turn_trace) ? b->turn_trace_level[i] : 1;
}
const char *brain_trace_stage(Brain *b, size_t i) {
    return (b && b->turn_trace_stage && i < b->n_turn_trace) ? b->turn_trace_stage[i] : "-";
}

/* Recovery reads declarations only: restarting the solver to explain why it
 * stopped would grant the failed turn a new, unbounded search. Wording and
 * choice of response family remain teachable KB facts. */
static void inference_time_reply(Brain *b, char *out, size_t out_size) {
    kb_inference_commit(b->kb);
    char family[KB_TERM_LEN], lang[KB_TERM_LEN], tpl[KB_TERM_LEN];
    const char *fq[] = { "time", NULL };
    int rendered = 0;
    if (kb_match_fact(b->kb, "inference_limit_response", fq, 2, family)) {
        int has_language = kb_match_fact(b->kb, "current_language",
                                         (const char *[]){ NULL }, 1, lang) ||
            kb_match_fact(b->kb, "default_language", (const char *[]){ NULL }, 1, lang);
        int localized = has_language &&
            kb_match_fact(b->kb, "response_template",
                           (const char *[]){ family, lang, NULL }, 3, tpl);
        if (localized || kb_match_fact(b->kb, "response_template",
                                        (const char *[]){ family, NULL }, 2, tpl))
            rendered = kb_fill_slots(kb_dequote(tpl), NULL, 0, 0, out, out_size);
        if (rendered) {
            snprintf(b->turn_frame, sizeof b->turn_frame, "%s", family);
            p0_said_by(b, "template", family);
        }
    }
    if (!rendered) put("inference_incomplete(current_turn, time)", out, out_size);
    snprintf(b->last_module, sizeof b->last_module, "%s", "inference_time");
}

/* 30 settembre 2026 (llm-challenge, giro 1) — LA STESSA LETTERA SCRITTA IN UN
 * ALTRO MODO. Un conduttore LLM scrive «That’s», «What’s» con l'apostrofo
 * tipografico (U+2019), e lo stesso turno con «'» si leggeva diversamente:
 * contrazioni, forme e cue sono scritte con l'apostrofo semplice. Quali segni
 * siano varianti di quali altri e' conoscenza della scrittura
 * (`typographic_variant/2`, kb/core/lexicon.p0); qui c'e' solo la sostituzione
 * dei byte, all'ingresso del turno piu' esterno. */
static const char *p0_typographic_plain(Brain *b, const char *input, char *buf, size_t size) {
    if (!b || !b->kb || !input || size == 0) return input;
    char pairs[16][2][KB_TERM_LEN];
    char rows[16][KB_TERM_LEN];
    const char *q1[2] = { NULL, NULL };
    size_t n = kb_match(b->kb, "typographic_variant", q1, 2, rows, 16);
    if (n == 0) return input;
    size_t np = 0;
    for (size_t i = 0; i < n && np < 16; i++) {
        char from[KB_TERM_LEN]; snprintf(from, sizeof from, "%s", rows[i]);
        const char *f = kb_dequote(from);
        char to[1][KB_TERM_LEN];
        const char *q[2] = { rows[i], NULL };
        if (kb_match(b->kb, "typographic_variant", q, 2, to, 1) != 1) continue;
        snprintf(pairs[np][0], KB_TERM_LEN, "%s", f);
        snprintf(pairs[np][1], KB_TERM_LEN, "%s", kb_dequote(to[0]));
        if (pairs[np][0][0]) np++;
    }
    int changed = 0; size_t o = 0;
    for (const char *p = input; *p && o + 1 < size; ) {
        size_t k;
        for (k = 0; k < np; k++) {
            size_t fl = strlen(pairs[k][0]);
            if (strncmp(p, pairs[k][0], fl) == 0) {
                for (const char *t = pairs[k][1]; *t && o + 1 < size; t++) buf[o++] = *t;
                p += fl; changed = 1; break;
            }
        }
        if (k == np) buf[o++] = *p++;
    }
    buf[o] = '\0';
    return changed ? buf : input;
}

size_t brain_respond(Brain *b, const char *input, char *out, size_t out_size) {
    char typo_plain[P0_TURN_MAX];
    if (b && b->respond_depth == 0)
        input = p0_typographic_plain(b, input, typo_plain, sizeof typo_plain);
    int outermost = b && b->respond_depth == 0;
    if (outermost) kb_inference_begin(b->kb);
    else if (b && kb_inference_expired(b->kb, "brain_respond")) {
        if (out_size) out[0] = '\0';
        return 0;
    }
    /* Il trace unico si azzera solo all'ingresso del turno PIU' ESTERNO: una
     * rilettura, una clausola, un ridispatch sono pezzi dello stesso turno e
     * vi si accodano indentati. */
    if (b && b->respond_depth == 0) {
        b->n_turn_trace = 0; b->dropped_turn_trace = 0;
        if (b->kb) kb_set_trace_hook(b->kb, p0_trace_kb_hook, b);
        p0_trace(b, "turn", "«%s»", input ? input : "");
    } else if (b) {
        p0_trace(b, "turn", "nested (depth %d) «%s»", b->respond_depth, input ? input : "");
    }
    /* gen422: la firma si azzera A OGNI TURNO. E' l'impronta di QUESTO
     * ragionamento, non della vita del processo — sommarli darebbe un numero che
     * cambia sempre e non dice niente. */
    DocumentRevisionSnapshot document_before = document_revision_snapshot(b);
    if (b && b->kb) kb_footprint_reset(b->kb);
    /* ⛔ gen502 — IL TURNO SORGENTE RESTA VISIBILE MENTRE UNA VISTA LO SCOMPONE.
     *
     * `dispatch_one` rinormalizza un frammento e lo offre al registro: da li' in
     * poi una facolta' vede una CLAUSOLA, non il turno. Una congiunzione globale
     * — «codebase» in una parte, «replace its» in un'altra — non sopravvive a
     * quel taglio, e la condotta di cessione che la usava diventava cieca.
     *
     * Questa e' una vista DINAMICA di proprieta' di QUESTO frame, non memoria
     * conversazionale: un turno annidato la sostituisce e ripristina quella del
     * chiamante al ritorno. Senza il ripristino, un turno interno lascerebbe la
     * propria lettura addosso a quello esterno — che e' un difetto peggiore di
     * quello che si sta chiudendo. */
    /* ⚠ E LA VISTA E' DEL TURNO PIU' ESTERNO, non di ogni chiamata.
     *
     * Misurato con una sonda: su un prompt di 1485 byte la vista arrivava alla
     * cessione lunga 93 e 160 caratteri. La decomposizione avviene SOPRA questa
     * funzione — ogni clausola entra come un `brain_respond` a se' stante — e
     * scrivere la vista a ogni chiamata la faceva sovrascrivere dal frammento
     * stesso, cioe' esattamente il difetto che doveva chiudere.
     *
     * Chi possiede la vista e' quindi il primo frame che la trova vuota; le
     * chiamate annidate ereditano e non toccano niente. Il ripristino resta
     * perche' e' il ritorno del proprietario a doverla liberare. */
    char *turn_view = (b && !b->active_turn_norm) ? normalize_full_alloc(input) : NULL;
    char *outer_view = b ? b->active_turn_norm : NULL;
    if (b && turn_view) b->active_turn_norm = turn_view;
    if (b) b->respond_depth++;
    const char *outer_raw = b ? b->active_turn_raw : NULL;
    if (b && b->respond_depth == 1) b->active_turn_raw = input;
    size_t n = brain_respond_dispatch(b, input, out, out_size);
    if (b) b->respond_depth--;
    if (b) b->active_turn_raw = outer_raw;
    if (b && kb_inference_expired(b->kb, "brain_respond")) {
        if (turn_view) b->active_turn_norm = outer_view;
        free(turn_view);
        document_revision_snapshot_free(&document_before);
        goto finish_reply;
    }
    /* gen512 (glm-test §3.2) — E ORA I NOMI CHE STAVANO DOPO IL PRONOME.
     *
     * La meta' differita della raccolta dei nomi propri (vedi il commento in
     * `brain_respond_dispatch`): un'anafora si risolve su cio' che e' stato
     * detto PRIMA di lei, quindi «Antarctica» in «They live in Antarctica.» non
     * puo' essere l'antecedente di «They». A turno CHIUSO — dopo il dispatch e
     * dopo la coreferenza di ripiego, che e' l'ultima a leggerli — entra nella
     * storia come ogni altro nome, e il turno successivo lo trova. */
    if (b && b->kb) {
        char nbuf[256]; snprintf(nbuf, sizeof nbuf, "%s", input);
        char *nwds[64]; size_t nn2 = split_words(nbuf, nwds, 64);
        int past2 = 0;
        for (size_t i = 0; i < nn2; i++) {
            if (!past2) {
                char pr[KB_TERM_LEN]; size_t k = 0;
                for (size_t c = 0; nwds[i][c] && k + 1 < sizeof pr; c++) {
                    unsigned char ch = (unsigned char)nwds[i][c];
                    if (isalnum(ch) || ch == '_') pr[k++] = (char)tolower(ch);
                }
                pr[k] = '\0';
                if (k && is_entity_pronoun(b, pr)) past2 = 1;
                continue;
            }
            if (isupper((unsigned char)nwds[i][0]) && strlen(nwds[i]) >= 2)
                note_entity_seq(b, nwds[i]);
        }
    }
    if (b && turn_view) b->active_turn_norm = outer_view;
    free(turn_view);
    /* SC40-B: la fotografia precedente e quella corrente rendono osservabile il
     * delta reale. Un modulo autorizzato che non ha mutato membri semantici non
     * causa lavoro; una mutazione rivede soltanto il taglio scelto dalla KB. */
    document_revision_after_declared_module(b, &document_before);
    document_revision_snapshot_free(&document_before);
    /* gen422d: e CHI ha risposto fa parte della strada. Va piegato qui, una
     * volta, invece che nei dieci punti in cui `last_module` viene scritto. */
    if (b && b->kb) kb_footprint_mark(b->kb, b->last_module);
    /* ── gen388: L'ARGOMENTO DEL TURNO LO REGISTRA IL DISPATCH ──────────────
     *
     * `last_entity` lo scrivevano solo le facolta' che se ne ricordavano. Una
     * risposta di `mod_quantity` parla DI poker e non lo segnava, quindi il topic
     * non sopravviveva fra facolta' — che e' letteralmente il sintomo #5
     * dell'essay («piu' sistemi indipendenti invece di un interlocutore») visto da
     * dentro: ogni modulo teneva il filo per se'.
     *
     * Registrarlo qui, una volta, e' la forma giusta: e' una proprieta' del
     * TURNO, non di chi lo ha servito.
     *
     * Va in `last_topic` e NON in `last_entity`, e la distinzione non e'
     * pedanteria: scrivendo l'antecedente dei pronomi, «ogni cane e' un
     * mammifero» / «e' un mammifero?» smetteva di chiedere a chi si riferisse
     * "it" e sceglieva in silenzio. Un pronome vuole un REFERENTE introdotto; un
     * topic e' solo cio' di cui si parla. */
    if (b && b->kb && out && *out) {
        char cn[256];
        brain_canonical(b, input, cn, sizeof cn);
        char *cw[64]; size_t ncw = split_words(cn, cw, 64);
        for (size_t k = ncw; k-- > 0; ) {
            char d[256];
            char *tk = strip_edge_punct(cw[k]);
            if (strlen(tk) < 3 || is_stopword(b, tk)) continue;
            if (kb_describe_entity(b->kb, tk, d, sizeof d)) {
                snprintf(b->last_topic, sizeof b->last_topic, "%s", tk);
                b->has_last_topic = 1;
                break;
            }
        }
    }
    apply_active_constraint(b, out, out_size);
finish_reply:
    if (outermost && kb_inference_expired(b->kb, "reply"))
        inference_time_reply(b, out, out_size);
    n = strlen(out);
    if (b) snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
    /* gen506h — l'ultima mossa e' un fatto del turno, non un campo del C:
     * `turn_reply`, `turn_input`, `turn_entity` sotto current_turn, e domani
     * sotto turn_N (session_archive_turn). I campi restano come cache. */
    if (b && b->kb && input) {
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        char qi[KB_TERM_LEN + 4], qr[KB_TERM_LEN + 4], tmp[KB_TERM_LEN];
        snprintf(tmp, sizeof tmp, "%.*s", (int)(sizeof tmp - 4), input);
        for (char *c = tmp; *c; c++) if (*c == '"') *c = '\'';
        snprintf(qi, sizeof qi, "\"%s\"", tmp);
        snprintf(tmp, sizeof tmp, "%.*s", (int)(sizeof tmp - 4), out ? out : "");
        for (char *c = tmp; *c; c++) if (*c == '"' || *c == '\n') *c = *c == '\n' ? ' ' : '\'';
        snprintf(qr, sizeof qr, "\"%s\"", tmp);
        kb_retract_match(b->kb, "turn_input", (const char *[]){ "current_turn", NULL }, 2);
        kb_retract_match(b->kb, "turn_reply", (const char *[]){ "current_turn", NULL }, 2);
        kb_retract_match(b->kb, "turn_entity", (const char *[]){ "current_turn", NULL }, 2);
        kb_assert(b->kb, "turn_input", (const char *[]){ "current_turn", qi }, 2);
        kb_assert(b->kb, "turn_reply", (const char *[]){ "current_turn", qr }, 2);
        if (b->has_last_entity && b->last_entity[0])
            kb_assert(b->kb, "turn_entity", (const char *[]){ "current_turn", b->last_entity }, 2);
        kb_set_origin(b->kb, prev);
    }
    if (b) {
        p0_trace(b, "reply", "by %s: %.200s", b->last_module[0] ? b->last_module : "-",
                 out ? out : "");
        if (b->respond_depth == 0) p0_trace_flush(b, input);
    }
    if (outermost) kb_inference_end(b->kb);
    return n;
}

/* gen407 — UNA PROSA CHE INSEGNA, riconosciuta per struttura e non per parole:
 * piu' di una frase, e nessuna domanda. Una frase sola ha gia' la sua strada
 * (mod_knowledge); una domanda non insegna niente.
 *
 * Serve in due posti opposti, ed e' il motivo per cui e' una funzione. Dice al
 * pianificatore analitico di NON reclamare il turno — un testo dichiarativo
 * multi-frase e' qualcuno che insegna, non qualcuno che chiede un'analisi — e
 * dice al percorso di apprendimento che quel turno lo riguarda. Senza la prima
 * meta', la seconda non riceverebbe mai il turno: misurato, il pianificatore lo
 * prendeva a stadio 0, cioe' prima di ogni consumatore specializzato. */
static int teaching_prose(const char *input) {
    if (!input || strchr(input, '?')) return 0;
    const char *dot = strchr(input, '.');
    return dot && strchr(dot + 1, '.') != NULL;
}

static int prose_learn_lead(Brain *b, const char *canon, const char *input,
                            char *out, size_t out_size) {
    if (!b || !b->kb || !canon || !input) return 0;
    /* Il cancello guarda il turno GREZZO, non `canon`: la canonicalizzazione
     * lavora in un buffer da 256 byte, e una prosa vera e' piu' lunga. Su
     * `canon` la stessa prosa risultava di UNA frase — la prima — e su quel
     * frammento il pianificatore analitico costruiva il suo saggio. Il taglio
     * e' un limite reale della strada detta, e va ricordato: qui si aggira
     * leggendo l'originale, ma la canonicalizzazione di un testo lungo resta da
     * fare.
     * TODO(kb-first): `canon[256]` tronca la prosa lunga prima del dispatch. */
    (void)canon;
    if (strchr(input, '?')) return 0;
    const char *dot = strchr(input, '.');
    if (!dot || !strchr(dot + 1, '.')) return 0;      /* una frase sola */
    char prose[4096];
    snprintf(prose, sizeof prose, "%s", input);
    char learned[700]; learned[0] = '\0';
    int nf = learn_from_prose(b, prose, learned, sizeof learned);
    if (nf <= 0 || !learned[0]) return 0;
    char msg[900];
    { 
      char _v0[48]; snprintf(_v0, sizeof _v0, "%d", nf);
  const KbResponseSlot _rs[] = { { "nf", _v0 }, { "learned", learned } };
      kb_term_say(b, "learned_x_facts_x", _rs, 2, msg, sizeof msg); }
    put(msg, out, out_size);
    return 1;
}

/* gen506c — IL TURNO COMPOSTO SI LEGGE UNA CLAUSOLA ALLA VOLTA.
 *
 * Il muro del gen506b diceva la verita' e dava il consiglio giusto: «dimmi le
 * affermazioni una per turno, poi fai la domanda». Qui parrot0 segue il proprio
 * consiglio da solo. Il turno che la lettura ha chiamato `compound_inquiry`
 * (turn-frames.p0) viene spezzato alle superfici che la KB dichiara confini di
 * clausola (`clause_boundary_cue/1` — sono le stesse che lo hanno fatto
 * riconoscere), e OGNI clausola e' data al lettore di un turno intero:
 * `brain_respond`, non un dispatcher ridotto. E' la scelta che fa vedere di
 * piu' (MANTRA, criterio di evoluzione): ogni facolta', ogni lead, ogni
 * condotta di cessione e ogni frame che leggerebbero quella clausola detta da
 * sola la leggono anche qui, e crescono insieme.
 *
 * Il C non sa che cosa sia un'affermazione o una domanda: la clausola che
 * insegna insegna («Got it: …»), quella che chiede risponde o mura. E quando
 * mura, il muro nomina LA CLAUSOLA («I couldn't read «…»»), non la prima
 * parola opaca: e' la lacuna vera, e chi legge la risposta sa quale pezzo del
 * turno riformulare. Le risposte si compongono nell'ordine delle clausole.
 *
 * Il guardiano `compound_depth` ferma la ricorsione a un livello: una clausola
 * e' un turno, e un turno non si rispezza. */
static int reply_is_wall(Brain *b, const char *reply) {
    if (!b || !b->kb || !reply || !*reply) return 1;
    if (!strcmp(b->last_module, "fallback")) return 1;
    char lowered[512]; size_t li = 0;
    for (const char *p = reply; *p && li + 1 < sizeof lowered; p++)
        lowered[li++] = (char)tolower((unsigned char)*p);
    lowered[li] = '\0';
    char markers[32][KB_TERM_LEN];
    const char *mq[] = { NULL };
    size_t nm = kb_match(b->kb, "wall_marker", mq, 1, markers, 32);
    for (size_t i = 0; i < nm; i++) {
        char m[KB_TERM_LEN]; snprintf(m, sizeof m, "%s", markers[i]);
        const char *mm = kb_dequote(m);
        if (*mm && strstr(lowered, mm)) return 1;
    }
    return 0;
}

/* ── gen513 — LA RELATIVA E' UNA PROPOSIZIONE, E HA UN SOGGETTO ────────────
 *
 * Reperto della scala della prosa: delle sedici frasi del piolo 300, otto ne
 * lasciano UNA sola delle tre o quattro relazioni che enunciano. La seconda sta
 * quasi sempre in una relativa:
 *
 *   «Coral belongs to the class Anthozoa in the animal phylum Cnidaria,
 *    WHICH INCLUDES sea anemones and jellyfish.»
 *
 * `includes(cnidaria, sea_anemones)` e' scritto li' e non lo prende nessuno,
 * perche' il lettore vede una frase sola e la frase sola ha gia' il suo verbo.
 *
 * Una relativa pero' e' una proposizione a cui manca il soggetto, e il soggetto
 * e' scritto subito prima della virgola. Chi lo sa dire e' la IR: `input_structure`
 * delimita i sintagmi nominali con la stessa conoscenza KB con cui li delimita
 * ovunque (`np_opener`, `np_closer`, `pos(verb)`), e l'antecedente e' l'ULTIMO
 * sintagma della parte sinistra. Qui non si indovina niente: si chiede.
 *
 * Quali parole aprano una relativa e' un fatto (`relative_opener/1`,
 * kb/core/grammar.p0): una lingua nuova costa una riga e non una ricompilazione.
 *
 * ⚠ Se l'antecedente non si trova, NON si riscrive: meglio perdere la relativa
 * che attaccarle un soggetto sbagliato (mantra #7). */
/* La parola che finisce subito prima di `at` (minuscola), o "" se non c'e'. */
static void word_before(const char *text, const char *at, char *out, size_t n) {
    out[0] = '\0';
    const char *e = at;
    while (e > text && (e[-1] == ' ' || e[-1] == ',')) e--;
    const char *st = e;
    while (st > text && st[-1] != ' ' && st[-1] != ',') st--;
    size_t k = 0;
    for (const char *p = st; p < e && k + 1 < n; p++)
        out[k++] = (char)tolower((unsigned char)*p);
    out[k] = '\0';
}

static int relative_rewrite(Brain *b, const char *sentence,
                            char *left, size_t left_size,
                            char *right, size_t right_size) {
    if (!b || !b->kb || !sentence) return 0;
    char openers[16][KB_TERM_LEN];
    const char *oq[1] = { NULL };
    size_t no = kb_match(b->kb, "relative_opener", oq, 1, openers, 16);

    const char *cut = NULL; size_t cutlen = 0;
    for (size_t i = 0; i < no; i++) {
        char ob[KB_TERM_LEN]; snprintf(ob, sizeof ob, "%s", openers[i]);
        const char *w = kb_dequote(ob);
        if (!*w) continue;
        char needle[KB_TERM_LEN];
        snprintf(needle, sizeof needle, ", %s ", w);
        const char *h = strstr(sentence, needle);
        if (h && (!cut || h < cut)) { cut = h; cutlen = strlen(needle); }
    }
    /* ── gen514 — LA RELATIVA CON «THAT» NON HA VIRGOLA ──────────────────────
     * «corals secrete hard carbonate exoskeletons THAT support and protect the
     * coral», «ocean waters THAT provide few nutrients». «that» e' anche il
     * complementatore («indicate that DART slowed…») e il dimostrativo, quindi
     * la condizione e' strutturale e sta in KB: il pronome e' in
     * `bare_relative_opener/1` e la parola dopo deve essere la forma di un verbo
     * di relazione (`relative_clause_verb/1`). */
    /* gen514 — «…all marine species, INCLUDING fish, mollusks, …»: il
     * participio non apre un secondo lettore che si prende la frase, apre gli
     * ESEMPI del sintagma che lo precede. La seconda proposizione e'
     * «<antecedente> <verbo> fish, mollusks, …», con il verbo che la KB
     * dichiara (`participial_opener/2`); la principale resta alla sua lettura. */
    /* gen514 — IL SUBORDINATORE IN CODA. «…since 1950, PARTLY BECAUSE they are
     * sensitive to water conditions»: due proposizioni affermate, la seconda
     * con il suo soggetto. Quale parola subordini e quali la modifichino e' KB
     * (`trailing_subordinator/1`, `subordinator_modifier/1`). */
    {
        char subs[8][KB_TERM_LEN], mods[8][KB_TERM_LEN];
        const char *nq[1] = { NULL };
        size_t ns = kb_match(b->kb, "trailing_subordinator", nq, 1, subs, 8);
        size_t nmod = kb_match(b->kb, "subordinator_modifier", nq, 1, mods, 8);
        for (size_t i = 0; i < ns; i++) {
            char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", subs[i]);
            const char *sw = kb_dequote(sb);
            /* con e senza virgola: «…methane emissions BECAUSE composting
             * reduces…» e' la stessa subordinata (mai in testa alla frase). */
            for (size_t m = 0; m <= 2 * nmod + 1; m++) {
                char needle[KB_TERM_LEN * 2 + 8];
                int comma = m <= nmod;
                size_t mi = comma ? m : m - nmod - 1;
                if (!comma) {
                    const char *ncq[1] = { sw };
                    if (kb_query(b->kb, "subordinator_needs_comma", ncq, 1)) continue;
                }
                if (mi < nmod) {
                    char mb[KB_TERM_LEN]; snprintf(mb, sizeof mb, "%s", mods[mi]);
                    snprintf(needle, sizeof needle, "%s %s %s ", comma ? "," : "", kb_dequote(mb), sw);
                } else snprintf(needle, sizeof needle, "%s %s ", comma ? "," : "", sw);
                const char *h = strstr(sentence, needle);
                if (!h || h == sentence) continue;
                size_t hl = (size_t)(h - sentence);
                const char *rest = h + strlen(needle);
                if (!*rest || hl + 2 >= left_size) continue;
                memcpy(left, sentence, hl); left[hl] = '.'; left[hl + 1] = '\0';
                if ((size_t)snprintf(right, right_size, "%s", rest) >= right_size) continue;
                p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
                return 1;
            }
        }
    }
    /* gen514 — IL PARTICIPIO ANTEPOSTO. «Sometimes called rainforests of the
     * sea, shallow coral reefs form some of Earth's most diverse ecosystems»:
     * la frase davanti alla virgola parla del SOGGETTO della principale. La
     * seconda proposizione e' «<soggetto> sometimes called rainforests of the
     * sea». Quali participi aprano cosi' una frase e' `fronted_participle/1`;
     * gli avverbi davanti (`verb_adverb/1`) restano con il participio, e il
     * soggetto finisce dove la KB chiude il sintagma (`np_closer/1`). */
    {
        const char *comma = strchr(sentence, ',');
        if (comma && comma > sentence) {
            char head[P0_TURN_MAX]; size_t hl = (size_t)(comma - sentence);
            if (hl < sizeof head) {
                memcpy(head, sentence, hl); head[hl] = '\0';
                char hb[P0_TURN_MAX]; snprintf(hb, sizeof hb, "%s", head);
                char *hw[32]; size_t nh = split_words(hb, hw, 32);
                size_t k = 0;
                while (k < nh) {
                    char lw[KB_TERM_LEN]; snprintf(lw, sizeof lw, "%s", hw[k]);
                    for (char *q = lw; *q; q++) *q = (char)tolower((unsigned char)*q);
                    const char *aq[1] = { lw };
                    if (!kb_query(b->kb, "verb_adverb", aq, 1)) break;
                    k++;
                }
                char pw[KB_TERM_LEN] = "";
                if (k < nh) {
                    snprintf(pw, sizeof pw, "%s", hw[k]);
                    for (char *q = pw; *q; q++) *q = (char)tolower((unsigned char)*q);
                }
                const char *fq[1] = { pw };
                if (*pw && k + 1 < nh && kb_query(b->kb, "fronted_participle", fq, 1)) {
                    const char *main = comma + 1;
                    while (*main == ' ') main++;
                    char mb[P0_TURN_MAX]; snprintf(mb, sizeof mb, "%s", main);
                    char *mw[64]; size_t nm = split_words(mb, mw, 64);
                    size_t e = 0;
                    while (e < nm) {
                        char tw[KB_TERM_LEN]; snprintf(tw, sizeof tw, "%s", mw[e]);
                        for (char *q = tw; *q; q++) *q = (char)tolower((unsigned char)*q);
                        const char *cq[1] = { strip_edge_punct(tw) };
                        if (e > 0 && kb_query(b->kb, "np_closer", cq, 1)) break;
                        e++;
                    }
                    if (e > 0 && e < nm) {
                        char subj[KB_TERM_LEN] = ""; size_t so = 0;
                        for (size_t j = 0; j < e && so < sizeof subj; j++)
                            so += (size_t)snprintf(subj + so, sizeof subj - so, "%s%s", j ? " " : "", mw[j]);
                        if ((size_t)snprintf(left, left_size, "%s", main) < left_size &&
                            (size_t)snprintf(right, right_size, "%s %s.", subj, head) < right_size) {
                            p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    char opener_verb[KB_TERM_LEN] = "";
    {
        char (*po)[KB_TERM_LEN] = NULL; size_t npo = 0;
        const char *pq[2] = { NULL, NULL };
        if (kb_match_all(b->kb, "participial_opener", pq, 2, &po, &npo)) {
            for (size_t i = 0; i < npo; i++) {
                char pb[KB_TERM_LEN]; snprintf(pb, sizeof pb, "%s", po[i]);
                const char *pw = kb_dequote(pb);
                if (!*pw) continue;
                char needle[KB_TERM_LEN];
                snprintf(needle, sizeof needle, ", %s ", pw);
                const char *h = strstr(sentence, needle);
                if (!h || (cut && h >= cut)) continue;
                char vrow[1][KB_TERM_LEN];
                const char *vq[2] = { po[i], NULL };
                if (kb_match(b->kb, "participial_opener", vq, 2, vrow, 1) != 1) continue;
                cut = h; cutlen = strlen(needle);
                snprintf(opener_verb, sizeof opener_verb, "%s", kb_dequote(vrow[0]));
            }
        }
        free(po);
    }
    /* gen514 — LA PARENTETICA. «excess nutrients (nitrogen and phosphorus)»
     * dice di che cosa sono fatti gli eccessi di nutrienti, come «including»;
     * la principale e' la frase senza la parentetica. Il verbo e' KB
     * (`parenthetical_relation/1`). */
    const char *paren_open = NULL, *paren_close = NULL;
    {
        const char *po2 = strstr(sentence, " (");
        const char *pc2 = po2 ? strchr(po2, ')') : NULL;
        char prel[1][KB_TERM_LEN];
        const char *prq[1] = { NULL };
        /* vince la struttura piu' a sinistra: in S14 la parentetica viene
         * prima di «, including …». */
        if (po2 && pc2 && pc2 > po2 + 2 && po2 > sentence && (!cut || po2 < cut) &&
            kb_match(b->kb, "parenthetical_relation", prq, 1, prel, 1) == 1) {
            paren_open = po2; paren_close = pc2;
            cut = po2; cutlen = 2;
            snprintf(opener_verb, sizeof opener_verb, "%s", kb_dequote(prel[0]));
        }
    }
    int bare_opener = 0;
    if (!cut) {
        char bares[8][KB_TERM_LEN];
        const char *bq[1] = { NULL };
        size_t nb = kb_match(b->kb, "bare_relative_opener", bq, 1, bares, 8);
        for (size_t i = 0; i < nb && !cut; i++) {
            char bb[KB_TERM_LEN]; snprintf(bb, sizeof bb, "%s", bares[i]);
            const char *bw = kb_dequote(bb);
            if (!*bw) continue;
            char needle[KB_TERM_LEN];
            snprintf(needle, sizeof needle, " %s ", bw);
            for (const char *h = strstr(sentence, needle); h; h = strstr(h + 1, needle)) {
                const char *nx = h + strlen(needle);
                char next[KB_TERM_LEN]; size_t k = 0;
                while (nx[k] && nx[k] != ' ' && nx[k] != ',' && k + 1 < sizeof next) {
                    next[k] = (char)tolower((unsigned char)nx[k]); k++;
                }
                next[k] = '\0';
                const char *vq[1] = { next };
                if (!*next || !kb_query(b->kb, "relative_clause_verb", vq, 1)) continue;
                cut = h; cutlen = strlen(needle); bare_opener = 1;
                break;
            }
        }
    }
    /* ── 12 settembre 2026 — LA RELATIVA RIDOTTA NON HA VIRGOLA ──────────────
     * «Reefs are formed of colonies of coral polyps HELD TOGETHER BY calcium
     * carbonate»: la seconda proposizione comincia con un participio e nessun
     * pronome. Quali superfici la aprano e' KB (`reduced_relative_surface/1`,
     * i participi dei verbi con particella); qui si cerca soltanto la prima che
     * NON segua una copula — «are formed of» e' il verbo della principale, non
     * una relativa. L'apertura resta nella seconda proposizione: e' il suo verbo. */
    int keep_opener = 0;
    if (!cut) {
        char (*rs)[KB_TERM_LEN] = NULL; size_t nrs = 0;
        const char *rq[1] = { NULL };
        if (kb_match_all(b->kb, "reduced_relative_surface", rq, 1, &rs, &nrs)) {
            for (size_t i = 0; i < nrs; i++) {
                char sb[KB_TERM_LEN]; snprintf(sb, sizeof sb, "%s", rs[i]);
                const char *sf = kb_dequote(sb);
                if (!*sf) continue;
                char needle[KB_TERM_LEN];
                snprintf(needle, sizeof needle, " %s ", sf);
                for (const char *h = strstr(sentence, needle); h; h = strstr(h + 1, needle)) {
                    char prev[KB_TERM_LEN];
                    word_before(sentence, h, prev, sizeof prev);
                    const char *pq[1] = { prev };
                    /* gen514 — neanche dopo un ausiliare: «has BEEN estimated
                     * at» e' il verbo della principale, come «are formed of». */
                    if (!*prev || kb_query(b->kb, "clause_copula", pq, 1) ||
                        kb_query(b->kb, "auxiliary", pq, 1)) continue;
                    if (!cut || h < cut) { cut = h; cutlen = 1; }
                    break;
                }
            }
        }
        free(rs);
        keep_opener = cut != NULL;
    }
    if (!cut || cut == sentence) return 0;

    size_t llen = (size_t)(cut - sentence);
    if (llen + 2 >= left_size) return 0;
    memcpy(left, sentence, llen); left[llen] = '.'; left[llen + 1] = '\0';

    /* L'antecedente: l'ultimo sintagma nominale della parte sinistra, chiesto
     * alla IR e non ritagliato a mano. */
    char antecedent[KB_TERM_LEN] = "";
    {
        InputNode nodes[128]; int amb = 0;
        InputSpan sp; memset(&sp, 0, sizeof sp);
        sp.len = llen;
        size_t nn = input_structure(b->kb, left, &sp, nodes, 128, &amb);
        size_t best_start = 0, best_end = 0; int found = 0;
        for (size_t i = 0; i < nn; i++) {
            if (strcmp(nodes[i].level, "phrase")) continue;
            if (!found || nodes[i].start >= best_start) {
                best_start = nodes[i].start; best_end = nodes[i].start + nodes[i].len;
                found = 1;
                snprintf(antecedent, sizeof antecedent, "%s", nodes[i].surface);
            }
        }
        /* gen514 — l'antecedente e' il sintagma ADIACENTE alla virgola: se
         * l'ultimo sintagma con determinante finisce prima («a home for at least
         * 25% of all marine species» → «a home»), vale la risalita per token. */
        if (found) {
            size_t tail = llen;
            while (tail > best_end && strchr(" ,.;:", left[tail - 1])) tail--;
            if (best_end < tail) { found = 0; antecedent[0] = '\0'; }
        }
        /* Un plurale nudo («colonies of coral polyps») non apre un sintagma
         * nella IR, che lo apre solo su un determinante. Per la ridotta si
         * risalgono i token della IR finche' la KB dice che una parola ferma
         * l'antecedente (`antecedent_stop/1`): la forma del sintagma resta
         * conoscenza, qui c'e' solo il cammino all'indietro. */
        /* gen514 — anche per una relativa con pronome: «stony corals, whose
         * polyps cluster in groups» ha un plurale nudo come antecedente. */
        if (!found) {
            size_t first = 0, last = 0; int have = 0;
            for (size_t i = nn; i-- > 0; ) {
                if (strcmp(nodes[i].level, "token")) continue;
                const char *tq[1] = { nodes[i].surface };
                if (kb_query(b->kb, "antecedent_stop", tq, 1)) { if (have) break; continue; }
                if (!have) { last = i; have = 1; }
                first = i;
            }
            /* il partitivo tiene insieme il sintagma, ma non lo apre */
            while (have && first < last) {
                const char *fq[1] = { nodes[first].surface };
                if (!kb_query(b->kb, "partitive_preposition", fq, 1)) break;
                do first++; while (first < last && strcmp(nodes[first].level, "token"));
            }
            if (have) {
                size_t st = nodes[first].start, en = nodes[last].start + nodes[last].len;
                if (en > st && en - st < sizeof antecedent) {
                    memcpy(antecedent, left + st, en - st);
                    antecedent[en - st] = '\0';
                    best_start = st; found = 1;
                }
            }
        }
        if (!found) return 0;
        /* Una ridotta dopo un PREDICATO NOMINALE («a coral reef is an
         * underwater ecosystem characterized by…») parla del soggetto, e la
         * lettura della definizione la riprende gia' con il soggetto giusto:
         * riscriverla la attaccherebbe al predicato. Articoli e copule sono KB. */
        if (keep_opener) {
            const char *at = left + (best_start < llen ? best_start : llen);
            char prev[KB_TERM_LEN];
            word_before(left, at, prev, sizeof prev);
            const char *oq2[1] = { prev };
            if (*prev && kb_query(b->kb, "np_opener", oq2, 1)) {
                const char *pw = at;
                while (pw > left && pw[-1] == ' ') pw--;
                pw -= strlen(prev);
                if (pw < left) pw = left;
                word_before(left, pw, prev, sizeof prev);
            }
            const char *cq[1] = { prev };
            if (*prev && kb_query(b->kb, "clause_copula", cq, 1)) {
                /* gen514 — e quindi l'antecedente E' il soggetto: «Compost is a
                 * mixture of ingredients USED AS plant fertilizer» -> «Compost
                 * used as plant fertilizer». Lasciarla alla definizione dava
                 * «compost of ingredients used as…». Il soggetto sono le
                 * parole prima della copula, senza il determinante. */
                char lb[P0_TURN_MAX]; snprintf(lb, sizeof lb, "%s", left);
                char *lw[64]; size_t nl = split_words(lb, lw, 64);
                size_t cop = nl;
                for (size_t k = 0; k < nl && cop == nl; k++) {
                    char tw[KB_TERM_LEN]; snprintf(tw, sizeof tw, "%s", lw[k]);
                    for (char *q = tw; *q; q++) *q = (char)tolower((unsigned char)*q);
                    const char *tq[1] = { strip_edge_punct(tw) };
                    if (kb_query(b->kb, "clause_copula", tq, 1)) cop = k;
                }
                if (cop == 0 || cop == nl) return 0;
                size_t from = 0;
                { char tw[KB_TERM_LEN]; snprintf(tw, sizeof tw, "%s", lw[0]);
                  for (char *q = tw; *q; q++) *q = (char)tolower((unsigned char)*q);
                  if (p0_lead_det(b, strip_edge_punct(tw)) && cop > 1) from = 1; }
                size_t ao = 0; antecedent[0] = '\0';
                for (size_t k = from; k < cop && ao < sizeof antecedent; k++)
                    ao += (size_t)snprintf(antecedent + ao, sizeof antecedent - ao,
                                           "%s%s", ao ? " " : "", lw[k]);
            }
        }
    }
    if (!*antecedent) return 0;

    const char *rest = cut + cutlen;
    if (!*rest) return 0;
    /* gen514 — IL PRONOME POSSESSIVO. «stony corals, whose polyps cluster in
     * groups» non dice che i coralli si raggruppano: dice che si raggruppano i
     * LORO polipi. La seconda proposizione e' «polyps of stony corals cluster
     * in groups». Quale pronome sia possessivo e' KB
     * (`possessive_relative_opener/1`); qui si sposta il nome posseduto
     * davanti all'antecedente, con il legante che la KB dichiara
     * (`possessive_link/2`). */
    {
        char opener[KB_TERM_LEN] = "";
        if (!keep_opener && !bare_opener && !*opener_verb && cutlen > 3) {
            size_t ol = cutlen - 3;              /* ", " + parola + " " */
            if (ol < sizeof opener) { memcpy(opener, cut + 2, ol); opener[ol] = '\0'; }
        }
        const char *pq[1] = { opener };
        char link[1][KB_TERM_LEN];
        const char *lq[2] = { opener, NULL };
        if (*opener && kb_query(b->kb, "possessive_relative_opener", pq, 1) &&
            kb_match(b->kb, "possessive_link", lq, 2, link, 1) == 1) {
            const char *sp = strchr(rest, ' ');
            if (!sp) return 0;
            char lk[KB_TERM_LEN]; snprintf(lk, sizeof lk, "%s", link[0]);
            if ((size_t)snprintf(right, right_size, "%.*s %s %s%s",
                                 (int)(sp - rest), rest, kb_dequote(lk),
                                 antecedent, sp) >= right_size)
                return 0;
            p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
            return 1;
        }
    }
    if (*opener_verb) {
        /* Gli esempi sono esempi del DOMINIO, non della quantita': in «at
         * least 25% of all marine species, including fish» il sintagma che
         * include i pesci e' «marine species». Dopo l'ultimo partitivo
         * (`partitive_preposition/1`) e il quantificatore che lo apre. */
        {
            char ab[KB_TERM_LEN]; snprintf(ab, sizeof ab, "%s", antecedent);
            char *aw[32]; size_t na = split_words(ab, aw, 32);
            size_t from = 0;
            for (size_t k = 0; k + 1 < na; k++) {
                const char *pq2[1] = { aw[k] };
                if (kb_query(b->kb, "partitive_preposition", pq2, 1)) from = k + 1;
            }
            while (from + 1 < na) {
                const char *qq[1] = { aw[from] };
                if (!kb_query(b->kb, "universal_quantifier", qq, 1) &&
                    !kb_query(b->kb, "non_universal_quantifier", qq, 1) &&
                    !kb_query(b->kb, "np_opener", qq, 1)) break;
                from++;
            }
            if (from > 0 && from < na) {
                char dom[KB_TERM_LEN] = ""; size_t o = 0;
                for (size_t k = from; k < na && o < sizeof dom; k++)
                    o += (size_t)snprintf(dom + o, sizeof dom - o, "%s%s", o ? " " : "", aw[k]);
                snprintf(antecedent, sizeof antecedent, "%s", dom);
            }
        }
        if (paren_open) {
            if ((size_t)snprintf(right, right_size, "%s %s %.*s.", antecedent, opener_verb,
                                 (int)(paren_close - paren_open - 2), paren_open + 2) >= right_size)
                return 0;
            size_t lo = (size_t)(paren_open - sentence);
            if (lo + strlen(paren_close + 1) + 1 >= left_size) return 0;
            snprintf(left, left_size, "%.*s%s", (int)lo, sentence, paren_close + 1);
            /* e le parentetiche successive non restano dentro la principale */
            for (char *o = strstr(left, " ("); o; o = strstr(left, " (")) {
                char *cl = strchr(o, ')');
                if (!cl) break;
                memmove(o, cl + 1, strlen(cl + 1) + 1);
            }
            p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
            return 1;
        }
        if ((size_t)snprintf(right, right_size, "%s %s %s", antecedent, opener_verb, rest) >= right_size)
            return 0;
        p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
        return 1;
    }
    if ((size_t)snprintf(right, right_size, "%s %s", antecedent, rest) >= right_size)
        return 0;
    p0_trace(b, "read.relativa", "«%s» + «%s»\n", left, right);
    return 1;
}

/* gen514 — I PREDICATI COORDINATI DISTRIBUISCONO SUL SOGGETTO E SULL'OGGETTO.
 *
 * «hard carbonate exoskeletons support and protect the coral» dice due fatti,
 * e il lettore ne vedeva nessuno (lo schema «@S support @O» trovava «and
 * protect» dentro l'oggetto). Il C taglia soltanto: che la parola sia una
 * congiunzione (`conjunction/1`) e che le due parole ai lati siano forme di un
 * verbo di relazione (`relative_clause_verb/1`) lo dice la KB. Senza oggetto
 * dopo il secondo verbo, niente. */
static int predicate_coordination_split(Brain *b, const char *s,
                                        char *a, size_t asz,
                                        char *c, size_t csz) {
    if (!b || !b->kb || !s) return 0;
    char buf[P0_TURN_MAX]; snprintf(buf, sizeof buf, "%s", s);
    char *w[64]; size_t n = split_words(buf, w, 64);
    for (size_t i = 1; i + 2 < n; i++) {
        char cw[KB_TERM_LEN]; snprintf(cw, sizeof cw, "%s", w[i]);
        for (char *q = cw; *q; q++) *q = (char)tolower((unsigned char)*q);
        const char *cq[1] = { cw };
        if (!kb_query(b->kb, "conjunction", cq, 1)) continue;
        char v1[KB_TERM_LEN], v2[KB_TERM_LEN];
        snprintf(v1, sizeof v1, "%s", w[i - 1]);
        snprintf(v2, sizeof v2, "%s", w[i + 1]);
        for (char *q = v1; *q; q++) *q = (char)tolower((unsigned char)*q);
        for (char *q = v2; *q; q++) *q = (char)tolower((unsigned char)*q);
        const char *q1[1] = { v1 }, *q2[1] = { v2 };
        if (i < 2 || !kb_query(b->kb, "relative_clause_verb", q1, 1) ||
            !kb_query(b->kb, "relative_clause_verb", q2, 1)) continue;
        size_t ao = 0, co = 0;
        for (size_t k = 0; k + 1 < i && ao < asz; k++)
            ao += (size_t)snprintf(a + ao, asz - ao, "%s%s", ao ? " " : "", w[k]);
        co = (size_t)snprintf(c, csz, "%s", a);
        ao += (size_t)snprintf(a + ao, asz > ao ? asz - ao : 0, " %s", w[i - 1]);
        co += (size_t)snprintf(c + co, csz > co ? csz - co : 0, " %s", w[i + 1]);
        for (size_t k = i + 2; k < n; k++) {
            ao += (size_t)snprintf(a + ao, asz > ao ? asz - ao : 0, " %s", w[k]);
            co += (size_t)snprintf(c + co, csz > co ? csz - co : 0, " %s", w[k]);
        }
        if (ao >= asz || co >= csz) return 0;
        p0_trace(b, "read.coordinati", "«%s» + «%s»\n", a, c);
        return 1;
    }
    return 0;
}

/* gen514 — DUE COMPLEMENTI, DUE PARTICELLE, DUE RELAZIONI.
 * «Shallow tropical coral reefs have declined BY 50% SINCE 1950»: «by» dice la
 * misura e «since» l'inizio, e lo schema legava soltanto il primo. Se dopo la
 * forma del verbo e la sua particella compare un'altra particella dello stesso
 * verbo (`verb_form_particle/2`), la clausola si legge due volte, ciascuna con
 * un solo complemento. Il C taglia; quali particelle appartengano a quale verbo
 * lo dice la KB. */
static int particle_adjunct_split(Brain *b, const char *s,
                                  char *a, size_t asz, char *c, size_t csz) {
    if (!b || !b->kb || !s) return 0;
    char buf[P0_TURN_MAX]; snprintf(buf, sizeof buf, "%s", s);
    char *w[64]; size_t n = split_words(buf, w, 64);
    /* Caso B: «S V O P Y» — l'oggetto, poi un complemento con una particella
     * del verbo. La seconda lettura usa la superficie con particella
     * (`particle_surface_for/3`), cosi' la relazione e' distinta dall'oggetto. */
    for (size_t i = 1; i + 3 < n; i++) {
        char vf[KB_TERM_LEN];
        snprintf(vf, sizeof vf, "%s", w[i]);
        for (char *q = vf; *q; q++) *q = (char)tolower((unsigned char)*q);
        const char *rq[1] = { vf };
        if (!kb_query(b->kb, "relation_verb", rq, 1)) continue;
        for (size_t j = i + 2; j + 1 < n; j++) {
            char pb[KB_TERM_LEN]; snprintf(pb, sizeof pb, "%s", w[j]);
            for (char *q = pb; *q; q++) *q = (char)tolower((unsigned char)*q);
            char surf[1][KB_TERM_LEN];
            /* l'«of» di «some OF Earth's ecosystems» e' il partitivo del valore
             * (`partitive_link/2`), non la particella di «form of» */
            {
                char prevb[KB_TERM_LEN]; snprintf(prevb, sizeof prevb, "%s", w[j - 1]);
                for (char *q = prevb; *q; q++) *q = (char)tolower((unsigned char)*q);
                const char *plq[2] = { strip_edge_punct(prevb), strip_edge_punct(pb) };
                if (kb_query(b->kb, "partitive_link", plq, 2)) continue;
            }
            const char *sq[3] = { vf, strip_edge_punct(pb), NULL };
            if (kb_match(b->kb, "particle_surface_for", sq, 3, surf, 1) != 1) continue;
            size_t ao = 0, co = 0;
            for (size_t k = 0; k < j && ao < asz; k++)
                ao += (size_t)snprintf(a + ao, asz - ao, "%s%s", k ? " " : "", w[k]);
            for (size_t k = 0; k < i && co < csz; k++)
                co += (size_t)snprintf(c + co, csz - co, "%s%s", k ? " " : "", w[k]);
            co += (size_t)snprintf(c + co, csz > co ? csz - co : 0, " have %s", kb_dequote(surf[0]));
            for (size_t k = j + 1; k < n && co < csz; k++)
                co += (size_t)snprintf(c + co, csz - co, " %s", w[k]);
            if (ao >= asz || co >= csz) return 0;
            p0_trace(b, "read.complementi", "«%s» + «%s»\n", a, c);
            return 1;
        }
    }
    for (size_t i = 1; i + 3 < n; i++) {
        char vf[KB_TERM_LEN], p1[KB_TERM_LEN];
        snprintf(vf, sizeof vf, "%s", w[i]); snprintf(p1, sizeof p1, "%s", w[i + 1]);
        for (char *q = vf; *q; q++) *q = (char)tolower((unsigned char)*q);
        for (char *q = p1; *q; q++) *q = (char)tolower((unsigned char)*q);
        const char *q1[2] = { vf, strip_edge_punct(p1) };
        if (!kb_query(b->kb, "verb_form_particle", q1, 2)) continue;
        for (size_t j = i + 3; j + 1 < n; j++) {
            char p2[KB_TERM_LEN]; snprintf(p2, sizeof p2, "%s", w[j]);
            for (char *q = p2; *q; q++) *q = (char)tolower((unsigned char)*q);
            const char *q2[2] = { vf, strip_edge_punct(p2) };
            if (!strcmp(strip_edge_punct(p2), strip_edge_punct(p1)) ||
                !kb_query(b->kb, "verb_form_particle", q2, 2)) continue;
            size_t ao = 0, co = 0;
            for (size_t k = 0; k < j && ao < asz; k++)
                ao += (size_t)snprintf(a + ao, asz - ao, "%s%s", k ? " " : "", w[k]);
            for (size_t k = 0; k <= i && co < csz; k++)
                co += (size_t)snprintf(c + co, csz - co, "%s%s", k ? " " : "", w[k]);
            for (size_t k = j; k < n && co < csz; k++)
                co += (size_t)snprintf(c + co, csz - co, " %s", w[k]);
            if (ao >= asz || co >= csz) return 0;
            p0_trace(b, "read.complementi", "«%s» + «%s»\n", a, c);
            return 1;
        }
    }
    return 0;
}

/* gen514 — LA PARENTETICA DI ANNOTAZIONE. «US$30–375 billion (1997 and 2003
 * estimates)», «(a 2020 estimate)»: una parentetica con cifre annota una
 * quantita' (anni, fonti) e non da' esempi del sintagma. Si toglie dalla
 * clausola prima di leggerla; e' forma, non vocabolario (come il numero di
 * `p0_join`). Restituisce 1 se ha tolto qualcosa. */
static int strip_annotation_parentheticals(char *s) {
    int changed = 0;
    for (char *o = strstr(s, " ("); o; o = strstr(o, " (")) {
        char *c = strchr(o, ')');
        if (!c) break;
        int digit = 0;
        for (char *q = o + 2; q < c; q++) if (isdigit((unsigned char)*q)) { digit = 1; break; }
        if (!digit) { o = c; continue; }
        memmove(o, c + 1, strlen(c + 1) + 1);
        changed = 1;
    }
    return changed;
}

/* gen514 — IL RANGO DENTRO IL RANGO. «Coral belongs to the class Anthozoa IN
 * the animal phylum Cnidaria»: la classe sta nel phylum, cioe' una seconda
 * appartenenza con lo stesso verbo. Quali nomi siano ranghi e quale
 * preposizione li contenga e' KB (`rank_noun/1`, `rank_container_preposition/1`);
 * il C trova il sintagma col rango prima della preposizione e quello dopo, e
 * rilegge «<rango prima> <verbo> <rango dopo>». */
static int nested_rank_split(Brain *b, const char *s,
                             char *a, size_t asz, char *c, size_t csz) {
    if (!b || !b->kb || !s) return 0;
    char buf[P0_TURN_MAX]; snprintf(buf, sizeof buf, "%s", s);
    char *w[64]; size_t n = split_words(buf, w, 64);
    char low[64][KB_TERM_LEN];
    for (size_t k = 0; k < n; k++) {
        char tmp[KB_TERM_LEN];
        snprintf(tmp, sizeof tmp, "%s", w[k]);
        for (char *q = tmp; *q; q++) *q = (char)tolower((unsigned char)*q);
        snprintf(low[k], KB_TERM_LEN, "%s", strip_edge_punct(tmp));
    }
    size_t v = n;
    for (size_t k = 1; k < n && v == n; k++) {
        const char *vq[1] = { low[k] };
        if (kb_query(b->kb, "relative_clause_verb", vq, 1)) v = k;
    }
    if (v == n) return 0;
    for (size_t j = v + 2; j + 2 < n; j++) {
        const char *pq[1] = { low[j] };
        if (!kb_query(b->kb, "rank_container_preposition", pq, 1)) continue;
        /* il sintagma prima: dal rango all'indietro fino al determinante */
        size_t r1 = j;
        for (size_t k = j; k-- > v + 1; ) {
            const char *rq[1] = { low[k] };
            if (kb_query(b->kb, "rank_noun", rq, 1)) { r1 = k; break; }
        }
        if (r1 == j) continue;
        size_t np1 = r1;
        if (np1 > v + 1) {
            const char *dq[1] = { low[np1 - 1] };
            if (kb_query(b->kb, "np_opener", dq, 1)) np1--;
        }
        int rank2 = 0;
        size_t end2 = j + 1;
        for (; end2 < n; end2++) {
            const char *rq[1] = { low[end2] };
            if (kb_query(b->kb, "rank_noun", rq, 1)) rank2 = 1;
            if (strchr(w[end2], ',')) { end2++; break; }
        }
        if (!rank2) continue;
        size_t ao = 0, co = 0;
        for (size_t k = 0; k < j && ao < asz; k++)
            ao += (size_t)snprintf(a + ao, asz - ao, "%s%s", k ? " " : "", w[k]);
        for (size_t k = np1; k < j && co < csz; k++)
            co += (size_t)snprintf(c + co, csz - co, "%s%s", co ? " " : "", w[k]);
        for (size_t k = v; k < np1 && co < csz; k++)
            co += (size_t)snprintf(c + co, csz - co, " %s", w[k]);
        for (size_t k = j + 1; k < end2 && co < csz; k++)
            co += (size_t)snprintf(c + co, csz - co, " %s", w[k]);
        if (ao >= asz || co >= csz) return 0;
        p0_trace(b, "read.ranghi", "«%s» + «%s»\n", a, c);
        return 1;
    }
    return 0;
}

/* gen514 — IL SOGGETTO COORDINATO DI UN VERBO DI RELAZIONE. «Fungi,
 * earthworms, and other detritivores further break up the organic material»,
 * «Aerobic bacteria and fungi manage the chemical process»: il predicato vale
 * per ogni membro. Il C taglia il PRIMO membro e lascia il resto, che il
 * chiamante ritaglia di nuovo; che cosa coordini (`conjunction/1`) e dove
 * cominci il verbo (`relative_clause_verb/1`, `verb_adverb/1`) e' KB. */
static int subject_coordination_split(Brain *b, const char *s,
                                      char *a, size_t asz, char *c, size_t csz) {
    if (!b || !b->kb || !s) return 0;
    char buf[P0_TURN_MAX]; snprintf(buf, sizeof buf, "%s", s);
    char *w[64]; size_t n = split_words(buf, w, 64);
    if (n < 4) return 0;
    char low[64][KB_TERM_LEN];
    for (size_t k = 0; k < n; k++) {
        char tmp[KB_TERM_LEN]; snprintf(tmp, sizeof tmp, "%s", w[k]);
        for (char *q = tmp; *q; q++) *q = (char)tolower((unsigned char)*q);
        snprintf(low[k], KB_TERM_LEN, "%s", strip_edge_punct(tmp));
    }
    size_t v = n;
    for (size_t k = 1; k < n && v == n; k++) {
        const char *vq[1] = { low[k] };
        if (kb_query(b->kb, "relative_clause_verb", vq, 1)) v = k;
    }
    if (v == n || v < 3) return 0;
    size_t pred = v;
    while (pred > 1) {
        const char *aq[1] = { low[pred - 1] };
        if (!kb_query(b->kb, "verb_adverb", aq, 1)) break;
        pred--;
    }
    /* il primo confine fra membri: una virgola o una congiunzione */
    size_t cut = 0, skip = 0;
    for (size_t k = 0; k + 1 < pred; k++) {
        const char *cq[1] = { low[k + 1] };
        if (strchr(w[k], ',')) { cut = k + 1; skip = cut; 
            if (cut < pred) { const char *cq2[1] = { low[cut] };
                              if (kb_query(b->kb, "conjunction", cq2, 1)) skip = cut + 1; }
            break; }
        if (kb_query(b->kb, "conjunction", cq, 1)) { cut = k + 1; skip = k + 2; break; }
    }
    if (cut == 0 || skip >= pred) return 0;
    size_t ao = 0, co = 0;
    for (size_t k = 0; k < cut && ao < asz; k++) {
        char t[KB_TERM_LEN]; snprintf(t, sizeof t, "%s", w[k]);
        size_t tl = strlen(t); if (tl && t[tl - 1] == ',') t[tl - 1] = '\0';
        ao += (size_t)snprintf(a + ao, asz - ao, "%s%s", k ? " " : "", t);
    }
    for (size_t k = pred; k < n && ao < asz; k++)
        ao += (size_t)snprintf(a + ao, asz - ao, " %s", w[k]);
    for (size_t k = skip; k < n && co < csz; k++)
        co += (size_t)snprintf(c + co, csz - co, "%s%s", co ? " " : "", w[k]);
    if (ao >= asz || co >= csz) return 0;
    p0_trace(b, "read.soggetti", "«%s» + «%s»\n", a, c);
    return 1;
}

/* La parola che finisce sul segno di confine in `h` (compreso il primo
 * carattere del segno, cioe' il punto) e' un'abbreviazione dichiarata in KB?
 * Confronto senza maiuscole; nessuna parola qui, solo il meccanismo. */
static int compound_boundary_is_abbreviation(Brain *b, const char *text, const char *h,
                                             const char *cue) {
    if (!b || !b->kb || !text || !h || !cue || !*cue) return 0;
    const char *st = h;
    while (st > text && st[-1] != ' ' && st[-1] != '\n' && st[-1] != '(') st--;
    char word[64]; size_t n = 0;
    for (const char *q = st; q <= h && n + 1 < sizeof word; q++)
        word[n++] = (char)tolower((unsigned char)*q);   /* fino al punto incluso */
    word[n] = '\0';
    if (!n) return 0;
    char abbr[32][KB_TERM_LEN]; const char *aq[1] = { NULL };
    size_t na = kb_match(b->kb, "sentence_boundary_exception", aq, 1, abbr, 32);
    for (size_t i = 0; i < na; i++) {
        char ab[KB_TERM_LEN]; snprintf(ab, sizeof ab, "%s", abbr[i]);
        const char *a = kb_dequote(ab);
        if (*a && strcmp(a, word) == 0) return 1;
    }
    return 0;
}

static void scope_copy(Brain *b, const char *from, const char *to, const char *list_pred);
static void scope_clear(Brain *b, const char *scope, const char *list_pred);
static int compound_turn_lead(Brain *b, const char *input, char *out, size_t out_size) {
    if (!b || !b->kb || !input || !*input || out_size == 0) return 0;
    if (b->compound_depth > 0) return 0;
    /* gen512 (glm-test §3.2, «penguins live in antarctica. they eat fish.» ->
     * «A bear.»): anche un turno di piu' FRASI dichiarative si legge una frase
     * alla volta. La forza `compound_statement` e i suoi confini
     * (`sentence_boundary_cue`) sono in turn-frames.p0. */
    char boundary[1][KB_TERM_LEN];
    const char *bq[2] = { "current_turn", NULL };
    if (kb_match(b->kb, "turn_clause_boundary", bq, 2, boundary, 1) != 1) return 0;
    char cues[32][KB_TERM_LEN];
    const char *q[1] = { NULL };
    size_t nc = kb_match(b->kb, kb_dequote(boundary[0]), q, 1, cues, 32);
    if (nc == 0) return 0;

    /* ── gen513 — QUANTE FRASI SI LEGGONO LO DICE LA KB ──────────────────────
     *
     * Il tetto era `MAX_CLAUSES = 8`, e non era una soglia prudente: era una
     * PERDITA MUTA. Al nono confine il ciclo usciva e il resto del turno non
     * veniva letto da nessuno — nessun muro, nessuna traccia, niente. Su una
     * prosa da 500 parole (una venticinquina di frasi) due terzi del testo
     * sparivano, e la scala della prosa misurava la comprensione di un terzo
     * di testo credendo di misurarla tutta.
     *
     * Ora il limite e' un fatto (`turn_max_clauses/1`, kb/core/grammar.p0):
     * si alza parlando. Il vettore in C resta dimensionato al massimo che il
     * turno puo' contenere — e' meccanica, non conoscenza. */
    enum { MAX_CLAUSES = 128 };
    size_t clause_cap = MAX_CLAUSES;
    {
        char cap[1][KB_TERM_LEN]; const char *cq[1] = { NULL };
        if (kb_match(b->kb, "turn_max_clauses", cq, 1, cap, 1) == 1) {
            long v = strtol(cap[0], NULL, 10);
            if (v > 0 && (size_t)v < clause_cap) clause_cap = (size_t)v;
        }
    }
    char buf[P0_TURN_MAX + MAX_CLAUSES]; size_t used = 0;
    char *clauses[MAX_CLAUSES]; size_t ncl = 0;
    size_t starts[MAX_CLAUSES], lengths[MAX_CLAUSES], node_ids[MAX_CLAUSES];
    char results[MAX_CLAUSES][KB_TERM_LEN];
    const char *p = input;
    while (*p && ncl < clause_cap) {
        const char *best = NULL; size_t bestlen = 0, keep = 0;
        /* All'ultimo posto disponibile non si taglia piu': cio' che resta e'
         * una frase sola. Meglio un periodo lungo letto male che mezzo testo
         * mai visto — il taglio muto era la perdita peggiore. */
        for (size_t i = 0; ncl + 1 < clause_cap && i < nc; i++) {
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cues[i]);
            const char *cue = kb_dequote(cb);
            if (!*cue) continue;
            const char *h = strstr(p, cue);
            /* 18 settembre 2026 — il punto di un'abbreviazione («e.g.», «etc.»,
             * «ecc.») non e' un confine: quali lo siano e' conoscenza
             * (`sentence_boundary_exception/1`, kb/core/turn-frames.p0). Qui
             * si chiede soltanto se la parola che finisce sul segno e' una di
             * quelle, e in tal caso si cerca il confine successivo. */
            while (h && compound_boundary_is_abbreviation(b, p, h, cue))
                h = strstr(h + 1, cue);
            if (h && (!best || h < best)) {
                best = h; bestlen = strlen(cue); keep = 0;
                /* Un confine di frase conserva la sua forza (?! ecc.). La
                 * KB distingue questi confini dai connettivi rimossi. */
                const char *sq[1] = { cues[i] };
                if (kb_query(b->kb, "sentence_boundary_cue", sq, 1)) {
                    keep = bestlen;
                    while (keep && isspace((unsigned char)cue[keep - 1])) keep--;
                }
            }
        }
        size_t len = best ? (size_t)(best - p) + keep : strlen(p);
        if (used + len + 1 > sizeof buf) return 0;
        starts[ncl] = (size_t)(p - input); lengths[ncl] = len;
        node_ids[ncl] = ncl;
        snprintf(results[ncl], sizeof results[ncl], "%s", len ? "result(none, unread)" : "");
        clauses[ncl++] = buf + used;
        memcpy(buf + used, p, len); buf[used + len] = '\0'; used += len + 1;
        if (!best) break;
        p = best + bestlen;
    }
    if (ncl < 2) return 0;

    /* ── gen513 — LE FRASI TROVATE VANNO NELLA IR, NON IN UN VETTORE PRIVATO ──
     *
     * Rilievo di F.: «non stai lavorando usando la IR universale». Qui il
     * lettore aveva gia' in mano la segmentazione vera del testo — dov'e' che
     * finisce una frase e ne comincia un'altra — e la teneva per se': la usava
     * per leggere e poi la buttava. `turn_publish` pubblica gli SPAN del turno,
     * che non sono le frasi (una prosa di tre frasi e' uno span solo), e
     * infatti «da quante frasi e' composto?» rispondeva «1».
     *
     * Adesso la segmentazione si pubblica dove sta tutto il resto: la IR, nello
     * scope `last_text`. Nessun predicato nuovo, nessuna seconda struttura —
     * la stessa forma con cui parrot0 vede qualunque altro pezzo di lingua.
     * Chi vuole sapere quante frasi ci sono le conta (kb/core/text-structure.p0). */
    if (b->respond_depth <= 1) {
        input_structure_clear(b->kb, "last_text");
        size_t base = 0;
        for (size_t i = 0; i < ncl; i++) {
            const char *c = clauses[i];
            while (*c == ' ' || *c == '\t' || *c == '\n') c++;
            size_t len = strlen(c);
            while (len && (c[len - 1] == ' ' || c[len - 1] == '\n')) len--;
            if (!len) continue;
            InputSpan cs; memset(&cs, 0, sizeof cs);
            cs.start = starts[i] + (size_t)(c - clauses[i]);
            cs.len = len;
            snprintf(cs.role, sizeof cs.role, "clause");
            /* ⚠ La sorgente e' `input`, non `buf`: `buf` tiene le clausole
             * copiate una dopo l'altra (con il segno finale conservato e i
             * connettivi tolti), quindi i suoi offset non sono quelli del
             * turno. Lo span si calcola da `starts[i]`, l'offset della
             * clausola nel testo originario. */
            node_ids[i] = base;
            size_t got = input_structure_publish(b->kb, input, &cs, "last_text", base);
            p0_trace(b, "read.text", "frase %zu: id %zu, range(%zu,%zu), %zu nodi «%.40s»\n",
                        i, base, cs.start, cs.len, got, c);
            base += got;
        }
        kb_set_origin(b->kb, KB_REFLECTIVE);
        /* `input` qui e' gia' il turno come l'ha scritto l'interlocutore. */
        size_t nwords = turn_publish_words(b, input, "last_text", base);
        p0_trace(b, "read.text", "%zu frasi e %zu parole nella IR (last_text)\n",
                    ncl, nwords);
    }

    char composed[P0_TURN_MAX]; size_t off = 0; composed[0] = '\0';
    size_t read = 0;
    /* Se alla fine nessuna clausola e' letta, la parola torna al turno intero:
     * ma le clausole hanno gia' murato, e il muro tiene i conti (pending_gap,
     * last_reply, fallbacks) — il turno intero direbbe allora la variante
     * «ancora non so», come se avesse gia' offerto. Si fotografa e si
     * ripristina, cosi' una lettura che non rivendica non lascia impronte. */
    /* gen506i — il tabellone e' uno (issues.p0): si fotografano per ID le
     * offerte gia' aperte; una lettura che non rivendica chiude soltanto
     * quelle che le sue clausole hanno aperto. */
    char (*pg)[KB_TERM_LEN] = NULL; size_t npg = 0;
    { const char *oq[2] = { NULL, "gap_offer" };
      if (!kb_match_all(b->kb, "open_issue", oq, 2, &pg, &npg)) npg = 0; }
    char (*vo)[KB_TERM_LEN] = NULL; size_t nvo = 0;   /* offerte gia' dette */
    { const char *oq[2] = { NULL, "gap_offer" };
      if (!kb_match_all(b->kb, "open_issue", oq, 2, &vo, &nvo)) nvo = 0; }
    char saved_reply[256], saved_module[32];
    unsigned long saved_fallbacks = b->fallbacks;
    snprintf(saved_reply, sizeof saved_reply, "%s", b->last_reply);
    snprintf(saved_module, sizeof saved_module, "%s", b->last_module);
    /* L3/I0 (24 settembre 2026) — LA FORZA DEL TURNO ESTERNO SI RESTITUISCE.
     * Ogni clausola e' riletta come un turno annidato, che ripubblica
     * `turn_illocution(current_turn, …)` per se'. Uscendo, il turno intero
     * restava con la forza dell'ULTIMA clausola: `compound_statement` spariva,
     * e ogni condotta dichiarata su quella forza leggeva uno stato sporco —
     * «Acetone boils at 56 degrees Celsius; its boiling point is …» finiva al
     * lettore di codice nonostante `faculty_yield_force(symbolic, open,
     * compound_statement)` (l3-upgrade.md §17, T3). Si fotografa prima e si
     * rimette dopo; il trace lo dice. */
    char (*outer_force)[KB_TERM_LEN] = NULL; size_t n_outer_force = 0;
    { const char *fq[2] = { "current_turn", NULL };
      if (!kb_match_all(b->kb, "turn_illocution", fq, 2, &outer_force, &n_outer_force))
          n_outer_force = 0; }
    /* L3/I2 (25 settembre 2026) — E LA SUA STRUTTURA. Dopo le clausole la IR
     * di `current_turn` era quella dell'ultima: chi guarda il turno intero dopo
     * la risposta (il contatto, contact.p0) vedeva «Warsaw is her birthplace»
     * senza «Marie Curie was born in Warsaw». Quali predicati siano la struttura
     * del turno lo dice la KB (`outer_turn_structure/2`). */
    scope_clear(b, "compound_outer", "outer_turn_structure");
    {   int po = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        scope_copy(b, "current_turn", "compound_outer", "outer_turn_structure");
        kb_set_origin(b->kb, po); }
    b->compound_depth++;
    for (size_t i = 0; i < ncl; i++) {
        char *c = trim_mut(clauses[i]);
        if (!*c) continue;
        if (strip_annotation_parentheticals(c)) p0_trace(b, "read.annotazione", "«%s»\n", c);
        char sub[1024]; sub[0] = '\0';
        /* La clausola e' un turno intero: ha la SUA vista globale, non quella
         * del genitore — altrimenti una cue del turno composto («can you»)
         * fa rivendicare a una facolta' una clausola che non la contiene. */
        char *outer_view = b->active_turn_norm; b->active_turn_norm = NULL;
        /* 2 ottobre 2026 (L5) — UNA DOMANDA NON SI SPEZZA IN PROPOSIZIONI.
         * «…What do you think makes that feel special?» diventava «What do you
         * think makes.» + «you feel special?»: la relativa e le coordinate qui
         * sotto dividono una frase in proposizioni AFFERMATE, e una domanda non
         * afferma niente. Ogni pezzo riceveva la sua risposta, e parrot0
         * parlava due volte di se' contraddicendosi. Quale clausola si legga
         * intera e' conoscenza (`clause_reads_whole/1`, grammar.p0): qui non
         * c'e' nessun segno, si chiede alla KB e la clausola arriva al lettore
         * com'e', come la stessa frase detta da sola. */
        {
            char cq[P0_TURN_MAX + 4];
            snprintf(cq, sizeof cq, "\"%s\"", c);
            const char *wq[1] = { cq };
            if (!strchr(c, '"') && kb_query(b->kb, "clause_reads_whole", wq, 1)) {
                p0_trace(b, "read.compound", "«%s» si legge intera\n", c);
                brain_respond(b, c, sub, sizeof sub);
                goto clause_done;
            }
        }
        /* gen513 — e se la frase porta una relativa, sono DUE proposizioni e si
         * leggono tutte e due. La seconda riceve il suo soggetto dalla IR
         * (`relative_rewrite`); se l'antecedente non si trova, non si riscrive
         * niente e la frase resta intera. */
        {
            char lft[P0_TURN_MAX], rgt[P0_TURN_MAX];
            if (relative_rewrite(b, c, lft, sizeof lft, rgt, sizeof rgt)) {
                char subr[1024]; subr[0] = '\0';
                /* gen514 — la principale puo' portare un'altra struttura (S14
                 * del piolo 300: una parentetica e poi «, including runoff and
                 * seeps»). Si riscrive di nuovo, fino a tre volte, e le seconde
                 * proposizioni si leggono subito. */
                char extra[1024] = "";
                char top_start[KB_TERM_LEN] = "";
                top_entity_name(b, top_start, sizeof top_start);
                char last_start[sizeof b->last_entity];
                snprintf(last_start, sizeof last_start, "%s", b->last_entity);
                for (int depth = 0; depth < 3; depth++) {
                    char l2[P0_TURN_MAX], r2[P0_TURN_MAX];
                    if (!relative_rewrite(b, lft, l2, sizeof l2, r2, sizeof r2)) break;
                    char sube[512] = "";
                    brain_respond(b, r2, sube, sizeof sube);
                    if (!reply_is_wall(b, sube) && strlen(extra) + strlen(sube) + 2 < sizeof extra) {
                        size_t el = strlen(extra);
                        snprintf(extra + el, sizeof extra - el, "%s%s", el ? " " : "", sube);
                    }
                    snprintf(lft, sizeof lft, "%s", l2);
                }
                /* i pronomi della principale si risolvono sul discorso di
                 * prima, non sui referenti delle seconde proposizioni appena
                 * lette («They are under threat…» non sono «practices») */
                if (*top_start) note_entity_seq(b, top_start);
                if (*last_start) snprintf(b->last_entity, sizeof b->last_entity, "%s", last_start);
                /* gen514 — un referente introdotto in una relativa e' meno
                 * saliente di quello della principale: «Coral reefs flourish in
                 * ocean waters that provide few nutrients. THEY are found at
                 * shallow depths» — «they» sono le barriere, non le acque. Si
                 * legge nell'ordine della frase (i pronomi della principale si
                 * risolvono sul discorso di prima), e dopo la relativa il
                 * referente piu' recente della principale torna in cima.
                 * (Leggere la relativa per prima, provato, rompeva il pronome
                 * DENTRO la principale: «Yet, THEY provide a home for…».) */
                char p1[P0_TURN_MAX], p2[P0_TURN_MAX];
                {
                    char a1[P0_TURN_MAX], a2[P0_TURN_MAX];
                    if (particle_adjunct_split(b, lft, a1, sizeof a1, a2, sizeof a2) ||
                        nested_rank_split(b, lft, a1, sizeof a1, a2, sizeof a2)) {
                        char suba[512] = "";
                        brain_respond(b, a1, sub, sizeof sub);
                        brain_respond(b, a2, suba, sizeof suba);
                        if (!reply_is_wall(b, suba) && strlen(sub) + strlen(suba) + 2 < sizeof sub) {
                            size_t sl4 = strlen(sub);
                            snprintf(sub + sl4, sizeof sub - sl4, " %s", suba);
                        }
                    } else
                        brain_respond(b, lft, sub, sizeof sub);
                }
                /* il verdetto sulla principale si prende ORA: `reply_is_wall`
                 * guarda anche il modulo dell'ultimo turno, e dopo una relativa
                 * murata una principale letta risultava «non letta». */
                int left_read = !reply_is_wall(b, sub);
                char left_module[sizeof b->last_module];
                snprintf(left_module, sizeof left_module, "%s", b->last_module);
                char top_before[KB_TERM_LEN] = "";
                top_entity_name(b, top_before, sizeof top_before);
                char last_before[sizeof b->last_entity];
                snprintf(last_before, sizeof last_before, "%s", b->last_entity);
                if (predicate_coordination_split(b, rgt, p1, sizeof p1, p2, sizeof p2)) {
                    char subq[512] = "";
                    brain_respond(b, p1, subr, sizeof subr);
                    brain_respond(b, p2, subq, sizeof subq);
                    if (!reply_is_wall(b, subq) && strlen(subr) + strlen(subq) + 2 < sizeof subr) {
                        size_t sl3 = strlen(subr);
                        snprintf(subr + sl3, sizeof subr - sl3, " %s", subq);
                    }
                } else
                brain_respond(b, rgt, subr, sizeof subr);
                if (*top_before) note_entity_seq(b, top_before);
                if (*last_before) snprintf(b->last_entity, sizeof b->last_entity, "%s", last_before);
                if (*extra && strlen(subr) + strlen(extra) + 2 < sizeof subr) {
                    size_t sl5 = strlen(subr);
                    snprintf(subr + sl5, sizeof subr - sl5, "%s%s", sl5 ? " " : "", extra);
                }
                if (!reply_is_wall(b, subr) && strlen(sub) + strlen(subr) + 2 < sizeof sub) {
                    size_t sl2 = strlen(sub);
                    snprintf(sub + sl2, sizeof sub - sl2, " %s", subr);
                } else if (left_read) {
                    snprintf(b->last_module, sizeof b->last_module, "%s", left_module);
                }
            } else {
                char a1[P0_TURN_MAX], a2[P0_TURN_MAX];
                /* un membro alla volta del soggetto coordinato */
                {
                    char cur[P0_TURN_MAX]; snprintf(cur, sizeof cur, "%s", c);
                    int members = 0;
                    char acc[1024] = "";
                    while (members < 6 &&
                           subject_coordination_split(b, cur, a1, sizeof a1, a2, sizeof a2)) {
                        char subm[512] = "";
                        brain_respond(b, a1, subm, sizeof subm);
                        if (!reply_is_wall(b, subm) && strlen(acc) + strlen(subm) + 2 < sizeof acc) {
                            size_t al = strlen(acc);
                            snprintf(acc + al, sizeof acc - al, "%s%s", al ? " " : "", subm);
                        }
                        snprintf(cur, sizeof cur, "%s", a2);
                        members++;
                    }
                    if (members > 0) {
                        char subl[512] = "";
                        brain_respond(b, cur, subl, sizeof subl);
                        if (!reply_is_wall(b, subl) && strlen(acc) + strlen(subl) + 2 < sizeof acc) {
                            size_t al = strlen(acc);
                            snprintf(acc + al, sizeof acc - al, "%s%s", al ? " " : "", subl);
                        }
                        if (*acc) { snprintf(sub, sizeof sub, "%s", acc); snprintf(b->last_module, sizeof b->last_module, "knowledge"); }
                        else brain_respond(b, c, sub, sizeof sub);
                        goto clause_done;
                    }
                }
                if (particle_adjunct_split(b, c, a1, sizeof a1, a2, sizeof a2) ||
                    nested_rank_split(b, c, a1, sizeof a1, a2, sizeof a2)) {
                    char suba[512] = "";
                    brain_respond(b, a1, sub, sizeof sub);
                    brain_respond(b, a2, suba, sizeof suba);
                    if (!reply_is_wall(b, suba) && strlen(sub) + strlen(suba) + 2 < sizeof sub) {
                        size_t sl4 = strlen(sub);
                        snprintf(sub + sl4, sizeof sub - sl4, " %s", suba);
                    }
                } else
                    brain_respond(b, c, sub, sizeof sub);
            }
        }
    clause_done:
        b->active_turn_norm = outer_view;
        char piece[1200];
        if (reply_is_wall(b, sub)) {
            snprintf(results[i], sizeof results[i], "result(%s, unread)", b->last_module);
            /* Se il residuo si dice e' condotta (`clause_unread_voice/2`,
             * turn-frames.p0), chiesta con la forza della clausola ancora in
             * vigore: la ricevuta resta `unread` in ogni caso. */
            const char *vq[2] = { "current_turn", "silent" };
            const KbResponseSlot sl[] = { { "clause", c } };
            if (kb_query(b->kb, "clause_unread_voice", vq, 2)) piece[0] = '\0';
            else if (!kb_response_slots(b, "compound_clause_unread", sl, 1, piece, sizeof piece))
                snprintf(piece, sizeof piece, "%s", sub);
            /* Un'offerta mai detta non e' aperta: chi parla non puo'
             * accettarla. Se il muro della clausola non si dice com'era (si
             * tace, o lo sostituisce il residuo), si chiudono le offerte nate
             * qui — non quelle di prima del turno ne' di una clausola detta. */
            if (strcmp(piece, sub)) {
                char (*now)[KB_TERM_LEN] = NULL; size_t nn = 0;
                const char *oq[2] = { NULL, "gap_offer" };
                if (kb_match_all(b->kb, "open_issue", oq, 2, &now, &nn))
                    for (size_t k = 0; k < nn; k++) {
                        int had = 0;
                        for (size_t h = 0; h < nvo && !had; h++) if (!strcmp(now[k], vo[h])) had = 1;
                        if (!had) board_close_id(b, now[k]);
                    }
                free(now);
            }
        } else {
            snprintf(results[i], sizeof results[i], "result(%s, answered)", b->last_module);
            snprintf(piece, sizeof piece, "%s", sub);
            read++;
        }
        if (piece[0]) {   /* le offerte di una clausola detta restano aperte */
            free(vo); vo = NULL; nvo = 0;
            const char *oq[2] = { NULL, "gap_offer" };
            if (!kb_match_all(b->kb, "open_issue", oq, 2, &vo, &nvo)) nvo = 0;
        }
        p0_trace(b, "read.compound", "clause=«%s» module=%s resp=«%s»\n", c, b->last_module, sub);
        if (off + strlen(piece) + 2 >= sizeof composed) break;
        /* 15 settembre 2026: «thanks a lot... you have been so helpful» dava
         * «You're welcome! You're welcome!»: la stessa risposta si dice una volta. */
        if (!piece[0] || (off && strstr(composed, piece))) continue;
        off += (size_t)snprintf(composed + off, sizeof composed - off, "%s%s", off ? " " : "", piece);
    }
    b->compound_depth--;
    free(vo);
    {   const char *rq[2] = { "current_turn", NULL };
        kb_retract_match(b->kb, "turn_illocution", rq, 2);
        int prev = kb_origin(b->kb);
        kb_set_origin(b->kb, KB_REFLECTIVE);
        for (size_t i = 0; i < n_outer_force; i++) {
            char fb[KB_TERM_LEN]; snprintf(fb, sizeof fb, "%s", outer_force[i]);
            const char *fa[2] = { "current_turn", kb_dequote(fb) };
            kb_assert(b->kb, "turn_illocution", fa, 2);
            p0_trace(b, "read.compound", "outer force restored: %s\n", fa[1]);
        }
        scope_clear(b, "current_turn", "outer_turn_structure");
        scope_copy(b, "compound_outer", "current_turn", "outer_turn_structure");
        scope_clear(b, "compound_outer", "outer_turn_structure");
        p0_trace(b, "read.compound", "outer structure restored\n");
        kb_set_origin(b->kb, prev);
        free(outer_force);
    }
    /* La ricevuta si pubblica dopo aver ripristinato il turno esterno: i
     * rientri non possono cancellarla e /debug puo' vedere il residuo locale. */
    {
        int prev = kb_origin(b->kb); kb_set_origin(b->kb, KB_REFLECTIVE);
        const char *rq[3] = { "current_turn", NULL, NULL };
        kb_retract_match(b->kb, "turn_clause_result", rq, 3);
        kb_retract_match(b->kb, "turn_clause_source", rq, 3);
        for (size_t i = 0; i < ncl; i++) if (results[i][0]) {
            char id[24], range[64];
            snprintf(id, sizeof id, "%zu", node_ids[i]);
            snprintf(range, sizeof range, "range(%zu,%zu)", starts[i], lengths[i]);
            kb_assert(b->kb, "turn_clause_result", (const char *[]){"current_turn", id, results[i]}, 3);
            kb_assert(b->kb, "turn_clause_source", (const char *[]){"current_turn", id, range}, 3);
        }
        kb_set_origin(b->kb, prev);
    }
    /* Se nessuna clausola e' stata letta, la lettura per clausole non ha
     * aggiunto niente: si lascia la parola alla risposta del turno intero
     * (che sapra' murare a modo suo, o compensare). Rivendica solo chi ha
     * letto qualcosa. */
    if (!read) {
        p0_trace(b, "read.compound", "no clause read: declining (out=«%.60s»)\n", out);
        { char (*now)[KB_TERM_LEN] = NULL; size_t nn = 0;
          const char *oq[2] = { NULL, "gap_offer" };
          if (kb_match_all(b->kb, "open_issue", oq, 2, &now, &nn))
              for (size_t i = 0; i < nn; i++) {
                  int had = 0;
                  for (size_t k = 0; k < npg && !had; k++) if (!strcmp(now[i], pg[k])) had = 1;
                  if (!had) board_close_id(b, now[i]);
              }
          free(now); }
        free(pg);
        snprintf(b->last_reply, sizeof b->last_reply, "%s", saved_reply);
        snprintf(b->last_module, sizeof b->last_module, "%s", saved_module);
        b->fallbacks = saved_fallbacks;
        return 0;
    }
    free(pg);
    /* Le clausole hanno ripubblicato il frame del turno una per una: le cue
     * che restano sono quelle dell'ultima. Il turno che si sta chiudendo e'
     * quello composto, e chi lo ispeziona dopo («why that way?», i cricchetti)
     * deve trovare la SUA lettura. */
    kb_retract_pred(b->kb, "turn_cue");
    kb_set_origin(b->kb, KB_REFLECTIVE);
    turn_publish_cues(b, b->active_turn_norm && *b->active_turn_norm ? b->active_turn_norm : input);
    kb_set_origin(b->kb, KB_SESSION);
    if (!composed[0]) return 0;
    put(composed, out, out_size);
    return 1;
}

/* gen506d — LA DISAMBIGUAZIONE E' UN PROCESSO DELLA KB.
 *
 * F.: «la disambiguazione deve essere sempre un processo della KB, in modo
 * che possa insegnare a parrot0 cose del tipo "da adesso in poi quando devi
 * disambiguare mostrami le opzioni in una tabella markdown"». Quindi: le
 * opzioni sono fatti (`disambiguation_option/3`), lo stile e' un fatto che
 * una lezione di condotta cambia (`disambiguation_style/1` via
 * `conduct_lesson1`), e la resa di ogni riga e della testata sono template
 * KB scelti PER NOME dallo stile (`disambiguation_item_<stile>`,
 * `disambiguation_head_<stile>`). Il C qui non sa che cosa sia una tabella:
 * concatena righe. Uno stile nuovo domani = tre righe di KB, nessun C. */
static int disambiguation_render(Brain *b, const char *topic, char *out, size_t out_size) {
    if (!b || !b->kb || !topic || !out || out_size == 0) return 0;
    out[0] = '\0';
    char st[1][KB_TERM_LEN];
    const char *sq[1] = { NULL };
    char style[KB_TERM_LEN] = "list";
    if (kb_match(b->kb, "disambiguation_style_effective", sq, 1, st, 1) == 1)
        snprintf(style, sizeof style, "%s", kb_dequote(st[0]));
    char head_t[80], item_t[80];
    snprintf(head_t, sizeof head_t, "disambiguation_head_%s", style);
    snprintf(item_t, sizeof item_t, "disambiguation_item_%s", style);
    size_t o = 0;
    char head[256] = "";
    if (kb_response_slots(b, head_t, NULL, 0, head, sizeof head) && head[0])
        o += (size_t)snprintf(out + o, out_size - o, "%s", head);
    int n = 0;
    for (int i = 1; i <= 8 && o + 2 < out_size; i++) {
        char nstr[8]; snprintf(nstr, sizeof nstr, "%d", i);
        char tv[1][KB_TERM_LEN];
        const char *oq[3] = { topic, nstr, NULL };
        if (kb_match(b->kb, "disambiguation_option", oq, 3, tv, 1) != 1) break;
        char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", tv[0]);
        const char *title = kb_dequote(tb);
        const KbResponseSlot sl[] = { { "n", nstr }, { "option", title } };
        char line[300];
        if (!kb_response_slots(b, item_t, sl, 2, line, sizeof line) || !line[0])
            snprintf(line, sizeof line, "- %s", title);
        o += (size_t)snprintf(out + o, out_size - o, "%s%s", o ? "\n" : "", line);
        n++;
    }
    return n;
}

/* Che cosa si e' trovato l'ultima volta che si e' cercato: un fatto, cosi'
 * «cosa hai trovato?» ha una risposta e non un «Non capisco». */
static void acquisition_note(Brain *b, const char *topic, const char *kind, const char *text) {
    if (!b || !b->kb || !topic) return;
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_SESSION);
    kb_retract_pred(b->kb, "last_acquisition");
    char tcopy[KB_TERM_LEN];
    snprintf(tcopy, sizeof tcopy, "%.*s", (int)(sizeof tcopy - 4), text ? text : "");
    for (char *c = tcopy; *c; c++) if (*c == '"') *c = '\'';
    char qt[KB_TERM_LEN + 4];
    snprintf(qt, sizeof qt, "\"%s\"", tcopy);
    const char *a[3] = { topic, kind, qt };
    kb_assert(b->kb, "last_acquisition", a, 3);
    kb_set_origin(b->kb, prev);
}

/* gen506d — L'ACQUISIZIONE CONFERMATA, in un posto solo: la usano il «si'» a
 * un'offerta e la scelta di un significato dopo una disambiguazione. Torna 1
 * se `out` contiene una risposta completa. Il corpo e' quello che stava
 * inline nel dispatch (gen335k..gen505y), piu' il bivio della disambiguazione
 * e la nota di cio' che si e' trovato. */
static int acquire_and_report(Brain *b, const char *topic, const char *stored_q,
                              const char *input, char *out, size_t out_size) {
    /* la chiave si legge con gli underscore («programmable_logic_controller»),
     * la persona la sente con gli spazi. */
    char shown[KB_TERM_LEN]; snprintf(shown, sizeof shown, "%s", topic);
    for (char *c = shown; *c; c++) if (*c == '_') *c = ' ';
    {
        const KbResponseSlot slots[] = { {"topic", shown} };
        kb_response_slots(b, "gap_looking_up", slots, 1, out, out_size);
    }
    char def[512] = "";
    /* gen335k: on user confirmation, try Wikipedia fetch first.
     * acquire_knowledge only uses local sources — the network
     * step is gated behind the user's explicit "si". */
    int got = acquire_knowledge(b, topic, def, sizeof def);   /* 2 = gia' noto */
    size_t ol = strlen(out);
    /* gen505y — l'esecutore dell'azione `read_topic`: providers,
     * rete e memoria profonda stanno in network_acquire, che legge
     * la KB per ognuna di queste cose (kb/core/network.p0). */
    int nf_prose = 0;
    if (got != 2) {
        int na = network_acquire(b, topic, def, sizeof def, &nf_prose);   /* 3 = disambigua */
        if (na) got = na;
    }
    /* gen512 — QUANDO LA PAROLA DETTA NON TROVA NIENTE, SI PROVANO LE SUE
     * FORME CERCABILI (`search_candidate/2`, morphology.p0): il lemma
     * («velenosi» -> «velenoso») e la base da cui l'aggettivo deriva
     * («velenoso» -> «veleno»). Quali forme, e in che ordine, e' KB; qui si
     * provano soltanto, e il resoconto dice che cosa e' stato cercato davvero. */
    char eff_topic[KB_TERM_LEN]; snprintf(eff_topic, sizeof eff_topic, "%s", topic);
    if (!got) {
        char (*cands)[KB_TERM_LEN] = NULL; size_t nc = 0;
        const char *cq[2] = { topic, NULL };
        if (kb_match_all(b->kb, "search_candidate", cq, 2, &cands, &nc)) {
            for (size_t ci = 0; ci < nc && !got; ci++) {
                char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", kb_dequote(cands[ci]));
                if (!cb[0] || !strcmp(cb, topic)) continue;
                p0_trace(b, "read.acquire", "candidate «%s»\n", cb);
                def[0] = '\0'; nf_prose = 0;
                int g2 = acquire_knowledge(b, cb, def, sizeof def);
                if (g2 != 2) {
                    int na2 = network_acquire(b, cb, def, sizeof def, &nf_prose);
                    if (na2) g2 = na2;
                }
                if (g2) {
                    got = g2; snprintf(eff_topic, sizeof eff_topic, "%s", cb);
                    /* il legame trovato e' conoscenza: la seconda volta
                     * «velenosi» si legge sotto «veleno» senza cercare
                     * (`search_found_as/2`, seguito da `word_meaning/2`) */
                    int po = kb_origin(b->kb);
                    kb_set_origin(b->kb, KB_SESSION);
                    const char *fa2[2] = { topic, cb };
                    kb_assert(b->kb, "search_found_as", fa2, 2);
                    kb_set_origin(b->kb, po);
                }
            }
        }
        free(cands);
        if (got && strcmp(eff_topic, topic)) {
            snprintf(shown, sizeof shown, "%s", eff_topic);
            for (char *c = shown; *c; c++) if (*c == '_') *c = ' ';
            const KbResponseSlot slots2[] = { {"topic", shown} };
            kb_response_slots(b, "gap_looking_up", slots2, 1, out, out_size);
            ol = strlen(out);
        }
    }
    topic = eff_topic;
    if (got == 3) {
        char options[1024] = "";
        disambiguation_render(b, topic, options, sizeof options);
        char msg[1400];
        const KbResponseSlot sl[] = { {"topic", shown}, {"options", options} };
        if (kb_response_slots(b, "acquisition_disambiguates", sl, 2, msg, sizeof msg))
            put(msg, out, out_size);
        acquisition_note(b, topic, "disambiguation", "");
        conv_log(b, input, out);
        return 1;
    }
    if (!got) {
        /* gen335e: mark this topic as failed so not_understood
         * won't re-offer the same gap on re-dispatch. */
        const char *fa[] = { topic };
        kb_assert(b->kb, "pending_gap_failed", fa, 1);
    }
    /* gen335g: after a successful acquire, also extract structured
     * facts from the page prose (extract_page_facts). This gives
     * the full pipeline: download → learn concept → extract facts. */
    int nf = nf_prose;
    if (got && !nf_prose) {
        char facts[512] = "";
        nf = extract_page_facts(b, topic, facts, sizeof facts);
    }
    /* Re-dispatch the original question through dispatch_one
     * (NOT brain_respond — that would recurse and corrupt state).
     * dispatch_one normalizes+canonicalizes and walks the registry. */
    char re_ans[1024] = "";
    /* L4 (30 settembre 2026) — LA DOMANDA RIDETTA HA LA SUA IR. Senza
     * ripubblicarla, i lettori giudicavano il testo ridetto con la IR del turno
     * «si'»: «Oh, that's a clever twist!» → «sure» → «Learned: oh is a clever.»
     * (la porta della classe non vedeva il `ref(that)` che blocca). Si
     * pubblica soltanto: la risposta del lead si scarta. */
    if (stored_q && stored_q[0]) {
        static char scratch[P0_TURN_MAX];
        char qnorm[P0_TURN_MAX];
        normalize(stored_q, qnorm, sizeof qnorm);
        universal_turn_lead(b, qnorm, stored_q, scratch, sizeof scratch);
    }
    int re_ok = stored_q && stored_q[0] ? dispatch_one(b, stored_q, re_ans, sizeof re_ans) : 0;
    /* gen512 (settimo giro): la domanda ridetta che ora risponde CON la
     * definizione trovata («cosa vuol dire velenosi» -> «velenosi» vuol dire:
     * … Un veleno e'…) la sostituisce: dirle entrambe ripeteva la frase. */
    int re_has_def = re_ok && re_ans[0] && def[0] && strstr(re_ans, def) != NULL;

    /* gen396: acknowledgement, then the ANSWER, then the bookkeeping.
     * gen505y: si e' appena LETTO — la definizione letta viene prima,
     * e la risposta alla domanda, se c'e' ed e' un'altra cosa, dopo. */
    if (re_has_def)
        snprintf(out + ol, out_size - ol, " %s", re_ans);
    else if (nf_prose > 0 && def[0]) {
        snprintf(out + ol, out_size - ol, " %s", def);
        if (re_ok && re_ans[0] && strcmp(re_ans, def) != 0 && !strstr(re_ans, "look it up")) {
            size_t o2 = strlen(out);
            snprintf(out + o2, out_size - o2, " %s", re_ans);
        }
    } else if (re_ok && re_ans[0])
        snprintf(out + ol, out_size - ol, " %s", re_ans);
    else if (got && def[0])
        snprintf(out + ol, out_size - ol, " %s", def);
    else {
        char tail[64];
        kb_response_slots(b, got ? "gap_done" : "gap_not_found",
                          NULL, 0, tail, sizeof tail);
        snprintf(out + ol, out_size - ol, "%s", tail);
    }
    if (nf > 0) {
        char fstr[16]; snprintf(fstr, sizeof fstr, "%d", nf);
        char tail[64];
        const KbResponseSlot fslots[] = { {"count", fstr} };
        kb_response_slots(b, "gap_extracted", fslots, 1, tail, sizeof tail);
        ol = strlen(out);
        snprintf(out + ol, out_size - ol, "%s", tail);
    }
    acquisition_note(b, topic, got ? "definition" : "none", def);
    if (re_ok || got) {
        conv_log(b, input, out);
        return 1;
    }
    /* gen512 — un'offerta ACCETTATA che non trova niente lo DICE, e offre la
     * lezione (`acquisition_nothing_found`). Prima si restituiva 0 e il «si»
     * cadeva nel registro: «Ricevuto — che cosa vuoi fare?». */
    {
        char sh[KB_TERM_LEN]; snprintf(sh, sizeof sh, "%s", topic);
        for (char *c = sh; *c; c++) if (*c == '_') *c = ' ';
        const KbResponseSlot nsl[] = { {"topic", sh} };
        if (kb_response_slots(b, "acquisition_nothing_found", nsl, 1, out, out_size)) {
            conv_log(b, input, out);
            return 1;
        }
    }
    return 0;
}

/* gen506f — L'OFFERTA APERTA RACCOGLIE IL TURNO NON RIVENDICATO.
 *
 * «Vuoi che cerchi?» e' una domanda aperta; «una panoramica generale» detta
 * subito dopo non e' un turno da capire da zero, e' una risposta a quella
 * domanda. Se nessuna facolta' l'ha servita e la KB non vi legge un dissenso,
 * e la politica (`offer_unclaimed_turn(accept)`, insegnabile) lo consente,
 * l'offerta si accetta: la stessa acquisizione del «si'» esplicito. */
/* ── 18 settembre 2026 — LA PORTA SOTTILE PER GLI STADI PRE-REGISTRO ─────────
 *
 * F.: «il furto e' il segnale di un modulo che non sta usando la comprensione
 * universale … un problema cognitivo, non un incidente». Le due passate del
 * dispatch (module_claim_right/2, kb/core/module-review.p0) valevano solo per
 * le facolta' del registro; `semantic_lead`, `analysis_plan` e `analysis_family`
 * rivendicano QUI, prima del registro, e nessuna review li toccava — sul piolo
 * 340 della scala della prosa erano 4 dei 6 furti misurati. Ora uno stadio
 * legge il proprio titolo come chiunque altro: se e' `fallback` non rivendica
 * qui e riprova soltanto nella seconda passata, dopo che tutte le facolta' con
 * titolo hanno rinunciato. Nessuna parola nel C: il titolo e' un fatto della
 * review, e si toglie o si rende scrivendola. */
static int p0_stage_demoted(Brain *b, const char *stage) {
    if (!b || !b->kb || !stage) return 0;
    const char *q[2] = { stage, "fallback" };
    return kb_query(b->kb, "module_claim_right", q, 2);
}

static int pending_offer_fallthrough(Brain *b, const char *input, char *out, size_t out_size) {
    if (!b || !b->kb) return 0;
    /* gen506h (dialogica L4): una domanda nuova non e' catturata da una
     * questione aperta che non indirizza; la politica e' KB. */
    {
        const char *kq[1] = { "any" };
        if (!kb_query(b->kb, "unclaimed_turn_captured", kq, 1)) return 0;
    }
    /* Sotto una DISAMBIGUAZIONE aperta il turno non rivendicato non sceglie
     * niente: si ripete la domanda con le opzioni, non «Non capisco». */
    {
        char pd[1][KB_TERM_LEN];
        const char *pq[2] = { "choice", NULL };   /* gen506i: la massima del genere (issues.p0 §3) */
        if (kb_match(b->kb, "max_qud_topic", pq, 2, pd, 1) > 0) {
            char topic[KB_TERM_LEN]; snprintf(topic, sizeof topic, "%s", kb_dequote(pd[0]));
            for (char *c = topic; *c; c++) if (*c == '_') *c = ' ';
            char options[1024] = "";
            disambiguation_render(b, kb_dequote(pd[0]), options, sizeof options);
            const KbResponseSlot sl[] = { {"topic", topic}, {"options", options} };
            char msg[1400];
            if (options[0] && kb_response_slots(b, "acquisition_report_disambiguation", sl, 2, msg, sizeof msg)) {
                put(msg, out, out_size);
                conv_log(b, input, out);
                return 1;
            }
        }
    }
    const char *pol[1] = { "accept" };
    if (!kb_query(b->kb, "offer_unclaimed_turn", pol, 1)) return 0;
    char gtopics[1][KB_TERM_LEN];
    const char *gq[2] = { "gap_offer", NULL };   /* gen506i: la massima del genere */
    if (kb_match(b->kb, "max_qud_topic", gq, 2, gtopics, 1) <= 0) return 0;
    const char *ref[2] = { "current_turn", "refuse" };
    if (kb_query(b->kb, "offer_resolution", ref, 2)) return 0;
    char topic[KB_TERM_LEN];
    snprintf(topic, sizeof topic, "%s", kb_dequote(gtopics[0]));
    char stored_q[256] = "";
    {
        char sq_hit[1][KB_TERM_LEN];
        char cid[KB_TERM_LEN]; board_issue_id("gap_offer", topic, cid, sizeof cid);
        const char *sqq[] = { cid, NULL };
        if (kb_match(b->kb, "issue_question", sqq, 2, sq_hit, 1) > 0)
            snprintf(stored_q, sizeof stored_q, "%s", kb_dequote(sq_hit[0]));
    }
    board_close(b, "gap_offer", topic);
    return acquire_and_report(b, topic, stored_q[0] ? stored_q : input, input, out, out_size);
}

/* L3/I2 — COPIARE UNO SCOPE, seguendo una lista di predicati dichiarata in KB
 * (`List(Predicato, Arita')`). Nata da `session_archive_turn` (la lista e'
 * `turn_scoped/2`); la usa anche il lettore composto per restituire al turno
 * esterno la sua struttura (`outer_turn_structure/2`, input-structure.p0). */
static void scope_copy(Brain *b, const char *from, const char *to, const char *list_pred) {
    char (*preds)[KB_TERM_LEN] = NULL; size_t np = 0;
    const char *pq[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, list_pred, pq, 2, &preds, &np)) { free(preds); return; }
    for (size_t i = 0; i < np; i++) {
        char pred[KB_TERM_LEN]; snprintf(pred, sizeof pred, "%s", kb_dequote(preds[i]));
        char ar[1][KB_TERM_LEN]; const char *aq[2] = { preds[i], NULL };
        if (kb_match(b->kb, list_pred, aq, 2, ar, 1) != 1) continue;
        long arity = strtol(kb_dequote(ar[0]), NULL, 10);
        if (arity < 2 || arity > 4) continue;
        /* le righe di current_turn: si enumerano per slot, dal secondo in poi */
        char (*a1)[KB_TERM_LEN] = NULL; size_t n1 = 0;
        const char *q1[4] = { from, NULL, NULL, NULL };
        if (!kb_match_all(b->kb, pred, q1, (size_t)arity, &a1, &n1)) { free(a1); continue; }
        for (size_t k = 0; k < n1 && k < 512; k++) {
            if (arity == 2) {
                const char *row[2] = { to, a1[k] };
                kb_assert(b->kb, pred, row, 2);
                continue;
            }
            char (*a2)[KB_TERM_LEN] = NULL; size_t n2 = 0;
            const char *q2[4] = { from, a1[k], NULL, NULL };
            if (!kb_match_all(b->kb, pred, q2, (size_t)arity, &a2, &n2)) { free(a2); continue; }
            for (size_t m = 0; m < n2 && m < 64; m++) {
                if (arity == 3) {
                    const char *row[3] = { to, a1[k], a2[m] };
                    kb_assert(b->kb, pred, row, 3);
                    continue;
                }
                char (*a3)[KB_TERM_LEN] = NULL; size_t n3 = 0;
                const char *q3[4] = { from, a1[k], a2[m], NULL };
                if (!kb_match_all(b->kb, pred, q3, 4, &a3, &n3)) { free(a3); continue; }
                for (size_t r = 0; r < n3 && r < 16; r++) {
                    const char *row[4] = { to, a1[k], a2[m], a3[r] };
                    kb_assert(b->kb, pred, row, 4);
                }
                free(a3);
            }
            free(a2);
        }
        free(a1);
    }
    free(preds);
}

/* e ritirare le righe di uno scope per gli stessi predicati */
static void scope_clear(Brain *b, const char *scope, const char *list_pred) {
    char (*preds)[KB_TERM_LEN] = NULL; size_t np = 0;
    const char *pq[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, list_pred, pq, 2, &preds, &np)) { free(preds); return; }
    for (size_t i = 0; i < np; i++) {
        char pred[KB_TERM_LEN]; snprintf(pred, sizeof pred, "%s", kb_dequote(preds[i]));
        char ar[1][KB_TERM_LEN]; const char *aq[2] = { preds[i], NULL };
        if (kb_match(b->kb, list_pred, aq, 2, ar, 1) != 1) continue;
        long arity = strtol(kb_dequote(ar[0]), NULL, 10);
        if (arity < 2 || arity > 4) continue;
        const char *q[4] = { scope, NULL, NULL, NULL };
        kb_retract_match(b->kb, pred, q, (size_t)arity);
    }
    free(preds);
}

/* Azzerare un fatto di turno senza toccare i turni archiviati: si ritirano le
 * righe il cui scope non e' citato da `turn_archived/2`. Chi resti archiviato
 * lo decide la KB (`turn_expired/1`); qui solo scope. */
static void turn_fact_reset(Brain *b, const char *pred) {
    char (*sc)[KB_TERM_LEN] = NULL; size_t n = 0;
    const char *q[2] = { NULL, NULL };
    if (!kb_match_all(b->kb, pred, q, 2, &sc, &n)) { free(sc); return; }
    for (size_t i = 0; i < n; i++) {
        const char *aq[2] = { sc[i], NULL }; char seen[1][KB_TERM_LEN];
        if (kb_match(b->kb, "turn_archived", aq, 2, seen, 1) > 0) continue;
        kb_retract_match(b->kb, pred, (const char *[]){ sc[i], NULL }, 2);
    }
    free(sc);
}

/* gen506h — LA SESSIONE E' IL PROMPT (discourse.p0 §6).
 *
 * A inizio turno, prima che i fatti di `current_turn` vengano azzerati, si
 * spostano sotto `turn_N` (N = il turno appena finito): quali predicati siano
 * di turno e' KB (`turn_scoped/2`), e quali turni restino lo dice la KB
 * (`turn_expired/1`, gen506j). Il C sposta e ritira scope: non sa che cosa
 * contengano ne' perche' restino. */
static void session_archive_turn(Brain *b) {
    if (!b || !b->kb || b->turns < 2) return;
    /* 15 novembre 2026 — LO STESSO OROLOGIO CHE LA KB LEGGE. Lo scope prendeva
     * il nome da `b->turns` e la KB legge `turn_counter` = turns + turn_base
     * (l'orologio portato da una sessione salvata, `clock_top/1`): nella KB
     * viva `previous_turn` puntava a `turn_151` mentre l'archivio scriveva
     * `turn_1`, ogni turno scadeva subito (la recenza lo vedeva vecchio di
     * 150 turni) e nessuna regola a due turni poteva tenere. Era verde solo
     * dove l'orologio parte da zero. Due percorsi, un oggetto: il numero. */
    unsigned long done = b->turns - 1 + b->turn_base;
    char scope[32]; snprintf(scope, sizeof scope, "turn_%lu", done);
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    scope_copy(b, "current_turn", scope, "turn_scoped");
    /* gen506j — CHI CADE LO DICE LA KB (discourse.p0 §6). Il motore pubblica
     * che cosa ha archiviato (`turn_archived(turn_N, N)`) e ritira cio' che la
     * conoscenza dichiara scaduto (`turn_expired/1`): un turno resta finche'
     * una RAGIONE lo cita — una questione aperta nata li', l'ultima mossa, la
     * recenza come costo dichiarato. Qui non c'e' piu' un `done - finestra`:
     * il numero non e' una decisione del C (critica di F., dialogica §1bis). */
    { char n[24]; snprintf(n, sizeof n, "%lu", done);
      kb_assert(b->kb, "turn_archived", (const char *[]){ scope, n }, 2); }
    { char (*ex)[KB_TERM_LEN] = NULL; size_t nx = 0;
      const char *xq[1] = { NULL };
      if (kb_match_all(b->kb, "turn_expired", xq, 1, &ex, &nx))
          for (size_t x = 0; x < nx; x++) {
              scope_clear(b, ex[x], "turn_scoped");
              kb_retract_match(b->kb, "turn_archived", (const char *[]){ ex[x], NULL }, 2);
          }
      free(ex); }
    kb_set_origin(b->kb, prev);
}

/* gen507 — QUELLO CHE UN'APERTURA DICE NON DEVE PERDERSI CON L'APERTURA.
 *
 * «correction: zelnik is green» dice due cose: una frase, e che quella frase
 * SOSTITUISCE invece di aggiungere. La prima arriva ai lettori — l'apertura
 * viene sbucciata perche' la frase si possa leggere; la seconda si perdeva, e
 * il lettore degli attributi non poteva distinguere una correzione da una
 * contraddizione: teneva entrambi i valori e ne taceva uno.
 *
 * Il turno si guarda una volta sola, intero, prima di qualunque lettura.
 * L'annuncio diventa un fatto di sessione che ogni lettore legge senza sapere
 * quali parole lo abbiano portato — e non si toglie qui: un turno viene
 * ridispacciato piu' volte (una clausola per volta, o sbucciato), e le passate
 * successive non portano piu' l'annuncio. A toglierlo e' la chiusura del
 * turno. Quali parole annuncino una correzione resta conoscenza. */
static void turn_note_correction(Brain *b, const char *input) {
    if (!b || !b->kb || !input) return;
    /* L'annuncio si lega al NUMERO del turno, non alla parola «current_turn»:
     * un turno viene ridispacciato piu' volte (una clausola per volta, o
     * sbucciato dell'apertura che portava proprio l'annuncio) e la
     * bookkeeping del turno rifa' la sua pulizia a ogni rientro. Legandolo
     * all'orologio, il fatto sopravvive alle passate interne e scade da solo
     * quando l'orologio avanza. */
    char nb[1][KB_TERM_LEN];
    const char *nq[1] = { NULL };
    if (kb_match(b->kb, "turn_counter", nq, 1, nb, 1) != 1) return;
    char turnno[KB_TERM_LEN]; snprintf(turnno, sizeof turnno, "%s", nb[0]);
    const char *ta[1] = { kb_dequote(turnno) };
    if (kb_query(b->kb, "turn_correction", ta, 1)) return;
    int now = 0;
    char (*cues)[KB_TERM_LEN] = NULL; size_t ncue = 0;
    const char *cq[1] = { NULL };
    if (kb_match_all(b->kb, "correction_cue", cq, 1, &cues, &ncue)) {
        for (size_t i = 0; i < ncue && !now; i++) {
            char cb[KB_TERM_LEN]; snprintf(cb, sizeof cb, "%s", cues[i]);
            const char *cd = kb_dequote(cb);
            if (*cd && strstr(input, cd)) now = 1;
        }
    }
    free(cues);
    if (!now) return;
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_SESSION);
    kb_assert(b->kb, "turn_correction", ta, 1);
    kb_set_origin(b->kb, prev);
}

/* RI-018 (23 settembre 2026) — E UNA DOMANDA A CUI LA LETTURA SA RISPONDERE E'
 * UN FATTO DEL TURNO. «What is the operating voltage of a USB port?» legava
 * «@O is the operating voltage of @S» e il valore c'era, ma il frasario
 * prendeva il turno prima e rispondeva con la definizione del sistema
 * operativo. La prova e' la STESSA via che risponderebbe (a secco, in un
 * buffer); chi cede a questa lettura lo dice la KB (`turn_frame_answer/2`).
 * Solo se il turno ha la faccia di una domanda — una parola interrogativa in
 * testa (`question_word/1`) o il «?» — perche' la prova costa una lettura
 * intera.
 *
 * RI-020 (24 settembre 2026): una funzione sola, perche' si chiede due volte —
 * sul testo detto e, se differisce, sul testo CANONIZZATO. «What's the freezing
 * point of mercury?» non si legge prima della canonizzazione («what's» diventa
 * «what is» dopo), e la risposta pubblicata era quella di un testo che nessuna
 * facolta' vedeva: il frasario non cedeva e rispondeva sull'acqua. */
static void p0_publish_frame_answer(Brain *b, const char *text) {
    if (!b || !b->kb || !text) return;
    const char *aq[3] = { "current_turn", "answerable_question", "frame" };
    if (kb_query(b->kb, "turn_reading", aq, 3)) return;
    size_t rl = strlen(text);
    char qbuf[400];
    if (rl == 0 || rl >= sizeof qbuf) return;
    memcpy(qbuf, text, rl + 1);
    char *qw[64]; size_t qn = split_words(qbuf, qw, 64);
    int looks_question = text[rl - 1] == '?';
    if (!looks_question && qn > 0) {
        char fb[KB_TERM_LEN]; snprintf(fb, sizeof fb, "%s", qw[0]);
        const char *fq[1] = { strip_edge_punct(fb) };
        looks_question = kb_query(b->kb, "question_word", fq, 1);
    }
    if (qn < 3 || !looks_question) return;
    char dry[512]; dry[0] = '\0';
    int dr = p0_try_extract_frames_only(b, qw, qn, text, dry, sizeof dry, 0, 1);
    if (dr != 1) {
        p0_trace(b, "read.turn", "the frame reader cannot answer «%s» (%d)", text, dr);
        return;
    }
    p0_trace(b, "read.turn", "the frame reader can answer «%s»: %.120s", text, dry);
    int prev = kb_origin(b->kb);
    kb_set_origin(b->kb, KB_REFLECTIVE);
    kb_assert(b->kb, "turn_reading", aq, 3);
    kb_set_origin(b->kb, prev);
}

static size_t brain_respond_dispatch(Brain *b, const char *input, char *out, size_t out_size) {
    if (out_size == 0) return 0;
    /* L3/I1 — il referente che un modulo risolve IN QUESTO turno (vedi in coda) */
    char last_entity_at_start[sizeof b->last_entity];
    snprintf(last_entity_at_start, sizeof last_entity_at_start, "%s",
             b && b->has_last_entity ? b->last_entity : "");
    if (b) {
        /* gen505y — IL TURNO PRECEDENTE E' UN FATTO DI OGNI USCITA. `last_input_raw`
         * veniva scritto solo in coda al ciclo del registro: un turno risposto dal
         * producer universale o da un resolver non diventava mai «quello di prima»,
         * e «piu' precisamente» dopo «dove si trova malta» non sapeva di che cosa
         * si parlava. Si promuove all'INGRESSO, per tutte le vie. */
        if (b->cur_input_raw[0]) {
            snprintf(b->last_input_raw, sizeof b->last_input_raw, "%s", b->cur_input_raw);
            b->has_last_input = 1;
        }
        snprintf(b->cur_input_raw, sizeof b->cur_input_raw, "%s", input ? input : "");
        if (b->turns == 0) {
            b->turn_base = 0;
            if (b->kb) {
                char top[1][KB_TERM_LEN];
                const char *tq[1] = { NULL };
                if (kb_match(b->kb, "clock_top", tq, 1, top, 1) == 1)
                    b->turn_base = strtoul(top[0], NULL, 10);
            }
            b->start_time = time(NULL);
            if (timespec_get(&b->start_ts, TIME_UTC) == TIME_UTC)
                b->has_start_ts = 1;
        }
        /* 15 novembre 2026 — UNA RILETTURA NON E' UNA MOSSA DEL DIALOGO. Un
         * turno annidato (`reread`, una clausola ridetta) faceva avanzare
         * l'orologio della sessione e archiviava sotto turn_N il turno esterno
         * A META' (con l'input del turno prima ancora addosso): `previous_turn`
         * dopo una rilettura puntava a un mezzo turno, e cio' che il turno
         * esterno annotava col proprio numero non ritrovava piu' il suo scope.
         * L'orologio e l'archivio sono del turno che l'interlocutore ha detto;
         * gli azzeramenti qui sotto restano di ogni lettura. */
        int dialogue_turn = b->respond_depth <= 1;
        if (dialogue_turn) b->turns++;
        b->turn_frame[0] = '\0';   /* gen363: provenance is per-turn */
        /* gen434 — LO STATO DEL TURNO E' UN FATTO, e i fatti di turno si
         * azzerano qui, prima di tutto: e' l'unico punto che ogni turno
         * attraversa. La specie della lacuna non e' piu' decisa dal C — si
         * DERIVA da questi tre (`kb/core/gap-kinds.p0`), e una specie nuova
         * domani e' una regola, non un ramo. */
        /* gen506i — UN OROLOGIO SOLO. `turn_counter/1` (discourse.p0) era un
         * contabile KB che scattava a meta' turno — DOPO che altri contabili
         * avevano gia' letto il valore vecchio — accanto a `b->turns`, che da'
         * il nome agli scope turn_N: due orologi, e le questioni nascevano con
         * un'origine sbagliata di uno (misurato: issue_turn 0 al turno 1). Il
         * motore ha un solo contatore e lo pubblica all'ingresso del turno; la
         * KB lo legge (previous_turn, exchange_turn, issue_turn), non lo tiene. */
        if (b->kb && dialogue_turn) {
            char n[24]; snprintf(n, sizeof n, "%lu", b->turns + b->turn_base);
            int prev = kb_origin(b->kb);
            kb_set_origin(b->kb, KB_REFLECTIVE);
            kb_retract_pred(b->kb, "turn_counter");
            kb_assert(b->kb, "turn_counter", (const char *[]){ n }, 1);
            kb_set_paradox_turn(b->kb, b->turns + b->turn_base);   /* §25.3: data del registro */
            /* L4 0-bis: ogni turno parte dal mondo — ma una frase riletta
             * come turno annidato resta nel mondo di chi l'ha aperta (la
             * clausola di «Marco thinks that …» accade nel mondo di Marco) */
            if (b->respond_depth <= 1) kb_set_context(b->kb, NULL);
            kb_set_origin(b->kb, prev);
        }
        /* gen506h: il turno finito resta, sotto turn_N; gen506j: chi cade lo
         * dice la KB, con l'orologio gia' sul turno nuovo. */
        if (b->kb && dialogue_turn) session_archive_turn(b);
        if (b->kb) {
            /* L'esito, il tema, la facolta' e il registro sono dichiarati di
             * turno (`turn_scoped/2`) e appena archiviati sotto turn_N: qui si
             * azzera cio' che NON e' un turno archiviato (il turno corrente e
             * gli scope di clausola), non la memoria appena scritta. Prima il
             * ritiro prendeva l'intero predicato, e «il turno prima era una
             * domanda risolta?» non aveva dove leggersi. */
            turn_fact_reset(b, "turn_outcome");
            turn_fact_reset(b, "turn_topic");
            turn_fact_reset(b, "turn_module");
            turn_fact_reset(b, "turn_register");
            kb_retract_pred(b->kb, "turn_surface_repair");
            kb_retract_pred(b->kb, "turn_focus");
            kb_retract_pred(b->kb, "turn_focus_input");
            kb_retract_pred(b->kb, "turn_focus_rejected");
            kb_retract_pred(b->kb, "turn_class_read");
            kb_retract_pred(b->kb, "turn_asked_phrase");
            kb_retract_pred(b->kb, "saturated_read");
            /* 26 settembre 2026 — e quelli che la KB dichiara di turno
             * (`turn_reset/1`): l'elenco qui sopra resta, ma uno nuovo si
             * aggiunge con una riga di .p0, senza ricompilare. */
            { char (*tr)[KB_TERM_LEN] = NULL; size_t ntr = 0;
              const char *trq[1] = { NULL };
              if (kb_match_all(b->kb, "turn_reset", trq, 1, &tr, &ntr))
                  for (size_t k = 0; k < ntr; k++) {
                      char tb[KB_TERM_LEN]; snprintf(tb, sizeof tb, "%s", tr[k]);
                      kb_retract_pred(b->kb, kb_dequote(tb));
                  }
              free(tr); }
        }
    }
    /* …e si posa qui, sul turno INTERO, prima di qualunque lettura: le passate
     * successive lo vedranno gia' posato anche quando l'apertura che lo portava
     * e' stata sbucciata. */
    turn_note_correction(b, input);

    /* ⛔ gen513 — IL TURNO NON E' PIU' LUNGO DI 255 BYTE, E LA PROSA SI'.
     *
     * Il TODO stava scritto qui accanto dal gen506 («canon[256] tronca la prosa
     * lunga prima del dispatch») e la scala della prosa gli ha dato una misura:
     * la stessa frase si legge DA SOLA e si perde DENTRO IL PARAGRAFO —
     *
     *     «A mangrove is a shrub or tree that grows mainly in coastal water.»
     *       da sola          ->  Learned: mangrove is a shrub.
     *       nel paragrafo    ->  «I don't know much about mangrove yet»
     *
     * perche' a 255 byte il paragrafo arrivava mozzato e nessuna facolta'
     * riconosceva piu' niente. Un lead di enciclopedia sta fra 600 e 2000 byte:
     * `P0_TURN_MAX` e' quella misura, e i buffer del turno la seguono tutti e
     * tre (qui, la canonicalizzazione qui sotto, e `dispatch_one` per le
     * clausole). Restano sulla pila e restano limitati — un turno illimitato
     * non e' un obiettivo — ma il limite ora e' quello della PROSA, non quello
     * di una riga di chat. */
    char norm[P0_TURN_MAX];
    normalize(input, norm, sizeof norm);

    /* gen240 (universal-comprehension): record the CURRENT conversation language as
     * a session KB fact (current_language/1), so replies can be localized and the
     * language is itself queryable — never a C variable. Detected from the raw
     * normalized turn (before canonicalization folds Italian into English).
     * gen511: soltanto il turno piu' esterno; uno annidato non la sposta. */
    if (b->respond_depth <= 1) detect_set_language(b, norm);

    /* ── UN TURNO CHE LEGA UN FRAME DICHIARATIVO E' UN'ASSERZIONE ───────────
     *
     * La forza del turno aveva gia' `question` e `directive`, e l'asserzione era
     * dichiarata NON marcabile: «e' cio' che resta quando nessuna forza e'
     * marcata… marcarla richiederebbe di enumerare la lingua intera».
     *
     * Vero per le CUE, falso per la STRUTTURA. La matrice F03 lo ha misurato:
     *
     *     He reviewed the draft   ->  Luca.          (risponde invece di imparare)
     *     Luca reviewed it        ->  Draft.
     *
     * Un'asserzione ordinaria riceveva una risposta, perche' `answer_frame`
     * rivendicava un turno con cui nessuno le stava chiedendo niente — il turno
     * rubato del §1 di generation-kb-first.md, su un'altra facolta'.
     *
     * La lettura che mancava non e' una cue: e' che il turno LEGA un frame
     * dichiarativo completo, senza nessuno slot interrogativo. `p0_frame_reading`
     * e' la fase PURA che sa dirlo — esiste apposta per «proporre una lettura
     * prima di sapere se possa crederci» — e qui viene pubblicata nel frame del
     * turno. Il C non nomina nessuna forza: asserisce cio' che ha letto, e quale
     * forza ne segua lo dice `turn-frames.p0`. */
    if (b && b->kb) {
        const char *rq[3] = { "current_turn", NULL, NULL };
        kb_retract_match(b->kb, "turn_reading", rq, 3);
        /* La fase pura enumera ogni `extract_frame/2` dichiarato, quindi costa
         * quanto una lettura intera. Si paga solo se qualcuno la CONSUMA, e chi
         * la consuma e' dichiarato: nessuna facolta' che cede su una forza, e
         * questa pubblicazione non serve a nessuno. E' una necessita' letta in
         * KB, non una soglia scelta a mano — togliendo l'ultima riga di
         * `faculty_yield_force/3` il costo sparisce insieme al consumatore. */
        /* gen505r: CHI la consuma lo dice la KB, non questo `if`. Prima qui
         * c'era il nome di un solo consumatore, e la seconda condotta che
         * dipende da questa lettura restava senza — il cancello c'era e non
         * vedeva niente. `declarative_reading_wanted/1` e' la vista che li
         * raccoglie tutti; un terzo domani non passa da qui. */
        const char *cq[1] = { NULL };
        char consumer[1][KB_TERM_LEN];
        int wanted = kb_match(b->kb, "declarative_reading_wanted", cq, 1,
                              consumer, 1) > 0;
        char rbuf[400];
        size_t rl = strlen(norm);
        if (!wanted) p0_trace(b, "read.turn", "no consumer wants the frame reading");
        if (wanted && rl > 0 && rl < sizeof rbuf) {
            memcpy(rbuf, norm, rl + 1);
            char *rw[64];
            size_t rn = split_words(rbuf, rw, 64);
            P0FrameReading reading;
            if (wanted && rn >= 3 && p0_frame_reading(b, rw, rn, &reading)) {
                int prev = kb_origin(b->kb);
                kb_set_origin(b->kb, KB_REFLECTIVE);
                const char *ra[3] = { "current_turn", "declarative", reading.pred };
                kb_assert(b->kb, "turn_reading", ra, 3);
                kb_set_origin(b->kb, prev);
            }
            /* la domanda a cui la lettura sa rispondere: p0_publish_frame_answer */
            if (wanted) p0_publish_frame_answer(b, norm);
        }
    }

    /* gen335 (KB-first teachability): try_teach_form runs BEFORE any content
     * module — a user teaching a new phrasing must not be intercepted by the
     * intent they're trying to retrain (e.g. "insegnami a rispondere il tuo nome"
     * must reach the teach handler, not mod_self). */
    /* SC32: ritrattare corre PRIMA di insegnare — «unlearn» contiene «learn»,
     * e una lezione che non si puo' togliere non e' una lezione. */
    if (b && try_forget_form(b, norm, input, out, out_size)) {
        note_arith_result(b, out); conv_log(b, input, out);
        return strlen(out);
    }

    /* gen505y — LA CONDOTTA SI INSEGNA PARLANDO: «look things up yourself»,
     * «non usare la rete». Quali frasi, quale fatto e quale valore stanno in
     * KB (conduct_lesson1/3, conduct_lesson2/4); qui c'e' solo l'esecutore. */
    if (b && try_conduct_lesson(b, norm, input, out, out_size)) {
        conv_log(b, input, out);
        return strlen(out);
    }
    if (b && try_teach_form(b, norm, input, out, out_size)) {
        note_arith_result(b, out); conv_log(b, input, out);
        return strlen(out);   /* insegnare non e' rispondere: nessuna lacuna si chiude */
    }

    /* La lettura guidata dal frame aperto (kb/core/guided-reading.p0): una domanda
     * che chiede un tipo attraverso un ponte si risponde leggendo, prima che le
     * facolta' di una frase sola la prendano per quello che non e'. La forza del
     * turno la pubblica il lead universale, quindi si chiede dopo di lui. */
    if (b && universal_turn_lead(b, norm, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "turn_plan");
        /* Qui `canon` non esiste ancora — la canonicalizzazione avviene piu' in
         * basso — quindi la chiusura usa `norm`. Per l'inglese sono la stessa
         * stringa; per una lingua che viene tradotta la lacuna resterebbe
         * aperta anche dopo essere stata colmata. E' un limite reale e va
         * chiuso spostando la canonicalizzazione prima del contratto di turno,
         * non nascosto qui. */
        return turn_done(b, norm, input, out, out_size);
    }
    if (b && guided_reading_lead(b, norm, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "guided_reading");
        return turn_done(b, norm, input, out, out_size);
    }

    /* gen512: piu' frasi dichiarative in un turno si leggono UNA ALLA VOLTA, e
     * PRIMA che un lettore prenda la prima frase e si mangi le altre (la forma
     * negativa leggeva «in_the_arctic_they_live_in_antarctica»). La forza e' KB
     * (turn-frames.p0, `compound_statement`); le cue del turno sono appena
     * state pubblicate dal lead universale. */
    /* Quali forze si leggano per clausole PRIMA di ogni facolta' (e quali solo
     * dopo una resa del turno intero) e' conoscenza: `turn_clause_first/1`. */
    if (b && b->compound_depth == 0 &&
        kb_query(b->kb, "turn_clause_first", (const char *[]){ "current_turn" }, 1)) {
        if (compound_turn_lead(b, input, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "compound");
            return turn_done(b, norm, input, out, out_size);
        }
    }

    /* gen43: canonicalize the parsing surface (function words -> English tokens)
     * before dispatch, so the reasoning core answers in any mapped language
     * without duplicating a module. `raw` (input) is left untouched, so the
     * reader still induces its generative model from the original prose. */
    char canon[P0_TURN_MAX];
    if (b->respond_depth > 1) canonicalize_fragment(b, norm, canon, sizeof canon);
    else {
        if (b->kb) {
            const char *tq[3] = { "current_turn", NULL, NULL };
            kb_retract_match(b->kb, "turn_translated", tq, 3);
            kb_retract_match(b->kb, "turn_kept", tq, 2);
            kb_retract_match(b->kb, "turn_form_read", tq, 2);
            kb_retract_match(b->kb, "turn_form_slot", tq, 3);
        }
        b->canon_turn = 1;
        b->canon_raw = input;
        canonicalize_lang(b, norm, canon, sizeof canon);
        /* RI-022 (24 settembre 2026) — LE RISCRITTURE VANNO AL PUNTO FISSO.
         * Una lezione puo' produrre la superficie che un'altra lezione riscrive:
         * «"i'd like" is a contraction of "i would like"» e, da RI-021, «"i
         * would like to know" is another way to say "tell me"». Con un passo
         * solo «I'd like to know the melting point of tin» si fermava a «i
         * would like to know …», e la seconda lezione non valeva mai sulla
         * forma contratta. Tre passi al massimo; un testo che torna uguale
         * chiude, e il trace dice ogni passo in piu'. */
        /* se il primo passo non ha cambiato niente, il punto fisso c'e' gia' */
        for (int pass = 0; pass < 3 && strcmp(canon, norm); pass++) {
            char again[P0_TURN_MAX];
            b->canon_again = 1;
            canonicalize_lang(b, canon, again, sizeof again);
            b->canon_again = 0;
            if (!strcmp(again, canon)) break;
            p0_trace(b, "read.canon", "again «%s» -> «%s»\n", canon, again);
            snprintf(canon, sizeof canon, "%s", again);
        }
        b->canon_turn = 0;
        b->canon_raw = NULL;
    }
    p0_split_clitics(b, canon, sizeof canon);
    p0_trace(b, "turn", "canon «%s»", canon);
    p0_trace(b, "read.canon", "«%s» -> «%s»\n", norm, canon);
    p0_publish_question_focus(b, canon);
    if (b->kb && b->respond_depth <= 1 && strcmp(canon, norm)) {
        const char *cq2[1] = { NULL };
        char consumer2[1][KB_TERM_LEN];
        if (kb_match(b->kb, "declarative_reading_wanted", cq2, 1, consumer2, 1) > 0)
            p0_publish_frame_answer(b, canon);
    }

    /* gen431 — UNA RICHIESTA INCOMPLETA SI DICE SUBITO, PRIMA DI OGNI FACOLTA'.
     *
     * «explain this stack trace», «translate this paragraph», «continue this
     * story»: il testo non e' stato allegato, e nessuna facolta' puo' fare
     * meglio di dirlo. Finora il pianificatore analitico — che corre prima della
     * registry — ci costruiva sopra sei paragrafi che non nominano mai la cosa
     * chiesta: e' la classe piu' numerosa dei cento fallimenti, e la peggiore,
     * perche' SEMBRA una risposta.
     *
     * Il controllo sta qui, prima di tutti i lead, perche' e' una proprieta'
     * della RICHIESTA e non di una facolta': se manca il referente, manca per
     * tutti. Quali generi di contenuto esistano e' conoscenza. */
    if (b && b->kb) {
        char kind_[64];
        if (p0_unattached_kind(b, canon, input, kind_, sizeof kind_)) {
            char msg_[400];
            const KbResponseSlot sl_[] = { { "kind", kind_ } };
            if (kb_response_slots(b, "missing_referent", sl_, 1, msg_, sizeof msg_)) {
                put(msg_, out, out_size);
                snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                snprintf(b->last_module, sizeof b->last_module, "%s", "missing_referent");
                return turn_done(b, canon, input, out, out_size);
            }
        }
    }

    /* gen366: typed Task IR + proof-carrying operators run before the old open
     * analysis planner.  A complete operator result is more specific than a
     * rhetorical template; an incomplete IR or proof declines cleanly. */
    if (b && reasoning_task_lead(b, canon, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "reasoning_task");
        return turn_done(b, canon, input, out, out_size);
    }

    /* gen360 (LLMSCORE-max): open analytical requests are planned before any
     * first-match consumer can turn their opener into a story, role or extracted
     * assertion. Both the act and the broad subject must win the universal KB
     * evidence scorer, and every answer_plan slot must be filled, so uncertain or
     * incomplete candidates decline without disturbing the established registry. */
    /* gen505i — UNA FRASE CITATA PER ESSERE GIUDICATA NON E' UNA LEZIONE.
     *
     * «where is the error here: my name is Francesco» veniva IMPARATO dalla
     * facolta' dei fatti personali: parrot0 registrava il nome invece di
     * giudicare la frase. E' la distinzione fra USO e MENZIONE — la coda della
     * domanda e' citata, non asserita — e qui non c'e' ambiguita' da arbitrare:
     * la cue e' esplicita e dichiarata in KB (`error_check_cue/1`), quindi il
     * turno chiede un giudizio e basta.
     *
     * Sta qui, prima del registro, per la stessa ragione del lead analitico
     * subito sotto: e' una proprieta' del TURNO, non di chi lo serve. */
    if (b && p0_grammar_judgement_turn(b, canon, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "grammar");
        return turn_done(b, canon, input, out, out_size);
    }

    /* assistente utile U14: anche il primo passaggio dell'analisi legge la
     * condotta dichiarata (il secondo e l'ultima istanza lo facevano gia'):
     * «unlearn what you do when someone wants to organize their day» e le
     * lezioni di piano con «organize» li prendeva il progetto di sistemi. */
    if (b && !teaching_prose(input) && !p0_stage_demoted(b, "analysis_plan") &&
        !p0_faculty_yields(b, "analysis_family", "open", canon, input) &&
        structured_analysis_lead(b, canon, input, 0, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "analysis_plan");
        return turn_done(b, canon, input, out, out_size);
    }

    /* gen359 (LLMSCORE-max, motorize-the-class): a well-formed definitional or
     * analytical question about a specific concept parrot0 knows is answered from
     * the KB semantic projection before the ordinary first-match registry. */
    if (b && !p0_stage_demoted(b, "semantic_lead") &&
        semantic_lead(b, canon, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "semantic_lead");
        return turn_done(b, canon, input, out, out_size);
    }

    /* La famiglia larga rivendica QUI, prima del registro, e non e' un difetto
     * di posizione: e' stato provato a toglierla, misurando, e due turni sono
     * peggiorati invece che migliorati —
     *
     *     «Explain what you are without pretending to be human»
     *         senza il lead ->  «Alright — I am Without now.»   (un ruolo!)
     *     «How would you design a timekeeping system…»
     *         senza il lead ->  l'artefatto sulla specie aliena Aurakai
     *
     * cioe' la famiglia stava PROTEGGENDO quei turni da rivendicazioni peggiori.
     * Il difetto non e' che rivendichi presto: e' che rivendica anche quando il
     * soggetto che ha estratto non e' un soggetto. La cura sta li' — vedi
     * `analysis_subject_extract` — e non nello spostare questo blocco.
     *
     * Lasciato scritto perche' il prossimo non rifaccia l'esperimento: togliere
     * un guardiano non e' la stessa cosa che togliere un difetto. */
    if (b && !teaching_prose(input) &&
        /* Anche gli stadi che rivendicano PRIMA del registro leggono la condotta
         * dichiarata: uno stadio che non la legge e' uno stadio inaddestrabile,
         * e la lista dei ladri di turno nasceva proprio da li'. */
        !p0_stage_demoted(b, "analysis_family") &&
        !p0_faculty_yields(b, "analysis_family", "open", canon, input) &&
        structured_analysis_lead(b, canon, input, 1, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "analysis_family");
        return turn_done(b, canon, input, out, out_size);
    }

    /* gen360: part_of materialization is an expensive reflective inference over
     * the complete world. Analytical projections above do not consume it, so
     * defer the work until a turn actually falls through to the general
     * reasoner. This preserves the once-per-brain semantics for every existing
     * consumer while keeping a proved analytical answer inside LLMSCORE's
     * one-second process budget. */
    if (b && b->kb && !b->relations_derived) {
        kb_derive_part_of(b->kb);
        b->relations_derived = 1;
    }

    /* gen455 — UNA CONCESSIVA AFFERMA ENTRAMBE LE PROPOSIZIONI.
     *
     * «although mercury is a metal, it is liquid at room temperature» cadeva al
     * muro su «although», e con essa si perdeva `metal(mercury)`, che stava li'
     * in chiaro. Il periodo articolato — principale piu' subordinate — e' la
     * forma in cui una persona insegna davvero qualcosa, e finche' si perde per
     * intero l'addestramento via prompt resta confinato alle frasi brevi.
     *
     * Il motore non sa che cosa sia una concessiva: chiede alla KB che cosa quel
     * subordinatore dica delle sue due proposizioni (`subordinator_stance/2`).
     * Con `both` le stacca e le manda al dispatch ordinario, una per una, cosi'
     * ciascuna incontra i lettori che gia' esistono. Nessuna delle due comincia
     * col subordinatore, quindi non c'e' ricorsione. */
    if (b && b->kb && canon[0]) {
        char cb[512];
        if (strlen(canon) < sizeof cb) {
            snprintf(cb, sizeof cb, "%s", canon);
            char *comma = strchr(cb, ',');
            char *sp = strchr(cb, ' ');
            if (comma && sp && sp < comma) {
                char head[KB_TERM_LEN];
                size_t hl = (size_t)(sp - cb);
                if (hl < sizeof head) {
                    memcpy(head, cb, hl); head[hl] = '\0';
                    for (char *c = head; *c; c++) *c = (char)tolower((unsigned char)*c);
                    const char *sq[2] = { head, "both" };
                    if (kb_query(b->kb, "subordinator_stance", sq, 2)) {
                        *comma = '\0';
                        const char *first = sp + 1;
                        const char *second = comma + 1;
                        while (*second == ' ') second++;
                        if (*first && *second) {
                            char r1[900] = "", r2[900] = "";
                            brain_respond(b, first, r1, sizeof r1);
                            brain_respond(b, second, r2, sizeof r2);
                            char joined[1900];
                            snprintf(joined, sizeof joined, "%s %s", r1, r2);
                            put(joined, out, out_size);
                            return turn_done(b, canon, input, out, out_size);
                        }
                    }
                }
            }
        }
    }

    /* gen458 — LA RELATIVA E' UNA SECONDA AFFERMAZIONE SUL SOGGETTO.
     *
     * «copper is a metal that conducts electricity» ne dice due, e parrot0 non
     * ne prendeva nessuna: cadeva su «conducts» e perdeva anche `metal(copper)`.
     * E' la stessa figura della concessiva del gen455 con un altro
     * subordinatore, quindi usa lo stesso meccanismo — si stacca e si manda al
     * dispatch ordinario — e la stessa disciplina: che cosa la subordinata
     * valga e' conoscenza (`relative_pronoun/1`), non un ramo qui.
     *
     * Solo sulle ASSERZIONI: in una domanda la relativa restringe il
     * riferimento invece di aggiungere un fatto, ed e' un'altra lettura. */
    if (b && b->kb && canon[0] && !strchr(canon, '?')) {
        char rb[512];
        if (strlen(canon) < sizeof rb) {
            snprintf(rb, sizeof rb, "%s", canon);
            char *words[64];
            char scan[512]; snprintf(scan, sizeof scan, "%s", canon);
            size_t nwr = split_words(scan, words, 64);
            size_t rel = nwr, cop = nwr;
            for (size_t i = 0; i < nwr; i++) {
                const char *cq[1] = { words[i] };
                if (cop == nwr && kb_query(b->kb, "generic_copula", cq, 1)) cop = i;
                if (rel == nwr && cop != nwr && i > cop &&
                    kb_query(b->kb, "relative_pronoun", cq, 1)) { rel = i; break; }
            }
            /* serve un soggetto prima della copula e almeno una parola dopo il
             * pronome, altrimenti non ci sono due proposizioni da staccare */
            if (rel != nwr && cop > 0 && rel + 1 < nwr) {
                char head[512] = "", tail[512] = "";
                size_t ho = 0, to = 0;
                for (size_t i = 0; i < rel; i++)
                    ho += (size_t)snprintf(head + ho, sizeof head - ho,
                                           "%s%s", i ? " " : "", words[i]);
                /* la relativa parla del soggetto: lo si rimette davanti */
                for (size_t i = 0; i < cop; i++)
                    to += (size_t)snprintf(tail + to, sizeof tail - to,
                                           "%s%s", i ? " " : "", words[i]);
                for (size_t i = rel + 1; i < nwr; i++)
                    to += (size_t)snprintf(tail + to, sizeof tail - to,
                                           " %s", words[i]);
                if (head[0] && tail[0]) {
                    char r1[900] = "", r2[900] = "";
                    brain_respond(b, head, r1, sizeof r1);
                    brain_respond(b, tail, r2, sizeof r2);
                    char joined[1900];
                    snprintf(joined, sizeof joined, "%s %s", r1, r2);
                    put(joined, out, out_size);
                    return turn_done(b, canon, input, out, out_size);
                }
            }
        }
    }

    /* gen80: try to decompose compound turns (e.g. "chi sei e ricordati X")
     * before the normal single-turn dispatch. */
    if (b && decompose_and_dispatch(b, canon, input, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen142 (E3): peel a leading discourse-marker opener and re-dispatch the
     * residue, so a content task wrapped in a channel-management opener survives
     * ("anyway, is socrates a man" -> "Yes."). Only claims when the residue is
     * actually owned by a module; otherwise the original turn dispatches normally
     * and its pragmatic shape is read by mod_pragma. */
    /* L4 0-bis — «Marco thinks that …»: la clausola nel mondo di Marco.
     * Prima della negazione parlata: il mondo si apre prima di leggere la
     * clausola, anche quando la clausola nega. */
    if (b && world_report_peel(b, input, out, out_size)) {
        snprintf(b->last_module, sizeof b->last_module, "%s", "world_report");
        return turn_done(b, canon, input, out, out_size);
    }
    /* gen512: la negazione parlata — vedi p0_negation_lead. Prima dei lettori
     * di forme, che altrimenti leggono la negativa con un lettore proprio. */
    if (b && !getenv("P0_NO_NEG_LEAD") && p0_negation_lead(b, canon, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "negation");
        return turn_done(b, canon, input, out, out_size);
    }

    if (b && pragma_peel(b, canon, input, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen513 — e l'inciso che apre la frase, che nessun elenco puo' coprire. */
    if (b && adjunct_peel(b, canon, input, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen218: an explicit correction ("no, X is not a Y") peels its marker and
     * re-dispatches the negative claim with the correction flag set, so the
     * standing belief is overridden and the conclusion re-derives. */
    if (b && wrapper_peel(b, canon, input, out, out_size)) {
        snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
        snprintf(b->last_module, sizeof b->last_module, "%s", "wrapper");
        return turn_done(b, canon, input, out, out_size);
    }
    if (b && correction_peel(b, canon, input, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen221 (glue, symptom #5): a numeric personal fact remembered earlier feeds a
     * later computation — resolve "my <key>" to its KB value and re-dispatch so the
     * arithmetic core computes it ("what is my favorite number plus 3" -> "10.").
     * Pre-dispatch so mod_memory cannot mis-claim the unresolved reference first. */
    if (b && memref_resolve(b, canon, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen222 (glue, symptom #3): a precisation that continues the previous computation
     * ("and times 3" after "what is 2 plus 2") — prepend the last result, inferred from
     * the KB, and re-dispatch so the arithmetic core finishes it ("what is 4 times 3"
     * -> "12."). Pre-dispatch so the bare fragment cannot fall to not-understood. */
    /* gen505y — «più precisamente»: la stessa questione, un valore piu'
     * specifico. E' la mossa `qualify` di frontier K3 letta dalla memoria
     * profonda (kb/core/network.p0 §8). */
    if (b && precision_resolve(b, canon, input, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }
    if (b && topic_continue_resolve(b, canon, out, out_size)) {
        note_arith_result(b, out); conv_log(b, input, out);
        return strlen(out);
    }
    if (b && continue_resolve(b, canon, out, out_size))
        { return turn_done(b, canon, input, out, out_size); }

    /* gen335d (linguistic glue, KB-first): knowledge-gap bridge. The gap
     * state lives as KB facts (pending_gap/1, pending_gap_question/1) in the
     * REFLECTIVE layer — working memory, never persisted. On the next turn:
     * confirmation → acquire + re-answer; anything else → retract + dispatch. */
    /* gen506d — «COSA HAI TROVATO?» ha una risposta: l'ultima acquisizione e'
     * un fatto (`last_acquisition/3`), e le frasi che la chiedono sono
     * `intent_phrase(acquisition_report, …)` in network.p0. */
    if (b && b->kb && (kb_intent_match(b, "acquisition_report", canon) ||
                       kb_intent_match(b, "acquisition_report", norm))) {
        char t[1][KB_TERM_LEN], k[1][KB_TERM_LEN], x[1][KB_TERM_LEN];
        const char *q0[3] = { NULL, NULL, NULL };
        char msg[1400]; msg[0] = '\0';
        if (kb_match(b->kb, "last_acquisition", q0, 3, t, 1) == 1) {
            const char *q1[3] = { t[0], NULL, NULL };
            if (kb_match(b->kb, "last_acquisition", q1, 3, k, 1) == 1) {
                const char *q2[3] = { t[0], k[0], NULL };
                char text[KB_TERM_LEN] = "";
                if (kb_match(b->kb, "last_acquisition", q2, 3, x, 1) == 1)
                    snprintf(text, sizeof text, "%s", kb_dequote(x[0]));
                char topic[KB_TERM_LEN]; snprintf(topic, sizeof topic, "%s", kb_dequote(t[0]));
                char shown[KB_TERM_LEN]; snprintf(shown, sizeof shown, "%s", topic);
                for (char *c = shown; *c; c++) if (*c == '_') *c = ' ';
                if (!strcmp(k[0], "disambiguation")) {
                    char options[1024] = "";
                    disambiguation_render(b, topic, options, sizeof options);
                    const KbResponseSlot sl[] = { {"topic", shown}, {"options", options} };
                    kb_response_slots(b, "acquisition_report_disambiguation", sl, 2, msg, sizeof msg);
                } else if (!strcmp(k[0], "definition") && text[0]) {
                    const KbResponseSlot sl[] = { {"topic", shown}, {"text", text} };
                    kb_response_slots(b, "acquisition_report_definition", sl, 2, msg, sizeof msg);
                } else {
                    const KbResponseSlot sl[] = { {"topic", shown} };
                    kb_response_slots(b, "acquisition_report_none", sl, 1, msg, sizeof msg);
                }
            }
        } else {
            kb_response_slots(b, "acquisition_report_nothing", NULL, 0, msg, sizeof msg);
        }
        if (msg[0]) {
            put(msg, out, out_size);
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "acquisition");
            conv_log(b, input, out);
            return strlen(out);
        }
    }

    /* gen506d — LA SCELTA DOPO UNA DISAMBIGUAZIONE. Con un bivio aperto
     * (`pending_disambiguation/1`) il turno che nomina un'opzione — con le sue
     * parole, o con un ordinale (`ordinal_choice/2`, KB) — la fa leggere. Il
     * C confronta parole: quali parole contino e' nel titolo stesso. */
    if (b && b->kb) {
        char pd[1][KB_TERM_LEN];
        const char *pq[2] = { "choice", NULL };   /* gen506i: la massima del genere (issues.p0 §3) */
        if (kb_match(b->kb, "max_qud_topic", pq, 2, pd, 1) > 0) {
            char topic[KB_TERM_LEN]; snprintf(topic, sizeof topic, "%s", kb_dequote(pd[0]));
            char low[512]; size_t li = 0;
            for (const char *c = input; *c && li + 1 < sizeof low; c++) low[li++] = (char)tolower((unsigned char)*c);
            low[li] = '\0';
            long pick = 0;
            {
                char ords[32][KB_TERM_LEN];
                const char *oq[2] = { NULL, NULL };
                size_t no = kb_match(b->kb, "ordinal_choice", oq, 2, ords, 32);
                for (size_t i = 0; i < no && !pick; i++) {
                    char ob[KB_TERM_LEN]; snprintf(ob, sizeof ob, "%s", ords[i]);
                    if (!kb_text_has_surface(low, kb_dequote(ob))) continue;
                    char nv[1][KB_TERM_LEN];
                    const char *nq[2] = { ords[i], NULL };
                    if (kb_match(b->kb, "ordinal_choice", nq, 2, nv, 1) == 1) pick = strtol(kb_dequote(nv[0]), NULL, 10);
                }
            }
            /* gen506h — le opzioni colpite le dice la KB (`option_hit/2`,
             * network.p0 §11) leggendo le cue del frame: il C conta quante
             * sono. Una: scelta. Piu' d'una: si restringe e si richiede. */
            char chosen[KB_TERM_LEN] = "";
            /* L'opzione piu' SPECIFICA vince: fra le colpite restano quelle con
             * il massimo numero di parole colpite («programmable logic
             * controller» batte «programmable matter» su «logic controller»). */
            char hits[16][KB_TERM_LEN]; size_t nh = 0;
            {
                char all[16][KB_TERM_LEN];
                const char *hq[2] = { topic, NULL };
                size_t na = kb_match(b->kb, "option_hit", hq, 2, all, 16);
                size_t best = 0; size_t cnt[16];
                for (size_t h = 0; h < na; h++) {
                    char ws[16][KB_TERM_LEN];
                    const char *wq[3] = { topic, all[h], NULL };
                    cnt[h] = kb_match(b->kb, "option_hit_word", wq, 3, ws, 16);
                    if (cnt[h] > best) best = cnt[h];
                }
                for (size_t h = 0; h < na; h++)
                    if (cnt[h] == best && nh < 16) snprintf(hits[nh++], KB_TERM_LEN, "%s", all[h]);
            }
            if (pick) {
                char nstr[8]; snprintf(nstr, sizeof nstr, "%ld", pick);
                char tv[1][KB_TERM_LEN];
                const char *oq[3] = { topic, nstr, NULL };
                if (kb_match(b->kb, "disambiguation_option", oq, 3, tv, 1) == 1)
                    snprintf(chosen, sizeof chosen, "%s", kb_dequote(tv[0]));
            } else if (nh == 1) {
                char tv[1][KB_TERM_LEN];
                const char *oq[3] = { topic, hits[0], NULL };
                if (kb_match(b->kb, "disambiguation_option", oq, 3, tv, 1) == 1)
                    snprintf(chosen, sizeof chosen, "%s", kb_dequote(tv[0]));
            } else if (nh > 1) {
                /* la risposta parziale restringe: restano solo le colpite */
                for (int i = 1; i <= 8; i++) {
                    char nstr[8]; snprintf(nstr, sizeof nstr, "%d", i);
                    int keep = 0;
                    for (size_t h = 0; h < nh; h++) if (!strcmp(kb_dequote(hits[h]), nstr)) keep = 1;
                    if (keep) continue;
                    { char cid[KB_TERM_LEN]; board_issue_id("choice", topic, cid, sizeof cid);
                      const char *rq[3] = { cid, nstr, NULL };
                      kb_retract_match(b->kb, "issue_option", rq, 3); }
                    const char *wq[3] = { NULL, topic, nstr };
                    kb_retract_match(b->kb, "option_word", wq, 3);
                }
                char options[1024] = "";
                disambiguation_render(b, topic, options, sizeof options);
                char shown[KB_TERM_LEN]; snprintf(shown, sizeof shown, "%s", topic);
                for (char *c = shown; *c; c++) if (*c == '_') *c = ' ';
                const KbResponseSlot sl[] = { {"topic", shown}, {"options", options} };
                char msg[1400];
                if (options[0] && kb_response_slots(b, "acquisition_report_disambiguation", sl, 2, msg, sizeof msg)) {
                    put(msg, out, out_size);
                    snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                    snprintf(b->last_module, sizeof b->last_module, "%s", "acquisition");
                    conv_log(b, input, out);
                    return strlen(out);
                }
            }
            (void)low;
            if (chosen[0]) {
                board_close_kind(b, "choice");
                kb_retract_pred(b->kb, "option_word");
                char key[KB_TERM_LEN]; size_t ko = 0;
                for (const char *c = chosen; *c && ko + 1 < sizeof key; c++)
                    key[ko++] = (*c == ' ') ? '_' : (char)tolower((unsigned char)*c);
                key[ko] = '\0';
                if (acquire_and_report(b, key, "", input, out, out_size)) {
                    snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                    snprintf(b->last_module, sizeof b->last_module, "%s", "acquisition");
                    return strlen(out);
                }
            }
        }
    }

    if (b && b->kb) {
        const char *gq[2] = { "gap_offer", NULL };   /* gen506i: la massima del genere */
        char gtopics[1][KB_TERM_LEN];
        if (kb_match(b->kb, "max_qud_topic", gq, 2, gtopics, 1) > 0) {
            char topic[KB_TERM_LEN];
            snprintf(topic, sizeof topic, "%s", kb_dequote(gtopics[0]));

            /* gen335 (KB-first morphology): normalize plural topic to singular
             * so Wikipedia finds the right page ("cavalli" → "cavallo"). */
            {
                char sing[4][KB_TERM_LEN];
                const char *sq[] = { topic, NULL };
                if (kb_match(b->kb, "singular", sq, 2, sing, 4) > 0)
                    snprintf(topic, sizeof topic, "%s", sing[0]);
            }
            /* Save the stored question BEFORE retracting */
            char stored_q[256] = "";
            {
                char cid[KB_TERM_LEN]; board_issue_id("gap_offer", kb_dequote(gtopics[0]), cid, sizeof cid);
                const char *sqq[] = { cid, NULL };
                char sq_hit[1][KB_TERM_LEN];
                if (kb_match(b->kb, "issue_question", sqq, 2, sq_hit, 1) > 0)
                    snprintf(stored_q, sizeof stored_q, "%s",
                             kb_dequote(sq_hit[0]));
            }
            /* Check for confirmation — against BOTH canonicalized form
             * (for English) and raw normalized form (for Italian "si" which
             * canonical_token maps "si"→"is"). */
            char clow[256]; snprintf(clow, sizeof clow, "%s", canon);
            for (char *cp = clow; *cp; cp++)
                *cp = (char)tolower((unsigned char)*cp);
            char rlow[256]; snprintf(rlow, sizeof rlow, "%s", input);
            for (char *cp = rlow; *cp; cp++)
                *cp = (char)tolower((unsigned char)*cp);
            /* gen506f — la risoluzione dell'offerta e' una lettura del frame
             * del turno (network.p0 §10): assenso, dissenso, o il tema
             * rinominato. Le forme storiche restano come seconda via. */
            const char *acc[2] = { "current_turn", "accept" };
            const char *ref[2] = { "current_turn", "refuse" };
            int refused_kb = kb_query(b->kb, "offer_resolution", ref, 2);
            int confirm = (!refused_kb && kb_query(b->kb, "offer_resolution", acc, 2)) ||
                          p0_is_confirmation(b, clow) ||
                          p0_is_confirmation(b, rlow);
            p0_trace(b, "read.offer", "open topic=«%s» confirm=%d refused=%d raw=«%s» canon=«%s»\n",
                        topic, confirm, refused_kb, rlow, clow);

            /* ── gen505x — ACCETTARE E' UNA FAMIGLIA, NON UN ELENCO ──────────
             *
             * Reperto di Buffy (glm-test §3.6): «yes» accetta l'offerta, «yes,
             * learn about it» no — «I don't understand that yet.». Due modi di
             * dire si' e uno solo riconosciuto: all'utente non e' dato sapere
             * che cosa dire perche' il sistema accetti.
             *
             * La catena qui sopra confronta il TURNO INTERO con delle classi:
             * e' il mantra #19 (una congiunzione compilata) e chiude l'insieme
             * delle forme accettabili. Ma un'accettazione non e' una parola: e'
             * un turno che SI APRE con un assenso, e cio' che segue e' il
             * dettaglio di che cosa si accetta.
             *
             * Nessuna parola nuova nel C: le stesse classi, letta la prima
             * parola invece del turno intero. Un assenso insegnato domani vale
             * subito in entrambe le forme. */
            if (!confirm) {
                char fw[64]; size_t fl = 0;
                const char *fp = rlow;
                while (*fp && isspace((unsigned char)*fp)) fp++;
                while (fp[fl] && !isspace((unsigned char)fp[fl]) &&
                       fp[fl] != ',' && fl + 1 < sizeof fw) { fw[fl] = fp[fl]; fl++; }
                fw[fl] = '\0';
                if (fl && p0_is_confirmation(b, fw)) confirm = 1;
            }

            /* gen506f — l'offerta si chiude quando e' RISOLTA (si' o no), non
             * perche' e' passato un turno: un turno che nessuno sa servire la
             * accetta piu' avanti (pending_offer_fallthrough), e una domanda
             * rivendicata nel mezzo la lascia aperta. */
            if (confirm || refused_kb)
                board_close(b, "gap_offer", kb_dequote(gtopics[0]));

            if (!confirm) {
                /* gen505y — un «no» all'offerta e' una RISPOSTA all'offerta, non
                 * una correzione di chissa' che: si prende atto e non si insiste
                 * (initiative.md §6, stadio 4). Quali parole rifiutino e' KB. */
                char fw[64]; size_t fl = 0;
                const char *fp = rlow;
                while (*fp && isspace((unsigned char)*fp)) fp++;
                while (fp[fl] && !isspace((unsigned char)fp[fl]) &&
                       fp[fl] != ',' && fp[fl] != '.' && fl + 1 < sizeof fw) { fw[fl] = fp[fl]; fl++; }
                fw[fl] = '\0';
                const char *dq[1] = { fw };
                if (refused_kb || (fl && strlen(rlow) <= fl + 12 &&
                    kb_query(b->kb, "acquisition_offer_refused_word", dq, 1))) {
                    board_close(b, "gap_offer", kb_dequote(gtopics[0]));
                    kb_response_slots(b, "acquisition_offer_declined", NULL, 0, out, out_size);
                    conv_log(b, input, out);
                    return strlen(out);
                }
            } else if (stored_q[0]) {
                /* gen506d: l'acquisizione confermata sta in acquire_and_report. */
                if (acquire_and_report(b, topic, stored_q, input, out, out_size))
                    return strlen(out);
        }
    }
    }

    /* Walk the registry; first module to claim the turn wins. */
    int handled = 0, handled_by_discourse = 0;

    /* gen83: extract capitalized words as named-entity candidates. */
    if (b) {
        char rbuf[256];
        snprintf(rbuf, sizeof rbuf, "%s", input);
        char *rw[64];
        size_t rnw = split_words(rbuf, rw, 64);
        /* gen512 (glm-test §3.2) — UN PRONOME GUARDA INDIETRO.
         *
         * «Penguins are birds.» / «They live in Antarctica.» imparava
         * `habitat(antarctica, antarctica)`: i nomi con la maiuscola del turno
         * entravano TUTTI nella storia del discorso prima che il turno fosse
         * letto, e «Antarctica» — che sta DOPO «They» nella stessa frase —
         * diventava la menzione piu' recente, quindi l'antecedente. Lo stesso
         * turno scritto in minuscolo imparava la cosa giusta: una differenza di
         * maiuscole non e' una differenza di senso.
         *
         * Un'anafora si risolve su cio' che e' stato detto PRIMA di lei. I nomi
         * che seguono il primo pronome del turno entrano nella storia a turno
         * finito (vedi `note_turn_names_after_pronoun`), dove servono al turno
         * successivo senza rubare l'antecedente a questo. Quali superfici siano
         * pronomi resta conoscenza (`entity_pronoun/1`). */
        int past_pronoun = 0;
        for (size_t i = 0; i < rnw; i++) {
            if (!past_pronoun) {
                char pr[KB_TERM_LEN]; size_t k = 0;
                for (size_t c = 0; rw[i][c] && k + 1 < sizeof pr; c++) {
                    unsigned char ch = (unsigned char)rw[i][c];
                    if (isalnum(ch) || ch == '_') pr[k++] = (char)tolower(ch);
                }
                pr[k] = '\0';
                if (k && is_entity_pronoun(b, pr)) past_pronoun = 1;
            }
            if (!(isupper((unsigned char)rw[i][0]) && strlen(rw[i]) >= 2)) continue;
            if (!past_pronoun)
                note_entity_seq(b, rw[i]);  /* R2: unbounded KB history for ordinals */
            if (b->entity_count >= 8) continue;
            int dup = 0;
            for (size_t j = 0; j < b->entity_count; j++)
                if (strcmp(b->entities[j], rw[i]) == 0) { dup = 1; break; }
            if (!dup) {
                snprintf(b->entities[b->entity_count], sizeof b->entities[0], "%s", rw[i]);
                b->entity_count++;
            }
        }
    }

    /* gen105 (L20): record the real control-flow trace of this turn — the
     * modules consulted that declined, then the one that claimed it. */
    char declined[BRAIN_TRACE_MAX][24]; size_t ndecl = 0;
    const char *winner = "fallback";
    /* M1 assisted learning: routing knowledge may nominate one faculty for an
     * eager first offer.  The join is completely open: input_segment supplies
     * typed spans, faculty_for/2 names their consumers, faculty_dispatch/2
     * supplies policy, and the existing registry proves that a callable module
     * really exists.  No surface, language, role or privileged faculty is
     * compiled here.  If two eager faculties compete, ordinary arbitration is
     * retained rather than guessing between them. */
    size_t eager_idx = registry_len;
    if (b && b->kb) {
        InputSpan spans[64]; int ambiguous = 0, eager_ambiguous = 0;
        size_t ns = input_segment(b->kb, input, spans, 64, &ambiguous);
        if (!ambiguous) {
            for (size_t si = 0; si < ns && !eager_ambiguous; si++) {
                char type[KB_TERM_LEN];
                input_span_type(&spans[si], type, sizeof type);
                char faculties[16][KB_TERM_LEN];
                const char *fq[2] = { type, NULL };
                size_t nf = kb_match(b->kb, "faculty_for", fq, 2,
                                     faculties, 16);
                for (size_t fi = 0; fi < nf && !eager_ambiguous; fi++) {
                    const char *dq[2] = { faculties[fi], "eager" };
                    if (!kb_query(b->kb, "faculty_dispatch", dq, 2)) continue;
                    const char *faculty = kb_dequote(faculties[fi]);
                    for (size_t ri = 0; ri < registry_len; ri++) {
                        if (strcmp(registry[ri].name, faculty) != 0) continue;
                        if (eager_idx == registry_len || eager_idx == ri)
                            eager_idx = ri;
                        else
                            eager_ambiguous = 1;
                        break;
                    }
                }
            }
        }
        if (eager_ambiguous) eager_idx = registry_len;
    }
    if (eager_idx < registry_len &&
        registry[eager_idx].handle(b, canon, input, out, out_size)) {
        handled = 1;
        winner = registry[eager_idx].name;
        p0_trace(b, "faculty", "=> %s answers", winner);
        if (strcmp(winner, "discourse") == 0) handled_by_discourse = 1;
        if (b) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", winner);
        }
    } else if (eager_idx < registry_len && ndecl < BRAIN_TRACE_MAX) {
        snprintf(declined[ndecl++], sizeof declined[0], "%s",
                 registry[eager_idx].name), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
    }
    /* ── OGNI MODULO DEL REGISTRO E' ADDESTRABILE, SENZA UNA RIGA PER CIASCUNO ─
     *
     * F., 2026-09-02: «l'ostacolo che abbiamo scoperto sono i moduli obsoleti
     * che rubano turni, e non possiamo addestrarli a lavorare meglio perche' non
     * sono KB-first».
     *
     * E' la diagnosi giusta, e la cura non e' modulo per modulo. La condotta era
     * gia' conoscenza — `faculty_yield/3`, `faculty_yield_force/3`,
     * `faculty_force/2` — ma la leggevano SEI facolta' che se l'erano cablata
     * dentro, su cinquanta. Per le altre quarantaquattro la condotta non
     * esisteva: nessun fatto poteva impedire a `spell` di scandire una parola
     * della domanda, perche' `spell` non chiedeva niente a nessuno.
     *
     * Qui la lettura e' del REGISTRO, non delle facolta': il nome con cui un
     * modulo e' registrato E' il suo nome pubblico, quindi da questo momento
     *
     *     faculty_yield(spell, open, <classe>).
     *     faculty_yield_force(qa, open, assertion).
     *     faculty_force(namestart, directive).
     *
     * valgono per moduli che non sanno di essere governati, e un modulo NUOVO
     * nasce governabile senza scrivere niente. E' il mantra #17 portato dal caso
     * alla regola: la condotta di ogni facolta' e' correggibile parlando.
     *
     * ⚠ COSTO: due letture per modulo per turno sarebbero cinquanta letture di
     * troppo. La lista delle facolta' che hanno DICHIARATO una condotta si
     * costruisce una volta per turno; chi non e' in lista non paga niente, ed e'
     * il caso di quasi tutti. Permissivo per default, come ogni condotta di
     * questo progetto: senza una riga, un modulo si comporta come prima. */
    /* ⛔ gen502 — L'INDICE DECIDEVA CHI E' GOVERNATO, E NE VEDEVA UN TERZO.
     *
     * Questa lista si costruiva dal solo `faculty_yield/3`. Ma `p0_faculty_yields`
     * legge TRE condotte — `faculty_yield/3` (una cue), `faculty_yield_both/4`
     * (due cue congiunte) e `faculty_yield_force/3` (la forza del turno) — e una
     * facolta' che ne dichiarava solo una delle altre due non entrava in lista,
     * quindi non veniva nemmeno interrogata. Le due condotte piu' precise erano
     * MORTE per ogni modulo dispacciato dal registro, e in silenzio.
     *
     * Misurato: `faculty_yield_both(compose, open, codebase_referent,
     * source_change_directive)` non ha avuto alcun effetto sul prompt di match0
     * finche' l'indice non ha imparato a vederla.
     *
     * E' la forma esatta che il mantra vieta: un'ottimizzazione che riduce cio'
     * che un pezzo VEDE per pagare di meno. Il risparmio resta — chi non ha
     * dichiarato niente non paga — ma ora la lista copre la condotta intera. */
    char (*governed)[KB_TERM_LEN] = NULL;
    size_t ngov = 0;
    char (*governed_both)[KB_TERM_LEN] = NULL;
    size_t ngov_both = 0;
    char (*governed_force)[KB_TERM_LEN] = NULL;
    size_t ngov_force = 0;
    /* RI-019 (23 settembre 2026) — e la quarta famiglia, `faculty_yield_when/3`
     * (cedi a una LETTURA del turno): era letta solo dalle facolta' che la
     * chiedevano da se' (knowledge, answerframe). Una cessione dichiarata per
     * `quantity` restava una riga morta. */
    char (*governed_when)[KB_TERM_LEN] = NULL;
    size_t ngov_when = 0;
    if (b && b->kb) {
        const char *gq[3] = { NULL, NULL, NULL };
        if (!kb_match_all(b->kb, "faculty_yield", gq, 3, &governed, &ngov))
            ngov = 0;
        const char *bq2[4] = { NULL, NULL, NULL, NULL };
        if (!kb_match_all(b->kb, "faculty_yield_both", bq2, 4,
                          &governed_both, &ngov_both))
            ngov_both = 0;
        if (!kb_match_all(b->kb, "faculty_yield_force", gq, 3,
                          &governed_force, &ngov_force))
            ngov_force = 0;
        const char *wq[3] = { NULL, NULL, NULL };
        if (!kb_match_all(b->kb, "faculty_yield_when", wq, 3, &governed_when, &ngov_when))
            ngov_when = 0;
    }

    /* ⛔ gen502 — MANTRA #21: RIVENDICARE UN TURNO E' UN TITOLO.
     *
     * F.: «i moduli obsoleti che rubano turni non sono legittimati a farlo. Un
     * modulo puo' continuare a prendere turni se e' addestrabile, se e'
     * KB-first, se e' basato sulla comprensione universale. Non esistono moduli
     * che rubano turni per stato del codice. Soltanto i moduli ben fatti
     * possono prendere turni.»
     *
     * Il dispatch diventa a DUE PASSATE. Nella prima competono solo le facolta'
     * che hanno titolo; nella seconda, solo se nessuna ha risposto, quelle
     * retrocesse. Il titolo e' la REVIEW dell'implementazione, dichiarata in
     * testa al modulo e proiettata in KB come `module_claim_right/2` — vedi
     * kb/core/module-review.p0 e docs/plans/turn-arbitration.md §1-bis.
     *
     * ⚠ PERMISSIVO PER DEFAULT, come ogni condotta di questo progetto: una
     * facolta' senza riga di review compete nella prima passata, esattamente
     * come prima. Retrocedere e' un atto DICHIARATO, non un default implicito —
     * un cancello su tutto avrebbe spento in silenzio condotte che nessuno ha
     * esaminato, ed e' il criterio di evoluzione sbagliato.
     *
     * E la ragione per cui questo NON e' un altro `faculty_yield`: la cessione
     * insegna a una facolta' di tacere su UNA CLASSE, e va scritta dopo ogni
     * furto. La retrocessione toglie il TITOLO, una volta sola, e vale su tutte
     * le classi — comprese quelle che nessuno ha ancora incontrato. Sono i due
     * rimedi delle due classi di fallimento: si insegna a chi e' maturo, si
     * retrocede chi non lo e'. */
    char (*demoted)[KB_TERM_LEN] = NULL;
    size_t ndemoted = 0;
    if (b && b->kb) {
        const char *dq[2] = { NULL, "fallback" };
        if (!kb_match_all(b->kb, "module_claim_right", dq, 2, &demoted, &ndemoted))
            ndemoted = 0;
    }

    for (int pass = 0; !handled && pass < 2; pass++) {
    /* Seconda passata: gli stadi pre-registro RETROCESSI riprovano qui, prima
     * delle facolta' retrocesse — nello stesso ordine in cui rivendicavano
     * prima del registro. Uno stadio con titolo ha gia' parlato sopra. */
    if (pass == 1 && !handled && b) {
        const char *stage = NULL;
        if (!teaching_prose(input) && p0_stage_demoted(b, "analysis_plan") &&
            !p0_faculty_yields(b, "analysis_family", "open", canon, input) &&
            structured_analysis_lead(b, canon, input, 0, out, out_size)) stage = "analysis_plan";
        else if (p0_stage_demoted(b, "semantic_lead") &&
                 semantic_lead(b, canon, input, out, out_size)) stage = "semantic_lead";
        else if (!teaching_prose(input) && p0_stage_demoted(b, "analysis_family") &&
                 !p0_faculty_yields(b, "analysis_family", "open", canon, input) &&
                 structured_analysis_lead(b, canon, input, 1, out, out_size)) stage = "analysis_family";
        if (stage) {
            handled = 1;
            winner = stage;
            if (ndecl < BRAIN_TRACE_MAX)
                snprintf(declined[ndecl++], sizeof declined[0], "%s?fallback", stage), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", stage);
            break;
        }
    }
    for (size_t i = 0; !handled && i < registry_len; i++) {
        if (kb_inference_expired(b->kb, registry[i].name)) break;
        if (i == eager_idx) continue;       /* already offered exactly once */
        int is_demoted = 0;
        for (size_t g = 0; g < ndemoted && !is_demoted; g++)
            if (strcmp(demoted[g], registry[i].name) == 0) is_demoted = 1;
        /* passata 0: chi ha titolo. passata 1: solo i retrocessi. */
        if ((pass == 0) == (is_demoted != 0)) continue;
        int is_governed = 0;
        for (size_t g = 0; g < ngov && !is_governed; g++)
            if (strcmp(governed[g], registry[i].name) == 0) is_governed = 1;
        for (size_t g = 0; g < ngov_both && !is_governed; g++)
            if (strcmp(governed_both[g], registry[i].name) == 0) is_governed = 1;
        for (size_t g = 0; g < ngov_force && !is_governed; g++)
            if (strcmp(governed_force[g], registry[i].name) == 0) is_governed = 1;
        /* RI-023 (24 settembre 2026) — ma non per chi decide la cessione DOPO
         * le proprie forme dichiarate (`faculty_yields_after_forms/1`): per
         * `knowledge` la vista «quasi una lezione» anticipata qui scattava prima
         * che `teach_abbrev` fosse tentata, e «LED is short for light-emitting
         * diode» — una lezione completa — veniva ceduta come mancata. E' il
         * difetto che il riordino del 21 settembre aveva curato, reintrodotto
         * dal rigo qui sotto (RI-019). */
        {
            const char *aq[1] = { registry[i].name };
            int after_forms = b && b->kb &&
                              kb_query(b->kb, "faculty_yields_after_forms", aq, 1);
            for (size_t g = 0; g < ngov_when && !is_governed && !after_forms; g++)
                if (strcmp(governed_when[g], registry[i].name) == 0) is_governed = 1;
            if (after_forms)
                p0_trace(b, "yield", "%s decides its own cession after its forms",
                         registry[i].name);
        }
        if (is_governed &&
            p0_faculty_yields(b, registry[i].name, "open", canon, input)) {
            if (ndecl < BRAIN_TRACE_MAX)
                snprintf(declined[ndecl++], sizeof declined[0], "%s!yield",
                         registry[i].name), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
            continue;
        }
        /* 26 settembre 2026 — quanto costa OGNI facolta', nel trace a livello 2:
         * il profilo diceva «1,4 s fuori dal solver» senza dire di chi. */
        struct timespec fac_t0; clock_gettime(CLOCK_MONOTONIC, &fac_t0);
        /* 29 settembre 2026 — UNA FACOLTA' CHE SCRIVE, SCRIVE NELLA SESSIONE.
         * Le facolta' entravano con l'origine lasciata da un passo di
         * pubblicazione (riflessiva, 8): «My bike is red.» si scriveva come
         * modello di se' — fuori dal mondo di chi parla, e mai salvata. Se
         * succede lo dice il filo del turno (profondita' 2), e si riparte da
         * una scrittura di sessione. */
        if (b->kb && kb_origin(b->kb) != KB_SESSION) {
            p0_trace_at(b, 2, "faculty", "%s entered with origin %d: back to a session write",
                        registry[i].name, kb_origin(b->kb));
            kb_set_origin(b->kb, KB_SESSION);
        }
        int fac_ok = registry[i].handle(b, canon, input, out, out_size);
        {   struct timespec fac_t1; clock_gettime(CLOCK_MONOTONIC, &fac_t1);
            double fac_ms = (double)(fac_t1.tv_sec - fac_t0.tv_sec) * 1000.0 +
                            (double)(fac_t1.tv_nsec - fac_t0.tv_nsec) / 1e6;
            if (fac_ms >= 1.0)
                p0_trace_at(b, 2, "faculty", "%s: %.1f ms%s", registry[i].name, fac_ms,
                            fac_ok ? " (risponde)" : ""); }
        if (fac_ok) {
            /* ⛔ UNA RISPOSTA CHE VIOLA UN VINCOLO ESPLICITO DEL TURNO NON E'
             * UNA RISPOSTA — lo strato post-dispatch che mancava.
             *
             * Misurato sulla batteria held-out (docs/plans/quanto-manca.md):
             * 19 turni su 70 ricevevano una risposta SICURA ED ESTRANEA, e il
             * caso piu' netto e' anche il piu' facile da vedere:
             *
             *     «Describe a sunrise in one vivid sentence.»
             *         -> sei frasi di metodologia progettuale
             *
             * Il turno aveva dichiarato la sua misura e la risposta la violava.
             * Non e' una questione di stile: e' l'unica misura OGGETTIVA della
             * metacomprensione — parrot0 emette qualcosa che il turno stesso
             * aveva escluso, quindi non ha letto il turno.
             *
             * ⚠ Sta QUI, dopo il dispatch, e non dentro ciascuna facolta': una
             * guardia per facolta' sarebbe di nuovo l'elenco degli incidenti, e
             * dovrebbe essere riscritta a ogni facolta' nuova. Qui vale per
             * tutte insieme, comprese quelle che nessuno ha ancora scritto.
             *
             * La facolta' che viola DECLINA, e il turno prosegue: se nessuno
             * rispetta la misura, si arriva al muro, che e' l'esito onesto. */
            if (b && turn_size_violated(b, canon, out)) {
                if (ndecl < BRAIN_TRACE_MAX)
                    snprintf(declined[ndecl++], sizeof declined[0], "%s!size",
                             registry[i].name), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
                out[0] = '\0';
                continue;
            }
            handled = 1;
            winner = registry[i].name;
            p0_trace(b, "faculty", "=> %s answers", winner);
            /* Una risposta arrivata in seconda passata e' un'ULTIMA RISORSA, e
             * il fatto che nessuno con titolo abbia risposto e' informazione
             * diagnostica: dice dove manca una facolta' matura, non solo chi ha
             * parlato. */
            if (is_demoted && ndecl < BRAIN_TRACE_MAX)
                snprintf(declined[ndecl++], sizeof declined[0], "%s?fallback",
                         registry[i].name), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
            if (strcmp(registry[i].name, "discourse") == 0) handled_by_discourse = 1;
            if (b) {
                snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                snprintf(b->last_module, sizeof b->last_module, "%s", registry[i].name);
            }
            break;
        }
        if (ndecl < BRAIN_TRACE_MAX) snprintf(declined[ndecl++], sizeof declined[0], "%s",
                                 registry[i].name), p0_trace(b, "faculty", "%s", declined[ndecl - 1]);
    }
    }
    free(governed);
    free(governed_both);
    free(governed_force);
    free(governed_when);
    free(demoted);

    /* Commit the trace for "why did you answer that way?" and the verbatim input
     * for "what would you have said without X?" — but NOT when this turn was
     * itself one of those introspective questions, so each reports the decision
     * it is being asked about, not its own lookup. */
    /* TODO(kb-first, gen489) — ⛔ CATENA COMPILATA: QUESTA CONGIUNZIONE NON E' CONOSCENZA.
     * Le condizioni qui sotto sono legate da `&&`/`||` nel C. Anche quando ogni
     * singola condizione legge la KB, l'INSIEME — quali condizioni, quante, in
     * che ordine, con quale polarita' — resta compilato: a runtime si puo'
     * insegnare un MEMBRO di una classe che esiste, mai una FORMA nuova. Finche'
     * la catena e' qui, l'insieme delle forme che parrot0 riconosce e' CHIUSO e
     * nessuna lezione lo apre — F., 2026-09-03: «e' la catena di && che deve
     * diventare essa stessa una regola nella KB».
     * Forma di arrivo: `turn_pattern(Forma, cue|not_cue|word|text, Arg)` piu'
     * `turn_pattern_intent(Forma, Intento)` — il motore generico e la spiegazione
     * stanno in `src/brain/00-lex.c` sopra `p0_turn_pattern_holds`, l'esempio
     * lavorato in `tests/p0t/language/taught_turn_form.p0t`. Vedi mantra #19. */
    if (b && !lex_class_member(b, "99_registry_lex4012", winner) &&
        !lex_class_member(b, "99_registry_lex4013", winner)) {
        b->trace_declined_n = ndecl;
        for (size_t i = 0; i < ndecl; i++)
            snprintf(b->trace_declined[i], sizeof b->trace_declined[0], "%s",
                     declined[i]);
        snprintf(b->trace_winner, sizeof b->trace_winner, "%s", winner);
        b->has_trace = 1;
        snprintf(b->last_input_canon, sizeof b->last_input_canon, "%s", canon);
        snprintf(b->last_input_raw, sizeof b->last_input_raw, "%s", input);
        b->has_last_input = 1;
    }

    /* gen58: update the rolling discourse topic buffer from the current turn,
     * but a summary question should not add its own words to the buffer. */
    if (handled && !handled_by_discourse) update_topics(b, canon);

    /* gen335 (R2): the salient topic entity a module just resolved (e.g. "heart",
     * lowercase — not a capitalized proper noun) also enters the accumulating KB
     * history, so a later pronoun can reach it. Bridges the old last_entity C field
     * into the KB-first entity_mentioned/2 record.
     * L3/I1 (25 settembre 2026, l3-upgrade.md R5) — SOLO SE L'HA RISOLTO QUESTO
     * TURNO. Il campo non si azzera mai: a fine di ogni turno, anche annidato,
     * ri-registrava come menzione piu' recente l'entita' di un turno vecchio, e
     * in «Acetone boils at 56 degrees Celsius; its boiling point is …» «its» si
     * legava a `degree_celsius`, nominata il turno prima, e non ad `acetone`. */
    if (b && b->has_last_entity && strcmp(b->last_entity, last_entity_at_start) != 0)
        note_entity_seq(b, b->last_entity);

    /* If no module claimed the turn, fall back to the honest not-understood reply
     * (gen15 retired the gen0 parrot-echo; gen55 made it non-repeating).
     * Honest admission, never a mirror or a wrong "No.". */
    /* gen362: a DECLARED GAP is not an answer. A consumer that claimed the turn
     * only to say it has no facts leaves the same guaranteed zero as the blind
     * wall, and it also blocks the last-resort planner behind `handled`. The
     * shapes of parrot0's own surrenders are now KB (`wall_marker/1`), so this
     * check is a rule over knowledge rather than a phrase list in C.
     *
     * gen363: matching parrot0's own sentences was itself the fragile part — a
     * consumer that said "for that SITUATION" escaped a marker written "for that
     * topic". The reply now carries PROVENANCE (`turn_frame`, recorded for every
     * rendered frame), and the KB says which frames are surrenders
     * (`gap_frame/1`). No phrase has to be recognized, in any language.
     * `wall_marker/1` stays as the secondary structure covering the consumers
     * that still write their own text (keep-secondary-structures). */
    if (handled && b && b->kb && out && *out) {
        char lowered[512];
        size_t li = 0;
        for (const char *p = out; *p && li + 1 < sizeof lowered; p++)
            lowered[li++] = (char)tolower((unsigned char)*p);
        lowered[li] = '\0';
        const char *gq[] = { b->turn_frame };
        int declared_gap = b->turn_frame[0] &&
                           kb_query(b->kb, "gap_frame", gq, 1);
        int surrendered = declared_gap ||
                          analysis_reply_ignores_subject(b, canon, input, out);
        /* A faculty may declare its result terminal even when the rendered
         * report does not repeat the turn's topic.  In particular, an honest
         * extraction count plus skipped clauses is an outcome, not a disguised
         * wall for prose_learn to overwrite.  Which modules have that contract
         * remains live KB policy. */
        {
            const char *pq[2] = { winner, "terminal" };
            if (kb_query(b->kb, "module_result_policy", pq, 2))
                surrendered = 0;
        }
        char markers[32][KB_TERM_LEN];
        const char *mq[] = { NULL };
        size_t nm = surrendered ? 0
                                : kb_match(b->kb, "wall_marker", mq, 1,
                                           markers, 32);
        /* gen407 — PRIMA DI COPRIRE UN MURO CON UN SAGGIO, PROVA A IMPARARE.
         *
         * Misurato: la prosa di una pagina, incollata in conversazione, rendeva
         * ZERO fatti e duecento parole di analisi generica; la stessa prosa
         * letta da quella pagina ne rendeva otto. La strada detta murava
         * davvero — semplicemente il muro non si vedeva, perche' l'analisi di
         * ultima istanza lo copriva.
         *
         * Il gancio sta qui e non prima apposta: non toglie il turno a nessuno,
         * perche' arriva solo dove il turno era gia' fallito. Ed e' anche il
         * posto giusto per un'altra ragione — un turno che nessuna facolta' ha
         * saputo servire, se e' prosa, e' esattamente la situazione in cui una
         * persona sta INSEGNANDO qualcosa. Rispondere con un saggio invece di
         * imparare e' il peggiore dei due esiti possibili.
         *
         * La condizione e' strutturale, non una lista: piu' di una frase, e non
         * una domanda. Una frase sola ha gia' la sua strada (mod_knowledge). */
        /* gen407: anche qui, prima di coprire un muro con un saggio, si prova a
         * imparare. Il turno e' formalmente `handled` — un modulo ha risposto —
         * ma la risposta ignora il soggetto, cioe' e' una resa travestita. Su
         * una prosa che insegna, imparare e' sempre meglio che commentare. */
        /* ⛔ UNA RESA E' UN ARRESTO, e un arresto ha un piano.
         *
         * Il gancio in `!handled` non bastava: il muro quasi sempre lo produce
         * un modulo che HA rivendicato il turno, quindi `handled` e' vero e la
         * compensazione non veniva mai raggiunta. Il progetto sa gia' riconoscere
         * le proprie rese — `wall_marker/1` e i frame di gap — ed e' esattamente
         * il punto in cui `autocrescita-v3` colloca l'arresto tipizzato.
         *
         * Corre PRIMA di imparare dalla prosa e prima del saggio di ultima
         * istanza, perche' riparare la superficie e ritentare lo stesso turno
         * costa un tentativo e puo' restituire la risposta VERA — mentre le due
         * mosse sotto, nel migliore dei casi, restituiscono qualcosa d'altro. */
        /* gen506c: un turno composto reso da una facolta' che ne ha letto una
         * cue si rilegge una clausola alla volta, PRIMA di ogni altra resa —
         * anche della compensazione di superficie, che ritenta il turno intero
         * e su un turno composto ritrova lo stesso ladro di cue. */
        /* Solo su una resa VERA — lacuna dichiarata o muro riconosciuto —:
         * «No -- the statement says those classes do not overlap» non nomina
         * il soggetto e passava per resa, e la lettura per clausole
         * sostituiva una risposta giusta con un pezzo non letto. */
        if (surrendered && (declared_gap || reply_is_wall(b, out)) &&
            compound_turn_lead(b, input, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "compound");
            surrendered = 0;
        }
        if (surrendered &&
            p0_compensate(b, canon, input, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "compensate");
            surrendered = 0;
        }
        if (surrendered && teaching_prose(input) &&
            prose_learn_lead(b, canon, input, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "prose_learn");
            surrendered = 0;
        }
        if (surrendered &&
            structured_analysis_lead(b, canon, input, 2, out, out_size)) {
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s",
                     "analysis_last_resort");
        }
        for (size_t i = 0; i < nm; i++) {
            char marker[KB_TERM_LEN];
            snprintf(marker, sizeof marker, "%s", markers[i]);
            size_t ml = strlen(marker);
            char *m = marker;
            if (ml >= 2 && m[0] == '"' && m[ml - 1] == '"') { m[ml - 1] = '\0'; m++; }
            if (!*m || !strstr(lowered, m)) continue;
            if (structured_analysis_lead(b, canon, input, 2, out, out_size)) {
                snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                snprintf(b->last_module, sizeof b->last_module, "%s",
                         "analysis_last_resort");
            }
            break;
        }
    }

    if (!handled) {
        /* §10: la specie della lacuna si riconosce provando la frase minimamente
         * diversa, e parrot0 quel test lo puo' fare da se'. Prima della coref,
         * perche' un accento mancante e' una distanza di UN CARATTERE. */
        if (b && pending_offer_fallthrough(b, input, out, out_size)) {
            /* gen506f: sotto un'offerta aperta, il turno che nessuno ha saputo
             * servire e' un «si'» — a meno di un dissenso (network.p0 §10). */
            handled = 1;
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "acquisition");
        } else
        if (b && compound_turn_lead(b, input, out, out_size)) {
            /* gen506c: prima del muro e prima della compensazione, il turno
             * composto si legge per clausole (vedi la resa piu' sopra). */
            handled = 1;
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "compound");
            if (!handled_by_discourse) update_topics(b, canon);
        } else
        if (p0_compensate(b, canon, input, out, out_size)) {
            handled = 1;
        } else
        /* gen216 (glue G2): before giving up, try resolving an entity pronoun to the
         * recent entity and re-dispatching — carries a reference across turns. */
        if (coref_resolve(b, canon, out, out_size)) {
            handled = 1;
            if (!handled_by_discourse) update_topics(b, canon);
        } else if (b && repair_requested(b, canon, input)) {
            /* gen410: il ciclo di autoriparazione si CHIEDE. Costa un turno per
             * ogni tentativo, quindi non puo' girare dentro una conversazione
             * ordinaria; e dev'essere esplicito anche per una ragione piu'
             * importante — parrot0 che cambia la propria macchineria e' un
             * atto, e un atto si annuncia. */
            char learned[900]; learned[0] = '\0';
            int nfix = brain_self_repair(b, learned, sizeof learned);
            char msg[1100];
            if (nfix > 0)
                { 
                  char _v0[48]; snprintf(_v0, sizeof _v0, "%d", nfix);
  const KbResponseSlot _rs[] = { { "nfix", _v0 }, { "learned", learned } };
                  kb_term_say(b, "i_bridged_x_of_my_own_walls_by_teaching_myse", _rs, 2, msg, sizeof msg); }
            else
                kb_term_say(b, "self_repair_none", NULL, 0, msg, sizeof msg);
            put(msg, out, out_size);
            handled = 1;
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "self_repair");
    } else if (b && prose_learn_lead(b, canon, input, out, out_size)) {
            /* gen407 — PRIMA DI COPRIRE UN MURO CON UN SAGGIO, PROVA A IMPARARE.
             *
             * Misurato: la prosa della pagina di photosynthesis, incollata in
             * conversazione, rendeva ZERO fatti e duecento parole di analisi
             * generica; la stessa prosa letta da quella pagina ne rendeva otto.
             * La stessa conoscenza entrava o no a seconda di CHI l'aveva
             * portata — e il motivo per cui non se n'era accorto nessuno e' che
             * la strada detta non produceva un muro visibile: murava davvero, e
             * l'analisi di ultima istanza lo copriva.
             *
             * Il gancio sta qui, e non prima, apposta: non toglie il turno a
             * nessuno, perche' arriva solo dove nessuna facolta' ha saputo
             * servirlo. Ed e' anche il posto piu' giusto per un'altra ragione —
             * un turno che nessuno ha saputo servire, se e' prosa dichiarativa,
             * e' esattamente la situazione in cui una persona sta INSEGNANDO
             * qualcosa. Rispondere con un saggio invece di imparare e' il
             * peggiore dei due esiti possibili. */
            handled = 1;
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s", "prose_learn");
            if (!handled_by_discourse) update_topics(b, canon);
        } else if (b && structured_analysis_lead(b, canon, input, 2,
                                                 out, out_size)) {
            /* gen362 (Fase 5, anti-wall): the analytical planner runs a LAST
             * time here, past every specialized consumer, so it can never steal
             * a turn a competent module would have served — and so a compound
             * guard that yields to a consumer which then has no facts no longer
             * costs a blind wall. At this point nothing else claimed the turn,
             * so a complete plan bound to the turn's own subject is strictly
             * better than "I don't understand that yet", and it stays honest:
             * it reasons about what was named and asserts nothing about it. */
            handled = 1;
            snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
            snprintf(b->last_module, sizeof b->last_module, "%s",
                     "analysis_last_resort");
            if (!handled_by_discourse) update_topics(b, canon);
        } else {
            not_understood(b, canon, input, out, out_size);
            if (b) {
                snprintf(b->last_reply, sizeof b->last_reply, "%s", out);
                snprintf(b->last_module, sizeof b->last_module, "%s", "fallback");
            }
        }
    }
    /* gen222 (glue, symptom #3): carry a bare numeric answer as the KB last_result so a
     * later precisation ("and times 3") can continue the computation. No-op for any
     * non-numeric reply. */
    /* gen404: LA LACUNA SI CHIUDE DA SOLA — la terza freccia dell'anello.
     *
     * Una lacuna di macchineria e' l'unica classe DECIDIBILE proprio per questo:
     * la prova del rimedio non e' un giudizio, e' che il turno che murava ora
     * risponde. Quindi non serve nessuno che dichiari chiusa una lacuna — la
     * chiude il fatto stesso di aver risposto.
     *
     * Senza questa riga il registro sarebbe monotono crescente, cioe' un elenco
     * di rimpianti invece di una misura: il numero delle lacune aperte deve
     * SCENDERE quando la conoscenza cresce, altrimenti non misura niente. */
    return turn_done(b, canon, input, out, out_size);
}
