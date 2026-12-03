#include "protein_translation.h"

#include <stdio.h>
#include <string.h>

amino_acid_t translate_codon(char codon[4]) {
    if (strcmp(codon, "AUG") == 0) {
        return Methionine;
    }
    if (strcmp(codon, "UUU") == 0 || strcmp(codon, "UUC") == 0) {
        return Phenylalanine;
    }
    if (strcmp(codon, "UUA") == 0 || strcmp(codon, "UUG") == 0) {
        return Leucine;
    }
    if (strcmp(codon, "UCU") == 0 || strcmp(codon, "UCC") == 0 ||
             strcmp(codon, "UCA") == 0 || strcmp(codon, "UCG") == 0 ||
             strcmp(codon, "AGU") == 0 || strcmp(codon, "AGC") == 0) {
        return Serine;
    }
    if (strcmp(codon, "UAU") == 0 || strcmp(codon, "UAC") == 0) {
        return Tyrosine;
    }
    if (strcmp(codon, "UGU") == 0 || strcmp(codon, "UGC") == 0) {
        return Cysteine;
    }
    if (strcmp(codon, "UGG") == 0) {
        return Tryptophan;
    }
}

protein_t protein(const char *const rna) {

    printf("%s\n\n", rna);

    if (strlen(rna) % 3 != 0) {
        printf("RNA nie składa się z pełnych kodonów!\n\n");
    }

    protein_t my_protein = {
        .valid = false,
        .count = 0,
        .amino_acids = {}
    };

    for (int i=0; rna[i]!='\0'; i+=3) {
        char codon[4] = {
            rna[i],
            rna[i+1],
            rna[i+2],
            '\0'
        };

        if (strcmp(codon, "UAA") == 0 ||
        strcmp(codon, "UAG") == 0 ||
        strcmp(codon, "UGA") == 0) {
            break;
        }

        amino_acid_t amino_acid = translate_codon(codon);

        printf("%s\n", codon);
        printf("%d\n\n", amino_acid);

        my_protein.amino_acids[my_protein.count] = amino_acid;
        my_protein.count++;
    }

    my_protein.valid = true;
    return my_protein;
}
