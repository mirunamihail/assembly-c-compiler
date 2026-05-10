#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NMAX 255

void operation(char line[NMAX + 1])
{
	// sterge pana la numar / variabila
	size_t len = strlen(line);
	if (len > 1)
		line[len - 2] = '\0';
	// verificare tip de operatie
	if (strchr(line, '&')) {
		// daca e numar are mai mult de 2 caractere sau e cifra
		if (strlen(line) > 9 || (line[8] >= '0' && line[8] <= '9'))
			// printeaza tot numarul de la prima cifra
			printf("AND e%cx, %s\n", line[0], line + 8);
		else
			// printeaza doar litera
			printf("AND e%cx, e%cx\n", line[0], line[8]);
	// iese din functie pt a nu parcurge toate if-urile
	return;
	}
	if (strchr(line, '|')) {
		if (strlen(line) > 9 || (line[8] >= '0' && line[8] <= '9'))
			printf("OR e%cx, %s\n", line[0], line + 8);
		else
			printf("OR e%cx, e%cx\n", line[0], line[8]);
	return;
	}
	if (strchr(line, '^')) {
		if (strlen(line) > 9 || (line[8] >= '0' && line[8] <= '9'))
			printf("XOR e%cx, %s\n", line[0], line + 8);
		else
			printf("XOR e%cx, e%cx\n", line[0], line[8]);
	return;
	}
	if (strchr(line, '+')) {
		if (strlen(line) > 9 || (line[8] >= '0' && line[8] <= '9'))
			printf("ADD e%cx, %s\n", line[0], line + 8);
		else
			printf("ADD e%cx, e%cx\n", line[0], line[8]);
	return;
	}
	if (strchr(line, '-')) {
		if (strlen(line) > 9 || (line[8] >= '0' && line[8] <= '9'))
			printf("SUB e%cx, %s\n", line[0], line + 8);
		else
			printf("SUB e%cx, e%cx\n", line[0], line[8]);
	return;
	}
	if (strchr(line, '<')) {
		printf("SHL e%cx, %s\n", line[0], line + 9);
		return;
	}
	if (strchr(line, '>')) {
		printf("SHR e%cx, %s\n", line[0], line + 9);
		return;
	}
	if (strlen(line) > 9 || (line[4] >= '0' && line[4] <= '9'))
		printf("MOV e%cx, %s\n", line[0], line + 4);
	else
		printf("MOV e%cx, e%cx\n", line[0], line[4]);
}

void mul_div(char line[NMAX + 1])
{
	// sterge elementele pe care nu le printam
	size_t len = strlen(line);
	if (len > 1)
		line[len - 2] = '\0';
	if (strchr(line, '*')) {
		// cazul special cu 'a'
		if (line[0] != 'a')
			printf("MOV eax, e%cx\n", line[0]);
		if (strchr("abcd", line[8]))
			printf("MUL e%cx\n", line[8]);
		else
			printf("MUL %s\n", line + 8);
		if (line[0] != 'a')
			printf("MOV e%cx, eax\n", line[0]);
		return;
	}
	if (strchr(line, '/')) {
		// verificare impartire la 0
		if (line[8] == '0') {
			printf("Error\n");
			return;
		}
		printf("MOV eax, e%cx\n", line[0]);
		if (strchr("abcd", line[8]))
			printf("DIV e%cx\n", line[8]);
		else
			printf("DIV %s\n", line + 8);
		printf("MOV e%cx, eax\n", line[0]);
		return;
	}
}

void if_cond(char line[NMAX + 1])
{
	// stergere pana la var / val
	size_t len = strlen(line);
	if (len > 3)
		line[len - 4] = '\0';
	// verificare comp
	if (strstr(line, "==")) {
		if (strchr("abcd", line[9]))
			// print cmp cu variabila
			printf("CMP e%cx, e%cx\n", line[4], line[9]);
		else
			// print cmp cu numarul de dupa "=="
			printf("CMP e%cx, %s\n", line[4], line + 9);
		printf("JNE end_label\n");
		return;
	}
	if (strstr(line, ">=")) {
		if (strchr("abcd", line[9]))
			printf("CMP e%cx, e%cx\n", line[4], line[9]);
		else
			printf("CMP e%cx, %s\n", line[4], line + 9);
		printf("JL end_label\n");
		return;
	}
	if (strstr(line, "<=")) {
		if (strchr("abcd", line[9]))
			printf("CMP e%cx, e%cx\n", line[4], line[9]);
		else
			printf("CMP e%cx, %s\n", line[4], line + 9);
		printf("JG end_label\n");
		return;
	}
	if (strstr(line, "<")) {
		if (strchr("abcd", line[8]))
			printf("CMP e%cx, e%cx\n", line[4], line[8]);
		else
			printf("CMP e%cx, %s\n", line[4], line + 8);
		printf("JGE end_label\n");
		return;
	}
	if (strstr(line, ">")) {
		if (strchr("abcd", line[8]))
			printf("CMP e%cx, e%cx\n", line[4], line[8]);
		else
			printf("CMP e%cx, %s\n", line[4], line + 8);
		printf("JLE end_label\n");
		return;
	}
}

