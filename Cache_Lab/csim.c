#include "cachelab.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>

typedef struct {
	int valid;
	unsigned long long tag;
	int lru;
} Line;

typedef struct {
	Line* set;
} Set;


void setCache(Set** Cache, int* s, int* E);
void accessCache(Set* Cache, unsigned long long addr, int* s, int* E, int* b, int* hitCount, int* missCount, int* evictionCount, int* verbose, int* timeCounter);
void printFormat();

int main(int argc, char* argv[]) {
	char* tracefile = NULL;
	int s = -1;
	int E = -1;
	int b = -1;

	int hitCount = 0, missCount = 0, evictionCount = 0;
	int timeCounter = 0;
	int verbose = 0;
	Set* Cache;

	char op;
	unsigned long long addr;
	int size;

	int opt;

	while ((opt = getopt(argc, argv, "hvs:E:b:t:")) != -1) {
		switch (opt) {
		case 'h':
			printFormat();
			exit(0);
		case 'v':
			verbose = 1;
			break;
		case 's':
			s = atoi(optarg);
			break;
		case 'E':
			E = atoi(optarg);
			break;
		case 'b':
			b = atoi(optarg);
			break;
		case 't':
			tracefile = optarg;
			break;
		default:
			printFormat();
			exit(1);
		}
	}

	if (s == -1 || E == -1 || b == -1 || tracefile == NULL) {
		printf("./csim: Missing required command line argument\n");
		printFormat();
		exit(1);
	}

	setCache(&Cache, &s, &E);

	FILE* fp = fopen(tracefile, "r");
	if (fp == NULL) {
		perror("Error opening trace file");
		exit(1);
	}

	while (fscanf(fp, " %c %llx,%d", &op, &addr, &size) == 3) {
		if (op == 'I') continue;
		if (verbose) printf("%c %llx,%d", op, addr, size);

		switch (op) {
		case 'L':
		case 'S':
			accessCache(Cache, addr, &s, &E, &b, &hitCount, &missCount, &evictionCount, &verbose, &timeCounter);
			break;
		case 'M':
			accessCache(Cache, addr, &s, &E, &b, &hitCount, &missCount, &evictionCount, &verbose, &timeCounter);
			accessCache(Cache, addr, &s, &E, &b, &hitCount, &missCount, &evictionCount, &verbose, &timeCounter);
			break;
		}
		if (verbose) printf("\n");
	}
	fclose(fp);

	printSummary(hitCount, missCount, evictionCount);

	int S = 1 << s;
	for (int i = 0; i < S; i++) free(Cache[i].set);
	free(Cache);

	return 0;
}

void setCache(Set** Cache, int* s, int* E) {
	int S = 1 << *s; // S = 2^s
	*Cache = (Set*)malloc(S * sizeof(Set));
	for (int i = 0; i < S; i++) {
		(*Cache)[i].set = (Line*)malloc(*E * sizeof(Line));
		for (int j = 0; j < *E; j++) {
			(*Cache)[i].set[j].valid = 0;
			(*Cache)[i].set[j].tag = (unsigned long long) 0;
			(*Cache)[i].set[j].lru = 0;
		}
	}
}


void accessCache(Set* Cache, unsigned long long addr, int* s, int* E, int* b, int* hitCount, int* missCount, int* evictionCount, int* verbose, int* timeCounter) {
	unsigned long long set_bit_maskR = ((unsigned long long)1 << *s) - (unsigned long long)1;
	unsigned long long set_index = (addr >> *b) & set_bit_maskR;
	unsigned long long tag = addr >> (*s + *b);
	Set* setI = &Cache[set_index];

	Line* line;
	int min_lru = 0x7fffffff;
	int isHit = 0;
	int isEmpty = 0;
	int emptyIndex = 0;
	int oldestIndex = 0;

	for (int i = 0; i < *E; i++) {
		line = &setI->set[i];
		if (line->valid) {
			if (line->tag == tag) {
				isHit = 1;
				break;
			}
			if (line->lru < min_lru) {
				min_lru = line->lru;
				oldestIndex = i;
			}
		}
		else if (!isEmpty) {
			isEmpty = 1;
			emptyIndex = i;
		}
	}

	(*timeCounter)++;

	if (isHit) {
		(*hitCount)++;
		line->lru = *timeCounter;
		if (*verbose) printf(" hit");
	}
	else {
		(*missCount)++;
		if (isEmpty) {
			line = &setI->set[emptyIndex];
			line->valid = 1;
			line->tag = tag;
			line->lru = (*timeCounter);
			if (*verbose) printf(" miss");
		}
		else {
			(*evictionCount)++;
			line = &setI->set[oldestIndex];
			line->tag = tag;
			line->lru = *timeCounter;
			if (*verbose) printf(" miss eviction");
		}
	}
}

void printFormat() {
	printf("Usage: ./csim [-hv] -s <num> -E <num> -b <num> -t <file>\n");
	printf("Options:\n");
	printf("  -h         Print this help message.\n");
	printf("  -v         Optional verbose flag.\n");
	printf("  -s <num>   Number of set index bits.\n");
	printf("  -E <num>   Number of lines per set.\n");
	printf("  -b <num>   Number of block offset bits.\n");
	printf("  -t <file>  Trace file.\n\n");
	printf("Examples:\n");
	printf("  linux>  ./csim -s 4 -E 1 -b 4 -t traces/yi.trace\n");
	printf("  linux>  ./csim -v -s 8 -E 2 -b 4 -t traces/yi.trace\n");
}