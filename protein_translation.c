#include "protein_translation.h"

#include <stdbool.h>
#include <string.h>

static bool translate_codon(const char *codon, amino_acid_t *result) {

    if (strcmp(codon, "AUG") == 0) {
        *result = Methionine;
    }
    else if (strcmp(codon, "UUU") == 0 || strcmp(codon, "UUC") == 0) {
        *result = Phenylalanine;
    }
    else if (strcmp(codon, "UUA") == 0 || strcmp(codon, "UUG") == 0) {
        *result = Leucine;
    }
    else if (strcmp(codon, "UCU") == 0 || strcmp(codon, "UCC") == 0 ||
             strcmp(codon, "UCA") == 0 || strcmp(codon, "UCG") == 0 ||
             strcmp(codon, "AGU") == 0 || strcmp(codon, "AGC") == 0) {
        *result = Serine;
             }
    else if (strcmp(codon, "UAU") == 0 || strcmp(codon, "UAC") == 0) {
        *result = Tyrosine;
    }
    else if (strcmp(codon, "UGU") == 0 || strcmp(codon, "UGC") == 0) {
        *result = Cysteine;
    }
    else if (strcmp(codon, "UGG") == 0) {
        *result = Tryptophan;
    }
    else {
        return false;
    }
    return true;

}

protein_t protein(const char *const rna) {

    protein_t my_protein = {0};
    size_t rna_length = strlen(rna);

    for (size_t i = 0; i + 2 < rna_length; i += 3) {
        char codon[4] = {
            rna[i],
            rna[i + 1],
            rna[i + 2],
            '\0'
        };

        if (strcmp(codon, "UAA") == 0 ||
            strcmp(codon, "UAG") == 0 ||
            strcmp(codon, "UGA") == 0) {
            my_protein.valid = true;
            return my_protein;
        }
        
        amino_acid_t amino_acid;
        if (!translate_codon(codon, &amino_acid)) {
            return my_protein;
        }
        if (my_protein.count >= MAX_AMINO_ACIDS) {
            return my_protein;
        }
        my_protein.amino_acids[my_protein.count] = amino_acid;
        my_protein.count++;
    }

    if (rna_length % 3 != 0) {
        return my_protein;
    }

    my_protein.valid = true;
    return my_protein;

}