#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "function.h"

static const Cim10Entry CIM10_REFERENTIEL[] = {
    {"A09", "Gastro-enterite et colite d'origine infectieuse ou non precisee"},
    {"B20", "Maladie due au VIH, avec maladies infectieuses et parasitaires"},
    {"E11", "Diabete sucre de type 2"},
    {"I10", "Hypertension essentielle (primitive)"},
    {"I21", "Infarctus aigu du myocarde"},
    {"J18", "Pneumopathie a micro-organisme non precise"},
    {"K35", "Appendicite aigue"},
    {"N39", "Autres affections de l'appareil urinaire"},
    {"S72", "Fracture du femur"},
    {"Z51", "Autres soins medicaux"}
};

static const ReferentielEntry PHARMACIE_REFERENTIEL[] = {
    {"MED001", "Paracetamol 1 g comprime"},
    {"MED002", "Amoxicilline/acide clavulanique 1 g"},
    {"MED003", "Ceftriaxone 1 g injectable"},
    {"MED004", "Insuline rapide"},
    {"MED005", "Enoxaparine 4000 UI"},
    {"MED006", "Omeprazole 20 mg"}
};

static const ReferentielEntry LABO_REFERENTIEL[] = {
    {"LAB001", "NFS - numeration formule sanguine"},
    {"LAB002", "CRP"},
    {"LAB003", "Glycemie a jeun"},
    {"LAB004", "Creatinine sanguine"},
    {"LAB005", "Ionogramme sanguin"},
    {"LAB006", "Hemocultures"}
};

static const ReferentielEntry RADIO_REFERENTIEL[] = {
    {"RAD001", "Radiographie thoracique"},
    {"RAD002", "Echographie abdominale"},
    {"RAD003", "Scanner thoraco-abdomino-pelvien"},
    {"RAD004", "IRM cerebrale"},
    {"RAD005", "Radiographie du bassin"},
    {"RAD006", "Echo-Doppler veineux"}
};

static void clear_input_buffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int read_int(const char *prompt, int min, int max)
{
    int value;
    int result;

    do {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result != 1) {
            printf("Valeur invalide. Veuillez saisir un nombre.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();
        if (value < min || value > max) {
            printf("Choix hors intervalle [%d-%d].\n", min, max);
            continue;
        }
        return value;
    } while (1);
}

static void print_cim10_referentiel(const Cim10Entry referentiel[], size_t count)
{
    size_t i;

    printf("\n--- Referentiel CIM-10 des affections ---\n");
    for (i = 0; i < count; ++i) {
        printf("%2zu. %-6s %s\n", i + 1, referentiel[i].code, referentiel[i].libelle);
    }
}

static void print_referentiel(const char *titre,
                              const ReferentielEntry referentiel[],
                              size_t count)
{
    size_t i;

    printf("\n--- %s depuis le referentiel ---\n", titre);
    for (i = 0; i < count; ++i) {
        printf("%2zu. %-8s %s\n", i + 1, referentiel[i].code, referentiel[i].libelle);
    }
    printf(" 0. Terminer la selection\n");
}

const Cim10Entry *select_cim10(const Cim10Entry referentiel[], size_t count)
{
    int choice;

    print_cim10_referentiel(referentiel, count);
    choice = read_int("Choisir l'affection d'hospitalisation (CIM-10): ", 1, (int)count);
    return &referentiel[choice - 1];
}

static int already_selected(const ReferentielEntry *selection[],
                            size_t selection_count,
                            const ReferentielEntry *entry)
{
    size_t i;

    for (i = 0; i < selection_count; ++i) {
        if (selection[i] == entry) {
            return 1;
        }
    }
    return 0;
}

size_t select_multiple_referentiel(const char *titre,
                                   const ReferentielEntry referentiel[],
                                   size_t count,
                                   const ReferentielEntry *selection[],
                                   size_t max_selection)
{
    size_t selection_count = 0;
    int choice;

    do {
        print_referentiel(titre, referentiel, count);
        choice = read_int("Votre choix: ", 0, (int)count);
        if (choice == 0) {
            break;
        }

        if (already_selected(selection, selection_count, &referentiel[choice - 1])) {
            printf("Cet element est deja selectionne.\n");
            continue;
        }

        selection[selection_count++] = &referentiel[choice - 1];
        printf("Ajoute: %s - %s\n", referentiel[choice - 1].code, referentiel[choice - 1].libelle);
    } while (selection_count < max_selection);

    if (selection_count == max_selection) {
        printf("Nombre maximum de selections atteint (%zu).\n", max_selection);
    }

    return selection_count;
}

static void print_selected_list(const char *titre,
                                const ReferentielEntry *const selection[],
                                size_t selection_count)
{
    size_t i;

    printf("%s:\n", titre);
    if (selection_count == 0) {
        printf("  Aucun element selectionne.\n");
        return;
    }

    for (i = 0; i < selection_count; ++i) {
        printf("  - %s: %s\n", selection[i]->code, selection[i]->libelle);
    }
}

void print_hospitalisation_summary(const Hospitalisation *hospitalisation)
{
    printf("\n========== Resume hospitalisation =========="
           "\nAffection: %s - %s\n",
           hospitalisation->affection->code,
           hospitalisation->affection->libelle);
    print_selected_list("Pharmacie", hospitalisation->pharmacie, hospitalisation->pharmacie_count);
    print_selected_list("Laboratoire", hospitalisation->labo, hospitalisation->labo_count);
    print_selected_list("Radiologie", hospitalisation->radio, hospitalisation->radio_count);
    printf("===========================================\n");
}

int main(void)
{
    Hospitalisation hospitalisation = {0};

    printf("Gestion d'une hospitalisation depuis les referentiels\n");
    hospitalisation.affection = select_cim10(CIM10_REFERENTIEL,
                                             sizeof(CIM10_REFERENTIEL) / sizeof(CIM10_REFERENTIEL[0]));
    hospitalisation.pharmacie_count = select_multiple_referentiel(
        "Liste deroulante Pharmacie",
        PHARMACIE_REFERENTIEL,
        sizeof(PHARMACIE_REFERENTIEL) / sizeof(PHARMACIE_REFERENTIEL[0]),
        hospitalisation.pharmacie,
        MAX_SELECTIONS);
    hospitalisation.labo_count = select_multiple_referentiel(
        "Liste deroulante Laboratoire",
        LABO_REFERENTIEL,
        sizeof(LABO_REFERENTIEL) / sizeof(LABO_REFERENTIEL[0]),
        hospitalisation.labo,
        MAX_SELECTIONS);
    hospitalisation.radio_count = select_multiple_referentiel(
        "Liste deroulante Radiologie",
        RADIO_REFERENTIEL,
        sizeof(RADIO_REFERENTIEL) / sizeof(RADIO_REFERENTIEL[0]),
        hospitalisation.radio,
        MAX_SELECTIONS);

    print_hospitalisation_summary(&hospitalisation);
    return EXIT_SUCCESS;
}
