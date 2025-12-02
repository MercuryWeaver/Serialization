#include <stdio.h>
#include <string.h>
#include <stdlib.h>
const char* FORMAT_OUT = "(\"Name\": %s, \"Color\": %s, \"Genus\": %s)\n";
const char* FORMAT_IN = "{\"Name\": \"%[^\"]\",\"Color\": %s, \"Genus\": %s}\n";

typedef struct Flower {
    char Name[20];
    char Genus[20];
    char Color[20];
} Flower;


int main(){
    Flower Rose = {
        .Name = "Rose",
        .Color = "Red",
        .Genus = "Rosa"
    };

    Flower Flower1;
    FILE* file;
    fopen_s(&file, "flower.dat", "w+");
    if (file == NULL) {
        return 1;
    }

    fprintf_s(file, FORMAT_OUT, Rose.Name, Rose.Color, Rose.Genus);
    fseek(file, 0, SEEK_SET);

    fscanf_s(file, FORMAT_IN, Flower1.Name, 20, Flower1.Color, 20, Flower1.Genus, 20);

}