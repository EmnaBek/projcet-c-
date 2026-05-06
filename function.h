#ifndef FUNCTION_H
#define FUNCTION_H

#include <stddef.h>

#define MAX_SELECTIONS 16

typedef struct {
    const char *code;
    const char *libelle;
} Cim10Entry;

typedef struct {
    const char *code;
    const char *libelle;
} ReferentielEntry;

typedef struct {
    const Cim10Entry *affection;
    const ReferentielEntry *pharmacie[MAX_SELECTIONS];
    size_t pharmacie_count;
    const ReferentielEntry *labo[MAX_SELECTIONS];
    size_t labo_count;
    const ReferentielEntry *radio[MAX_SELECTIONS];
    size_t radio_count;
} Hospitalisation;

int read_int(const char *prompt, int min, int max);
const Cim10Entry *select_cim10(const Cim10Entry referentiel[], size_t count);
size_t select_multiple_referentiel(const char *titre,
                                   const ReferentielEntry referentiel[],
                                   size_t count,
                                   const ReferentielEntry *selection[],
                                   size_t max_selection);
void print_hospitalisation_summary(const Hospitalisation *hospitalisation);

#endif