void for_loop(char line[NMAX + 1])
{
	// sterge pana la elementul la care merge for
	size_t len = strlen(line);
	if (len > 14)
		line[len - 15] = '\0';
	printf("MOV e%cx, %c\n", line[5], line[9]);
	printf("start_loop:\n");
	if (strstr(line, "<=")) {
		printf("CMP e%cx, %s\n", line[5], line + 17);
		printf("JG end_label\n");
		return;
	}
	if (strstr(line, "<")) {
		printf("CMP e%cx, %s\n", line[5], line + 16);
		printf("JGE end_label\n");
		return;
	}
}

void while_loop(char line[NMAX + 1])
{
	size_t len = strlen(line);
	if (len > 3)
		line[len - 4] = '\0';
	printf("start_loop:\n");
	if (strstr(line, "<=")) {
		printf("CMP e%cx, %s\n", line[7], line + 12);
		printf("JG end_label\n");
		return;
	}
	if (strstr(line, ">=")) {
		printf("CMP e%cx, %s\n", line[7], line + 12);
		printf("JL end_label\n");
		return;
	}
	if (strstr(line, ">")) {
		printf("CMP e%cx, %s\n", line[7], line + 11);
		printf("JLE end_label\n");
		return;
	}
	if (strstr(line, "<")) {
		printf("CMP e%cx, %s\n", line[7], line + 11);
		printf("JGE end_label\n");
		return;
	}
	if (strstr(line, "==")) {
		printf("CMP e%cx, %s\n", line[7], line + 12);
		printf("JNE end_label\n");
		return;
	}
}

void erase_space(char line[NMAX + 1])
{
	// sterge tab si space pt loop-uri si if
	int n = strlen(line);
	int i = 0;
	while (i < n && (line[i] == ' ' || line[i] == '\t'))
		i++;
	// copiere cu memmove pt a evita suprapunere
	memmove(line, line + i, strlen(line + i) + 1);
}

int main(void) {
	char line[NMAX + 1];
	// verif terminare for/while/if
	int ok_label = 0;
	int ok_loop = 0;
	int ok_if = 0;
	char c;
	while (fgets(line, NMAX, stdin)) {
		// conditie de stop
		if (feof(stdin))
			break;
		// verif linie goala
		if (line[0] == '\n' || line[0] == '\0')
			continue;
		// prelucrare linie
		erase_space(line);
		// verif operatie/loop
		if (strchr("abcd", line[0])) {
			if (!strchr(line, '*') && !strchr(line, '/')) {
				operation(line);
				// trece la urm linie daca a afisat
				continue;
			}
		}
		if (strchr(line, '*') || strchr(line, '/')) {
			mul_div(line);
			continue;
		}
		if (strstr(line, "if")) {
			if_cond(line);
			// tinem minte pt a termina if
			ok_if = 1;
			continue;
		}
		if (strstr(line, "while")) {
			while_loop(line);
			// tinem minte pt a termina while
			ok_label = 1;
			continue;
		}
		if (strstr(line, "for")) {
			for_loop(line);
			// pastram contorul
			c = line[5];
			// tinem minte pt a termina for
			ok_loop = 1;
			continue;
		}
		if (strchr(line, '}') && ok_if == 1) {
			// afisam end if
			printf("end_label:\n");
			// resetam ok
			ok_if = 0;
			continue;
		}
		if (strchr(line, '}') && ok_label == 1) {
			printf("JMP start_loop\n");
			printf("end_label:\n");
			ok_label = 0;
			continue;
		}
		if (strchr(line, '}') && ok_loop == 1) {
			// printam contor
			printf("ADD e%cx, 1\n", c);
			printf("JMP start_loop\n");
			printf("end_loop:\n");
			ok_loop = 0;
			continue;
		}
	}
	return 0;
}
