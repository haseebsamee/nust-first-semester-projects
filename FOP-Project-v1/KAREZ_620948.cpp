#include <iostream>
#include <iomanip>
using namespace std;

// Allowed global constants (no global variables are used)
const int maxMohalla = 25;
const int maxReq = 20;
const int maxGrid = 30;
const int maxBasins = 900;
const int maxRes = 12;
const int maxPipes = 70;
const int maxLine = 101;
const int maxWords = 35;
const long long sigMod = 1000000007;
const long long walkMod = 1000003;

// =========================================================================
// Part 0 - Function Prototypes
// =========================================================================

// Part 0
void computeVariables(long long id, long long &n, long long &pct, long long &var,
                      long long &m, long long &q, long long &rows, long long &cols,
                      long long &sm, long long &dir, long long &kw, long long &kb,
                      long long &nr, long long &walkLen);
long long addSignature(long long sig, long long value);
long long calcP0Signature(long long params[]);
long long nextRandom(long long &state);
long long rnd(long long &state, long long low, long long high);
void startPart(long long &state, long long id, long long partNum);
long long myAbs(long long value);
long long runPart0(long long id, bool doPrint);

// Part 1
long long getTypeNumber(char typeChar);
void generateMohallaCode(int index, long long &state, char codes[][7]);
void buildPart1(long long id, long long &n, char typeArray[], long long sizeArray[],
                char codes[][7], long long lrArray[], long long lcArray[],
                long long demandArray[], long long &totalDemand, long long &sigP1);
void printPart1(long long n, char typeArray[], long long sizeArray[], char codes[][7],
                long long lrArray[], long long lcArray[], long long demandArray[],
                long long totalDemand, long long sigP1);
long long runPart1(long long id, bool doPrint);

// Part 2
void sortOrderA(long long n, long long var, char typeArray[],
                long long demandArray[], int arrangement[]);
void distributeA(long long n, long long availWater, long long demandArray[],
                 int arrangement[], long long allocation[]);
void distributeB(long long n, long long availWater, long long totalDemand,
                 long long demandArray[], long long allocation[]);
void distributeC(long long n, long long availWater, long long demandArray[],
                 long long allocation[]);
void findMeasures(long long n, long long demandArray[], long long allocation[],
                  long long &fullCount, long long &zeroCount,
                  long long &minPct, long long &avgPct);
void copyAndSort(long long n, long long demandArray[], long long sortedDemands[]);
long long binarySearchCount(long long n, long long sortedDemands[],
                            long long limitX, long long &comparisons);
long long linearSearchCount(long long n, long long sortedDemands[],
                            long long limitX, long long &comparisons);
long long calcP2Signature(long long n, long long availWater, long long allocA[],
                          long long allocB[], long long measA[], long long measB[],
                          long long xVals[], long long answers[],
                          long long binComp[], long long linComp[]);
void printPart2(long long n, long long availWater, int arrangement[],
                long long demandArray[], long long allocA[], long long allocB[],
                long long allocC[], long long measA[], long long measB[],
                long long measC[], long long xVals[], long long ansBin[],
                long long ansLin[], long long binComp[], long long linComp[],
                long long sigP2);
long long runPart2(long long id, bool doPrint);

// Part 3
void searchTanker(int index, int count, long long cap, long long reqSize[],
                  long long reqPri[], long long suffixPri[], long long curLitres,
                  long long curPri, int curTake[], long long &bestLitres,
                  long long &bestPri, int bestTake[], long long &calls, int version);
void runTankerVersion(int count, long long cap, long long reqSize[],
                      long long reqPri[], long long &bestLitres, long long &bestPri,
                      int bestTake[], long long &calls, int version);
bool isSameGroup(int count, long long lit1, long long pri1, int take1[],
                 long long lit2, long long pri2, int take2[]);
long long calcP3Signature(int m, long long reqSize[], long long reqPri[],
                          int bestTake[], long long bestPri, long long bestLitres,
                          long long calls1, long long calls2, long long calls3,
                          long long q4, int smallTake[], long long smallPri,
                          long long smallLitres, long long smallCalls);
void printPart3(int m, long long reqSize[], long long reqPri[], int bestTake[],
                long long bestLitres, long long bestPri, long long calls1,
                long long calls2, long long calls3, bool allMatch, long long q4,
                int smallTake[], long long smallLitres, long long smallPri,
                long long smallCalls, long long sigP3);
long long runPart3(long long id, bool doPrint);

// Part 4
void getDirOrder(int dir, int dr[], int dc[], char dirArrows[]);
void smoothHeights(int rows, int cols, int sm, long long heights[][maxGrid]);
void generateMapData(long long id, int rows, int cols, int sm, int kw, int kb,
                     long long heights[][maxGrid], int cellType[][maxGrid],
                     long long rain[][maxGrid]);
void getNextFlowCell(int r, int c, int rows, int cols, long long heights[][maxGrid],
                     int cellType[][maxGrid], int dir, int &nextR,
                     int &nextC, char &arrow);
void findSinkMemo(int r, int c, int rows, int cols, long long heights[][maxGrid],
                  int cellType[][maxGrid], int dir, int memoR[][maxGrid],
                  int memoC[][maxGrid], int &sinkR, int &sinkC, long long &calls);
void findSinkNoMemo(int r, int c, int rows, int cols, long long heights[][maxGrid],
                    int cellType[][maxGrid], int dir, int &sinkR,
                    int &sinkC, long long &calls);
void sortSinks(long long heights[][maxGrid], int numBasins, int sinkR[], int sinkC[]);
void collectBasins(int rows, int cols, long long heights[][maxGrid],
                   int cellType[][maxGrid], long long rain[][maxGrid],
                   int memoR[][maxGrid], int memoC[][maxGrid],
                   char basinMap[][maxGrid], int &numBasins,
                   int sinkR[], int sinkC[], char basinName[],
                   int basinCells[], long long basinWater[]);
void solveMap(int rows, int cols, int dir, long long heights[][maxGrid],
              int cellType[][maxGrid], long long rain[][maxGrid],
              char flowMap[][maxGrid], char basinMap[][maxGrid],
              int &numBasins, int sinkR[], int sinkC[], char basinName[],
              int basinCells[], long long basinWater[],
              long long &callsMemo, long long &callsNoMemo);
void buildPart4(long long id, int &rows, int &cols, long long heights[][maxGrid],
                int cellType[][maxGrid], char flowMap[][maxGrid],
                char basinMap[][maxGrid], int &numBasins, int sinkR[], int sinkC[],
                char basinName[], int basinCells[], long long basinWater[],
                long long &callsMemo, long long &callsNoMemo);
long long calcP4Signature(int rows, int cols, long long heights[][maxGrid],
                          char basinMap[][maxGrid], int numBasins,
                          int sinkR[], int sinkC[], int basinCells[],
                          long long basinWater[], long long callsMemo,
                          long long callsNoMemo);
void printMapGrids(int rows, int cols, long long heights[][maxGrid],
                   char flowMap[][maxGrid], char basinMap[][maxGrid],
                   bool showHeights);
void printBasinTable(long long heights[][maxGrid], int cellType[][maxGrid],
                     int numBasins, int sinkR[], int sinkC[], char basinName[],
                     int basinCells[], long long basinWater[],
                     long long callsMemo, long long callsNoMemo);
long long runPart4(long long id, bool doPrint);

// Part 5
void matMultiply(int nr, long long mat1[][maxRes], long long mat2[][maxRes],
                 long long result[][maxRes], long long &mulCount);
void matPower(int nr, long long base[][maxRes], long long exp,
              long long result[][maxRes], long long &mulCount);
long long calcDet(long long mat[][maxRes], int size, long long &detCalls);
void visitReservoir(int u, int nr, int subAdj[][maxRes], int visited[]);
void tryPipeGroups(int startIdx, int chosenCount, int need, int numPipes,
                   int nr, int pipeU[], int pipeV[], int chosen[],
                   long long &groupsChecked, long long &plansFound);
void solvePipePlans(int nr, int numPipes, long long adj[][maxRes],
                    int pipeU[], int pipeV[], long long &plansDet,
                    long long &detCalls, long long &groupsChecked,
                    long long &plansMethod2);
void buildPipeList(int nr, long long adj[][maxRes], int pipeU[],
                   int pipeV[], int &numPipes);
void printMatrix(int nr, long long mat[][maxRes], int width);
long long calcP5Signature(int nr, int numPipes, int pipeU[], int pipeV[],
                          long long walks[][maxRes], long long mul1,
                          long long mul2, long long plansDet, long long detCalls,
                          long long groupsChecked, long long plansMethod2);
void printPart5(int nr, int numPipes, int pipeU[], int pipeV[],
                long long adj[][maxRes], long long sqDiag[],
                long long walks[][maxRes], long long mul1, long long mul2,
                long long plansDet, long long detCalls, long long groupsChecked,
                long long plansMethod2, long long sigP5);
long long runPart5(long long id, bool doPrint);

// Part 6
int strLength(const char text[]);
int strCompare(const char first[], const char second[]);
void strCopy(char dest[], const char src[]);
void toUpperText(char text[]);
int splitWords(const char line[], char words[][maxLine], int maxCount);
bool parseNumber(const char text[], long long &value);
void appendIntToText(char dest[], int &pos, int number);
void encodeSmsReport(long long id, int rows, int cols, char basinMap[][maxGrid],
                     char report[], long long &reportLen,
                     long long &smsNeeded, long long &reportHash);
bool verifySmsRoundTrip(const char report[], int rows, int cols,
                        char basinMap[][maxGrid]);
void computeBasinSupply(long long n, int rows, int cols, long long lrArray[],
                        long long lcArray[], long long demandArray[],
                        char basinMap[][maxGrid], int numBasins,
                        char basinName[], long long basinWater[],
                        char mohallaBasin[], long long supply[],
                        long long &delivered, long long &cutOffCount,
                        long long &waterLeft);
long long calcP6Signature(long long n, long long reportLen, long long smsNeeded,
                          long long reportHash, char mohallaBasin[],
                          long long supply[], long long delivered,
                          long long waterLeft);
void printPart6(long long n, const char report[], long long reportLen,
                long long smsNeeded, long long reportHash, bool roundTripOk,
                char codes[][7], char mohallaBasin[], long long demandArray[],
                long long supply[], long long delivered, long long cutOffCount,
                long long waterLeft, long long sigP6);
long long runPart6(long long id, bool doPrint);
void runAllOrSign(long long id, bool showParts);
void printHelp();
void handleFind(long long id, const char rawCode[]);
void handleTestMap(long long id, int rows, int cols);
void handleTestPipes(int n, int m);
int getCommandId(const char cmd[]);
void handleCommand(int cmdId, char words[][maxLine], int wordCount,
                   long long &currentId, bool &hasId, bool &running);
void runControlRoom();

// =========================================================================
// Part 0 - Function Definitions
// =========================================================================

// Computes all 13 personal parameters from id and returns them via reference parameters.
void computeVariables(long long id, long long &n, long long &pct, long long &var,
                      long long &m, long long &q, long long &rows, long long &cols,
                      long long &sm, long long &dir, long long &kw, long long &kb,
                      long long &nr, long long &walkLen)
{
    n = 12 + id % 7;
    pct = 40 + id % 31;
    var = id % 2;
    m = 10 + id % 6;
    q = 12000 + 500 * (id % 13);
    rows = 12 + id % 5;
    cols = 16 + (id / 10) % 7;
    sm = 5 + (id / 100) % 3;
    dir = id % 8;
    kw = 2 + (id / 1000) % 3;
    kb = 3 + (id / 10000) % 4;
    nr = 6 + (id / 7) % 3;
    walkLen = 20 + id % 11;
}

// Adds one non-negative value to running signature sig and returns the updated signature.
long long addSignature(long long sig, long long value)
{
    return (sig * 31 + value) % sigMod;
}

// Takes the array of 13 parameters and returns the Part 0 signature.
long long calcP0Signature(long long params[])
{
    long long sig = 0;
    for (int i = 0; i < 13; i++)
    {
        sig = addSignature(sig, params[i]);
    }
    return sig;
}

// Updates the random generator state by one step and returns the new state.
long long nextRandom(long long &state)
{
    state = (state * 48271) % 2147483647;
    return state;
}

// Uses state to return a pseudo-random whole number from low to high inclusive.
long long rnd(long long &state, long long low, long long high)
{
    return low + nextRandom(state) % (high - low + 1);
}

// Seeds state for partNum using id and runs 10 warm-up calls of nextRandom.
void startPart(long long &state, long long id, long long partNum)
{
    state = id * 10 + partNum;
    for (int i = 0; i < 10; i++)
    {
        nextRandom(state);
    }
}

// Takes a whole number value and returns its absolute value.
long long myAbs(long long value)
{
    if (value < 0)
    {
        return -value;
    }
    return value;
}

// Computes Part 0 from id, prints parameters if doPrint is true, and returns P0 signature.
long long runPart0(long long id, bool doPrint)
{
    long long n, pct, var, m, q, rows, cols, sm, dir, kw, kb, nr, walkLen;
    computeVariables(id, n, pct, var, m, q, rows, cols, sm, dir, kw, kb, nr, walkLen);
    long long params[13] = {n, pct, var, m, q, rows, cols, sm, dir, kw, kb, nr, walkLen};
    long long sigP0 = calcP0Signature(params);
    if (doPrint)
    {
        cout << "--- PART 0: PERSONAL PARAMETERS (ID " << setw(6) << setfill('0')
             << id << setfill(' ') << ") ---" << endl;
        cout << "N = " << n << ", PCT = " << pct << ", VAR = " << var
             << ", M = " << m << ", Q = " << q << endl;
        cout << "R = " << rows << ", C = " << cols << ", SM = " << sm
             << ", DIR = " << dir << ", KW = " << kw << ", KB = " << kb << endl;
        cout << "NR = " << nr << ", K = " << walkLen << endl;
        cout << "P0 SIGNATURE = " << sigP0 << endl;
    }
    return sigP0;
}

// =========================================================================
// Part 1
// =========================================================================

// Takes a mohalla type letter (H, S, R, F) and returns its number (1, 2, 3, 4).
long long getTypeNumber(char typeChar)
{
    if (typeChar == 'H') return 1;
    if (typeChar == 'S') return 2;
    if (typeChar == 'R') return 3;
    return 4;
}

// Generates a unique LL-NNN code at codes[index] using state, redrawing on duplicates.
void generateMohallaCode(int index, long long &state, char codes[][7])
{
    bool duplicate = true;
    while (duplicate)
    {
        char letter1 = (char)('A' + rnd(state, 0, 25));
        char letter2 = (char)('A' + rnd(state, 0, 25));
        long long num = rnd(state, 100, 999);
        codes[index][0] = letter1;
        codes[index][1] = letter2;
        codes[index][2] = '-';
        codes[index][3] = (char)('0' + (num / 100));
        codes[index][4] = (char)('0' + (num / 10) % 10);
        codes[index][5] = (char)('0' + (num % 10));
        codes[index][6] = '\0';
        duplicate = false;
        for (int j = 0; j < index; j++)
        {
            if (strCompare(codes[j], codes[index]) == 0)
            {
                duplicate = true;
                break;
            }
        }
    }
}

// Builds all Part 1 mohalla arrays from id and outputs n, totalDemand, and sigP1.
void buildPart1(long long id, long long &n, char typeArray[], long long sizeArray[],
                char codes[][7], long long lrArray[], long long lcArray[],
                long long demandArray[], long long &totalDemand, long long &sigP1)
{
    n = 12 + id % 7;
    long long state = 0;
    startPart(state, id, 1);
    totalDemand = 0;
    long long sig = 0;
    for (int i = 0; i < n; i++)
    {
        long long t = rnd(state, 1, 100);
        long long rate = 75;
        if (t <= 8) { typeArray[i] = 'H'; sizeArray[i] = rnd(state, 50, 400); rate = 120; }
        else if (t <= 20) { typeArray[i] = 'S'; sizeArray[i] = rnd(state, 200, 1500); rate = 20; }
        else if (t <= 40) { typeArray[i] = 'F'; sizeArray[i] = rnd(state, 5, 60); rate = 3000; }
        else { typeArray[i] = 'R'; sizeArray[i] = rnd(state, 300, 6000); rate = 75; }
        generateMohallaCode(i, state, codes);
        lrArray[i] = rnd(state, 0, 99);
        lcArray[i] = rnd(state, 0, 99);
        demandArray[i] = sizeArray[i] * rate;
        totalDemand = totalDemand + demandArray[i];
        sig = addSignature(sig, getTypeNumber(typeArray[i]));
        sig = addSignature(sig, sizeArray[i]);
        for (int k = 0; k < 6; k++) sig = addSignature(sig, (long long)codes[i][k]);
        sig = addSignature(sig, lrArray[i]);
        sig = addSignature(sig, lcArray[i]);
        sig = addSignature(sig, demandArray[i]);
    }
    sigP1 = addSignature(sig, totalDemand);
}

// Prints the Part 1 mohalla table, type totals in H S R F order, total demand, and sigP1.
void printPart1(long long n, char typeArray[], long long sizeArray[], char codes[][7],
                long long lrArray[], long long lcArray[], long long demandArray[],
                long long totalDemand, long long sigP1)
{
    cout << "--- PART 1: THE PEOPLE OF THE VALLEY ---" << endl;
    cout << setw(4) << "No" << setw(9) << "Code" << setw(6) << "Type"
         << setw(8) << "Size" << setw(12) << "Demand" << setw(12) << "Location" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(4) << (i + 1) << setw(9) << codes[i] << setw(6) << typeArray[i]
             << setw(8) << sizeArray[i] << setw(12) << demandArray[i]
             << "   (" << setw(2) << lrArray[i] << ", " << setw(2) << lcArray[i] << ")" << endl;
    }
    char order[4] = {'H', 'S', 'R', 'F'};
    cout << "Summary by type:" << endl;
    for (int k = 0; k < 4; k++)
    {
        int count = 0;
        long long sumDemand = 0;
        for (int i = 0; i < n; i++)
        {
            if (typeArray[i] == order[k]) { count++; sumDemand += demandArray[i]; }
        }
        cout << "  Type " << order[k] << ": count = " << count << ", total demand = " << sumDemand << endl;
    }
    cout << "Total Valley Demand D = " << totalDemand << endl;
    cout << "P1 SIGNATURE = " << sigP1 << endl;
}

// Runs Part 1 for id, prints results if doPrint is true, and returns the P1 signature.
long long runPart1(long long id, bool doPrint)
{
    long long n, sizeArray[maxMohalla], lrArray[maxMohalla], lcArray[maxMohalla];
    long long demandArray[maxMohalla], totalDemand, sigP1;
    char typeArray[maxMohalla], codes[maxMohalla][7];
    buildPart1(id, n, typeArray, sizeArray, codes, lrArray, lcArray, demandArray, totalDemand, sigP1);
    if (doPrint)
    {
        printPart1(n, typeArray, sizeArray, codes, lrArray, lcArray, demandArray, totalDemand, sigP1);
    }
    return sigP1;
}

// =========================================================================
// Part 2
// =========================================================================

// Sorts mohalla indices into Policy A serving order inside arrangement without changing input arrays.
void sortOrderA(long long n, long long var, char typeArray[],
                long long demandArray[], int arrangement[])
{
    for (int i = 0; i < n; i++) arrangement[i] = i;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            int first = arrangement[j];
            int second = arrangement[j + 1];
            bool needSwap = false;
            if (getTypeNumber(typeArray[first]) > getTypeNumber(typeArray[second]))
            {
                needSwap = true;
            }
            else if (typeArray[first] == typeArray[second])
            {
                if (var == 0 && demandArray[first] > demandArray[second]) needSwap = true;
                else if (var == 1 && demandArray[first] < demandArray[second]) needSwap = true;
            }
            if (needSwap)
            {
                arrangement[j] = second;
                arrangement[j + 1] = first;
            }
        }
    }
}

// Allocates availWater following Policy A serving order and stores litres in allocation.
void distributeA(long long n, long long availWater, long long demandArray[],
                 int arrangement[], long long allocation[])
{
    long long remaining = availWater;
    for (int i = 0; i < n; i++)
    {
        int idx = arrangement[i];
        if (remaining >= demandArray[idx])
        {
            allocation[idx] = demandArray[idx];
            remaining = remaining - demandArray[idx];
        }
        else
        {
            allocation[idx] = remaining;
            remaining = 0;
        }
    }
}

// Allocates availWater proportionally using Policy B (largest remainder) into allocation.
void distributeB(long long n, long long availWater, long long totalDemand,
                 long long demandArray[], long long allocation[])
{
    long long rem[maxMohalla];
    long long totalUsed = 0;
    for (int i = 0; i < n; i++)
    {
        allocation[i] = (availWater * demandArray[i]) / totalDemand;
        rem[i] = (availWater * demandArray[i]) % totalDemand;
        totalUsed = totalUsed + allocation[i];
    }
    long long left = availWater - totalUsed;
    for (int k = 0; k < left; k++)
    {
        int best = -1;
        for (int i = 0; i < n; i++)
        {
            if (rem[i] != -1 && (best == -1 || rem[i] > rem[best]))
            {
                best = i;
            }
        }
        allocation[best] = allocation[best] + 1;
        rem[best] = -1;
    }
}

// Allocates availWater using Policy C (equal-litre water-filling rounds) into allocation.
void distributeC(long long n, long long availWater, long long demandArray[],
                 long long allocation[])
{
    long long waterLeft = availWater;
    long long mohallasLeft = n;
    for (int i = 0; i < n; i++) allocation[i] = 0;
    while (waterLeft > 0 && mohallasLeft > 0)
    {
        long long share = waterLeft / mohallasLeft;
        long long extra = waterLeft % mohallasLeft;
        mohallasLeft = 0;
        for (int i = 0; i < n; i++)
        {
            if (allocation[i] < demandArray[i])
            {
                long long give = share;
                if (extra > 0) { give++; extra--; }
                if (give > demandArray[i] - allocation[i]) give = demandArray[i] - allocation[i];
                allocation[i] = allocation[i] + give;
                waterLeft = waterLeft - give;
                if (allocation[i] < demandArray[i]) mohallasLeft++;
            }
        }
    }
}

// Computes fullCount, zeroCount, minPct, and avgPct for one policy allocation via references.
void findMeasures(long long n, long long demandArray[], long long allocation[],
                  long long &fullCount, long long &zeroCount,
                  long long &minPct, long long &avgPct)
{
    fullCount = 0;
    zeroCount = 0;
    minPct = 101;
    long long totalPercent = 0;
    for (int i = 0; i < n; i++)
    {
        long long percent = allocation[i] * 100 / demandArray[i];
        if (allocation[i] == demandArray[i]) fullCount++;
        if (allocation[i] == 0) zeroCount++;
        if (percent < minPct) minPct = percent;
        totalPercent = totalPercent + percent;
    }
    avgPct = totalPercent / n;
}

// Copies demandArray into sortedDemands and sorts it in ascending order using bubble sort.
void copyAndSort(long long n, long long demandArray[], long long sortedDemands[])
{
    for (int i = 0; i < n; i++) sortedDemands[i] = demandArray[i];
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (sortedDemands[j] > sortedDemands[j + 1])
            {
                long long temp = sortedDemands[j];
                sortedDemands[j] = sortedDemands[j + 1];
                sortedDemands[j + 1] = temp;
            }
        }
    }
}

// Counts demands <= limitX using binary search and returns the count plus comparison count.
long long binarySearchCount(long long n, long long sortedDemands[],
                            long long limitX, long long &comparisons)
{
    long long low = 0;
    long long high = n;
    comparisons = 0;
    while (low < high)
    {
        long long middle = (low + high) / 2;
        comparisons++;
        if (sortedDemands[middle] <= limitX) low = middle + 1;
        else high = middle;
    }
    return low;
}

// Counts demands <= limitX using linear search and returns the count plus comparison count.
long long linearSearchCount(long long n, long long sortedDemands[],
                            long long limitX, long long &comparisons)
{
    long long pos = 0;
    comparisons = 0;
    while (pos < n)
    {
        comparisons++;
        if (sortedDemands[pos] > limitX) break;
        pos++;
    }
    return pos;
}

// Calculates and returns the Part 2 signature from Policies A and B, measures, and searches.
long long calcP2Signature(long long n, long long availWater, long long allocA[],
                          long long allocB[], long long measA[], long long measB[],
                          long long xVals[], long long answers[],
                          long long binComp[], long long linComp[])
{
    long long sig = addSignature(0, availWater);
    for (int i = 0; i < n; i++) sig = addSignature(sig, allocA[i]);
    for (int i = 0; i < n; i++) sig = addSignature(sig, allocB[i]);
    for (int i = 0; i < 4; i++) sig = addSignature(sig, measA[i]);
    for (int i = 0; i < 4; i++) sig = addSignature(sig, measB[i]);
    for (int i = 0; i < 3; i++)
    {
        sig = addSignature(sig, xVals[i]);
        sig = addSignature(sig, answers[i]);
        sig = addSignature(sig, binComp[i]);
        sig = addSignature(sig, linComp[i]);
    }
    return sig;
}

// Prints Part 2 available water, Policy A order, allocation table, measures, searches, and sigP2.
void printPart2(long long n, long long availWater, int arrangement[],
                long long demandArray[], long long allocA[], long long allocB[],
                long long allocC[], long long measA[], long long measB[],
                long long measC[], long long xVals[], long long ansBin[],
                long long ansLin[], long long binComp[], long long linComp[],
                long long sigP2)
{
    cout << "--- PART 2: SHARING THE WATER FAIRLY ---" << endl;
    cout << "Available Water V = " << availWater << endl;
    cout << "Policy A order:";
    for (int i = 0; i < n; i++) cout << " " << (arrangement[i] + 1);
    cout << endl;
    cout << setw(4) << "No" << setw(12) << "Demand" << setw(12) << "Policy A"
         << setw(12) << "Policy B" << setw(12) << "Policy C" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(4) << (i + 1) << setw(12) << demandArray[i] << setw(12) << allocA[i]
             << setw(12) << allocB[i] << setw(12) << allocC[i] << endl;
    }
    cout << "Policy A: FULL=" << measA[0] << " ZERO=" << measA[1]
         << " MIN%=" << measA[2] << " AVG%=" << measA[3] << endl;
    cout << "Policy B: FULL=" << measB[0] << " ZERO=" << measB[1]
         << " MIN%=" << measB[2] << " AVG%=" << measB[3] << endl;
    cout << "Policy C: FULL=" << measC[0] << " ZERO=" << measC[1]
         << " MIN%=" << measC[2] << " AVG%=" << measC[3] << endl;
    for (int i = 0; i < 3; i++)
    {
        cout << "X" << (i + 1) << " = " << xVals[i] << ": binary ans=" << ansBin[i]
             << " (" << binComp[i] << " comps), linear ans=" << ansLin[i]
             << " (" << linComp[i] << " comps)" << endl;
    }
    cout << "P2 SIGNATURE = " << sigP2 << endl;
}

// Runs Part 2 for id, prints results if doPrint is true, and returns the P2 signature.
long long runPart2(long long id, bool doPrint)
{
    long long n, sizeArray[maxMohalla], lrArray[maxMohalla], lcArray[maxMohalla];
    long long demandArray[maxMohalla], totalDemand, sigP1;
    char typeArray[maxMohalla], codes[maxMohalla][7];
    buildPart1(id, n, typeArray, sizeArray, codes, lrArray, lcArray, demandArray, totalDemand, sigP1);
    long long pct = 40 + id % 31, var = id % 2;
    long long availWater = totalDemand * pct / 100;
    int arrangement[maxMohalla];
    long long allocA[maxMohalla], allocB[maxMohalla], allocC[maxMohalla];
    long long measA[4], measB[4], measC[4], sortedDemands[maxMohalla];
    sortOrderA(n, var, typeArray, demandArray, arrangement);
    distributeA(n, availWater, demandArray, arrangement, allocA);
    distributeB(n, availWater, totalDemand, demandArray, allocB);
    distributeC(n, availWater, demandArray, allocC);
    findMeasures(n, demandArray, allocA, measA[0], measA[1], measA[2], measA[3]);
    findMeasures(n, demandArray, allocB, measB[0], measB[1], measB[2], measB[3]);
    findMeasures(n, demandArray, allocC, measC[0], measC[1], measC[2], measC[3]);
    copyAndSort(n, demandArray, sortedDemands);
    long long xVals[3] = {availWater / n, 50000, 250000};
    long long ansBin[3], ansLin[3], binComp[3], linComp[3];
    for (int i = 0; i < 3; i++)
    {
        ansBin[i] = binarySearchCount(n, sortedDemands, xVals[i], binComp[i]);
        ansLin[i] = linearSearchCount(n, sortedDemands, xVals[i], linComp[i]);
    }
    long long sigP2 = calcP2Signature(n, availWater, allocA, allocB, measA, measB, xVals, ansBin, binComp, linComp);
    if (doPrint)
    {
        printPart2(n, availWater, arrangement, demandArray, allocA, allocB, allocC,
                   measA, measB, measC, xVals, ansBin, ansLin, binComp, linComp, sigP2);
    }
    return sigP2;
}

// =========================================================================
// Part 3
// =========================================================================

// Recursively tries TAKE then SKIP for each request and updates best group and call count.
void searchTanker(int index, int count, long long cap, long long reqSize[],
                  long long reqPri[], long long suffixPri[], long long curLitres,
                  long long curPri, int curTake[], long long &bestLitres,
                  long long &bestPri, int bestTake[], long long &calls, int version)
{
    calls++;
    if (version == 3 && curPri + suffixPri[index] < bestPri) return;
    if (index == count)
    {
        if (curLitres <= cap)
        {
            if (curPri > bestPri || (curPri == bestPri && curLitres < bestLitres))
            {
                bestPri = curPri;
                bestLitres = curLitres;
                for (int i = 0; i < count; i++) bestTake[i] = curTake[i];
            }
        }
        return;
    }
    if (version == 1 || curLitres + reqSize[index] <= cap)
    {
        curTake[index] = 1;
        searchTanker(index + 1, count, cap, reqSize, reqPri, suffixPri,
                     curLitres + reqSize[index], curPri + reqPri[index], curTake,
                     bestLitres, bestPri, bestTake, calls, version);
    }
    curTake[index] = 0;
    searchTanker(index + 1, count, cap, reqSize, reqPri, suffixPri,
                 curLitres, curPri, curTake, bestLitres, bestPri, bestTake, calls, version);
}

// Sets up suffix priorities and runs one tanker search version, returning best result and calls.
void runTankerVersion(int count, long long cap, long long reqSize[],
                      long long reqPri[], long long &bestLitres, long long &bestPri,
                      int bestTake[], long long &calls, int version)
{
    long long suffixPri[maxReq + 1];
    int curTake[maxReq];
    suffixPri[count] = 0;
    for (int i = count - 1; i >= 0; i--)
    {
        suffixPri[i] = suffixPri[i + 1] + reqPri[i];
        curTake[i] = 0;
        bestTake[i] = 0;
    }
    bestLitres = 0;
    bestPri = 0;
    calls = 0;
    searchTanker(0, count, cap, reqSize, reqPri, suffixPri, 0, 0, curTake,
                 bestLitres, bestPri, bestTake, calls, version);
}

// Compares two tanker selections and returns true if litres, priority, and chosen items match.
bool isSameGroup(int count, long long lit1, long long pri1, int take1[],
                 long long lit2, long long pri2, int take2[])
{
    if (lit1 != lit2 || pri1 != pri2) return false;
    for (int i = 0; i < count; i++)
    {
        if (take1[i] != take2[i]) return false;
    }
    return true;
}

// Calculates and returns the Part 3 signature from requests, best load, calls, and small test.
long long calcP3Signature(int m, long long reqSize[], long long reqPri[],
                          int bestTake[], long long bestPri, long long bestLitres,
                          long long calls1, long long calls2, long long calls3,
                          long long q4, int smallTake[], long long smallPri,
                          long long smallLitres, long long smallCalls)
{
    long long sig = 0;
    for (int i = 0; i < m; i++)
    {
        sig = addSignature(sig, reqSize[i]);
        sig = addSignature(sig, reqPri[i]);
    }
    for (int i = 0; i < m; i++) if (bestTake[i] == 1) sig = addSignature(sig, i + 1);
    sig = addSignature(sig, bestPri);
    sig = addSignature(sig, bestLitres);
    sig = addSignature(sig, calls1);
    sig = addSignature(sig, calls2);
    sig = addSignature(sig, calls3);
    sig = addSignature(sig, q4);
    for (int i = 0; i < 4; i++) if (smallTake[i] == 1) sig = addSignature(sig, i + 1);
    sig = addSignature(sig, smallPri);
    sig = addSignature(sig, smallLitres);
    sig = addSignature(sig, smallCalls);
    return sig;
}

// Prints Part 3 request list, best load, version call counts, match status, small test, and sigP3.
void printPart3(int m, long long reqSize[], long long reqPri[], int bestTake[],
                long long bestLitres, long long bestPri, long long calls1,
                long long calls2, long long calls3, bool allMatch, long long q4,
                int smallTake[], long long smallLitres, long long smallPri,
                long long smallCalls, long long sigP3)
{
    cout << "--- PART 3: THE EMERGENCY TANKER ---" << endl;
    cout << setw(4) << "Req" << setw(10) << "Litres" << setw(10) << "Priority" << endl;
    for (int i = 0; i < m; i++)
    {
        cout << setw(4) << (i + 1) << setw(10) << reqSize[i] << setw(10) << reqPri[i] << endl;
    }
    cout << "Best group:";
    for (int i = 0; i < m; i++) if (bestTake[i] == 1) cout << " " << (i + 1);
    cout << " (litres=" << bestLitres << ", priority=" << bestPri << ")" << endl;
    cout << "Calls: Version 1 = " << calls1 << ", Version 2 = " << calls2
         << ", Version 3 = " << calls3 << endl;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (allMatch ? "YES" : "NO") << endl;
    cout << "Small test (Q4=" << q4 << "): best group";
    for (int i = 0; i < 4; i++) if (smallTake[i] == 1) cout << " " << (i + 1);
    cout << " (litres=" << smallLitres << ", priority=" << smallPri
         << ", calls=" << smallCalls << ")" << endl;
    cout << "P3 SIGNATURE = " << sigP3 << endl;
}

// Runs Part 3 for id, prints results if doPrint is true, and returns the P3 signature.
long long runPart3(long long id, bool doPrint)
{
    int m = (int)(10 + id % 6);
    long long q = 12000 + 500 * (id % 13);
    long long state = 0, reqSize[maxReq], reqPri[maxReq];
    startPart(state, id, 3);
    for (int i = 0; i < m; i++)
    {
        reqSize[i] = rnd(state, 10, 90) * 100;
        reqPri[i] = rnd(state, 1, 9);
    }
    long long lit1, pri1, calls1, lit2, pri2, calls2, lit3, pri3, calls3;
    int take1[maxReq], take2[maxReq], take3[maxReq], smallTake[maxReq];
    runTankerVersion(m, q, reqSize, reqPri, lit1, pri1, take1, calls1, 1);
    runTankerVersion(m, q, reqSize, reqPri, lit2, pri2, take2, calls2, 2);
    runTankerVersion(m, q, reqSize, reqPri, lit3, pri3, take3, calls3, 3);
    bool allMatch = isSameGroup(m, lit1, pri1, take1, lit2, pri2, take2) &&
                    isSameGroup(m, lit1, pri1, take1, lit3, pri3, take3);
    long long q4 = (reqSize[0] + reqSize[1] + reqSize[2] + reqSize[3]) / 2;
    long long smallLitres, smallPri, smallCalls;
    runTankerVersion(4, q4, reqSize, reqPri, smallLitres, smallPri, smallTake, smallCalls, 2);
    long long sigP3 = calcP3Signature(m, reqSize, reqPri, take1, pri1, lit1,
                                      calls1, calls2, calls3, q4, smallTake,
                                      smallPri, smallLitres, smallCalls);
    if (doPrint)
    {
        printPart3(m, reqSize, reqPri, take1, lit1, pri1, calls1, calls2, calls3,
                   allMatch, q4, smallTake, smallLitres, smallPri, smallCalls, sigP3);
    }
    return sigP3;
}

// =========================================================================
// Part 4
// =========================================================================

// Takes direction code dir (0..7) and fills dr, dc, and dirArrows in the required priority order.
void getDirOrder(int dir, int dr[], int dc[], char dirArrows[])
{
    const int baseR[4] = {-1, 0, 1, 0};
    const int baseC[4] = {0, 1, 0, -1};
    const char baseA[4] = {'^', '>', 'v', '<'};
    const int table[8][4] = {
        {0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2},
        {0, 3, 2, 1}, {3, 2, 1, 0}, {2, 1, 0, 3}, {1, 0, 3, 2}
    };
    for (int k = 0; k < 4; k++)
    {
        int d = table[dir][k];
        dr[k] = baseR[d];
        dc[k] = baseC[d];
        dirArrows[k] = baseA[d];
    }
}

// Smooths the rows x cols height grid sm times using a temporary 2-D array.
void smoothHeights(int rows, int cols, int sm, long long heights[][maxGrid])
{
    long long nextH[maxGrid][maxGrid];
    for (int round = 0; round < sm; round++)
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                long long sum = heights[i][j];
                int count = 1;
                if (i > 0) { sum += heights[i - 1][j]; count++; }
                if (j + 1 < cols) { sum += heights[i][j + 1]; count++; }
                if (i + 1 < rows) { sum += heights[i + 1][j]; count++; }
                if (j > 0) { sum += heights[i][j - 1]; count++; }
                nextH[i][j] = sum / count;
            }
        }
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++) heights[i][j] = nextH[i][j];
        }
    }
}

// Generates heights, smoothed terrain, valley slope, wells, rocks, and storm rain from id.
void generateMapData(long long id, int rows, int cols, int sm, int kw, int kb,
                     long long heights[][maxGrid], int cellType[][maxGrid],
                     long long rain[][maxGrid])
{
    long long state = 0;
    startPart(state, id, 4);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            heights[i][j] = rnd(state, 0, 499);
            cellType[i][j] = 0;
        }
    }
    smoothHeights(rows, cols, sm, heights);
    long long cr = rnd(state, 0, rows - 1), cc = rnd(state, 0, cols - 1);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            heights[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
        }
    }
    for (int w = 0; w < kw + kb; w++)
    {
        int r, c;
        do
        {
            r = (int)rnd(state, 0, rows - 1);
            c = (int)rnd(state, 0, cols - 1);
        } while (cellType[r][c] != 0);
        cellType[r][c] = (w < kw) ? 1 : 2;
    }
    long long sr = rnd(state, 0, rows - 1), sc = rnd(state, 0, cols - 1);
    long long stormRain = rnd(state, 60, 120);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            long long val = stormRain - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (cellType[i][j] == 2 || val < 0) ? 0 : val;
        }
    }
}

// Finds the strictly lowest non-rock neighbour of (r, c) in dir order, outputting nextR, nextC, arrow.
void getNextFlowCell(int r, int c, int rows, int cols, long long heights[][maxGrid],
                     int cellType[][maxGrid], int dir, int &nextR,
                     int &nextC, char &arrow)
{
    nextR = -1;
    nextC = -1;
    if (cellType[r][c] == 2) { arrow = '#'; return; }
    if (cellType[r][c] == 1) { arrow = 'W'; return; }
    int dr[4], dc[4];
    char dirArrows[4];
    getDirOrder(dir, dr, dc, dirArrows);
    long long bestH = heights[r][c];
    arrow = 'o';
    for (int k = 0; k < 4; k++)
    {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && cellType[nr][nc] != 2)
        {
            if (heights[nr][nc] < bestH)
            {
                bestH = heights[nr][nc];
                nextR = nr;
                nextC = nc;
                arrow = dirArrows[k];
            }
        }
    }
}

// Recursively finds the sink of (r, c) using memo arrays and outputs sinkR, sinkC, and calls.
void findSinkMemo(int r, int c, int rows, int cols, long long heights[][maxGrid],
                  int cellType[][maxGrid], int dir, int memoR[][maxGrid],
                  int memoC[][maxGrid], int &sinkR, int &sinkC, long long &calls)
{
    calls++;
    if (memoR[r][c] != -1)
    {
        sinkR = memoR[r][c];
        sinkC = memoC[r][c];
        return;
    }
    int nextR, nextC;
    char arrow;
    getNextFlowCell(r, c, rows, cols, heights, cellType, dir, nextR, nextC, arrow);
    if (nextR == -1) { sinkR = r; sinkC = c; }
    else findSinkMemo(nextR, nextC, rows, cols, heights, cellType, dir,
                      memoR, memoC, sinkR, sinkC, calls);
    memoR[r][c] = sinkR;
    memoC[r][c] = sinkC;
}

// Recursively finds the sink of (r, c) without memory and outputs sinkR, sinkC, and calls.
void findSinkNoMemo(int r, int c, int rows, int cols, long long heights[][maxGrid],
                    int cellType[][maxGrid], int dir, int &sinkR,
                    int &sinkC, long long &calls)
{
    calls++;
    int nextR, nextC;
    char arrow;
    getNextFlowCell(r, c, rows, cols, heights, cellType, dir, nextR, nextC, arrow);
    if (nextR == -1) { sinkR = r; sinkC = c; return; }
    findSinkNoMemo(nextR, nextC, rows, cols, heights, cellType, dir, sinkR, sinkC, calls);
}

// Sorts sink coordinates in place by lowest height first, then smaller row, then smaller column.
void sortSinks(long long heights[][maxGrid], int numBasins, int sinkR[], int sinkC[])
{
    for (int i = 0; i < numBasins - 1; i++)
    {
        for (int j = 0; j < numBasins - i - 1; j++)
        {
            long long h1 = heights[sinkR[j]][sinkC[j]];
            long long h2 = heights[sinkR[j + 1]][sinkC[j + 1]];
            bool needSwap = (h1 > h2) || (h1 == h2 && sinkR[j] > sinkR[j + 1]) ||
                            (h1 == h2 && sinkR[j] == sinkR[j + 1] && sinkC[j] > sinkC[j + 1]);
            if (needSwap)
            {
                int tr = sinkR[j]; sinkR[j] = sinkR[j + 1]; sinkR[j + 1] = tr;
                int tc = sinkC[j]; sinkC[j] = sinkC[j + 1]; sinkC[j + 1] = tc;
            }
        }
    }
}

// Collects sinks, assigns basin letters, fills basinMap, and totals cell counts and water.
void collectBasins(int rows, int cols, long long heights[][maxGrid],
                   int cellType[][maxGrid], long long rain[][maxGrid],
                   int memoR[][maxGrid], int memoC[][maxGrid],
                   char basinMap[][maxGrid], int &numBasins,
                   int sinkR[], int sinkC[], char basinName[],
                   int basinCells[], long long basinWater[])
{
    numBasins = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (cellType[i][j] != 2 && memoR[i][j] == i && memoC[i][j] == j)
            {
                sinkR[numBasins] = i;
                sinkC[numBasins] = j;
                numBasins++;
            }
        }
    }
    sortSinks(heights, numBasins, sinkR, sinkC);
    for (int k = 0; k < numBasins; k++)
    {
        basinName[k] = (k < 26) ? (char)('A' + k) : ((k < 52) ? (char)('a' + k - 26) : '?');
        basinCells[k] = 0;
        basinWater[k] = 0;
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (cellType[i][j] == 2) { basinMap[i][j] = '#'; continue; }
            for (int k = 0; k < numBasins; k++)
            {
                if (sinkR[k] == memoR[i][j] && sinkC[k] == memoC[i][j])
                {
                    basinMap[i][j] = basinName[k];
                    basinCells[k]++;
                    basinWater[k] += rain[i][j] * 200;
                    break;
                }
            }
        }
    }
}

// Computes flowMap, runs both sink finders, and populates basin results for any rows x cols grid.
void solveMap(int rows, int cols, int dir, long long heights[][maxGrid],
              int cellType[][maxGrid], long long rain[][maxGrid],
              char flowMap[][maxGrid], char basinMap[][maxGrid],
              int &numBasins, int sinkR[], int sinkC[], char basinName[],
              int basinCells[], long long basinWater[],
              long long &callsMemo, long long &callsNoMemo)
{
    int memoR[maxGrid][maxGrid], memoC[maxGrid][maxGrid];
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            memoR[i][j] = -1;
            memoC[i][j] = -1;
            int nextR, nextC;
            getNextFlowCell(i, j, rows, cols, heights, cellType, dir, nextR, nextC, flowMap[i][j]);
        }
    }
    callsMemo = 0;
    callsNoMemo = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (cellType[i][j] != 2)
            {
                int sr1, sc1, sr2, sc2;
                findSinkMemo(i, j, rows, cols, heights, cellType, dir,
                             memoR, memoC, sr1, sc1, callsMemo);
                findSinkNoMemo(i, j, rows, cols, heights, cellType, dir,
                               sr2, sc2, callsNoMemo);
            }
        }
    }
    collectBasins(rows, cols, heights, cellType, rain, memoR, memoC, basinMap,
                  numBasins, sinkR, sinkC, basinName, basinCells, basinWater);
}

// Generates and solves the Part 4 valley map for id and returns all map and basin arrays.
void buildPart4(long long id, int &rows, int &cols, long long heights[][maxGrid],
                int cellType[][maxGrid], char flowMap[][maxGrid],
                char basinMap[][maxGrid], int &numBasins, int sinkR[], int sinkC[],
                char basinName[], int basinCells[], long long basinWater[],
                long long &callsMemo, long long &callsNoMemo)
{
    rows = (int)(12 + id % 5);
    cols = (int)(16 + (id / 10) % 7);
    int sm = (int)(5 + (id / 100) % 3);
    int dir = (int)(id % 8);
    int kw = (int)(2 + (id / 1000) % 3);
    int kb = (int)(3 + (id / 10000) % 4);
    long long rain[maxGrid][maxGrid];
    generateMapData(id, rows, cols, sm, kw, kb, heights, cellType, rain);
    solveMap(rows, cols, dir, heights, cellType, rain, flowMap, basinMap, numBasins,
             sinkR, sinkC, basinName, basinCells, basinWater, callsMemo, callsNoMemo);
}

// Calculates and returns the Part 4 signature from heights, basin letters, stats, and calls.
long long calcP4Signature(int rows, int cols, long long heights[][maxGrid],
                          char basinMap[][maxGrid], int numBasins,
                          int sinkR[], int sinkC[], int basinCells[],
                          long long basinWater[], long long callsMemo,
                          long long callsNoMemo)
{
    long long sig = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) sig = addSignature(sig, heights[i][j]);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) sig = addSignature(sig, (long long)basinMap[i][j]);
    for (int k = 0; k < numBasins; k++)
    {
        sig = addSignature(sig, sinkR[k]);
        sig = addSignature(sig, sinkC[k]);
        sig = addSignature(sig, basinCells[k]);
        sig = addSignature(sig, basinWater[k]);
    }
    sig = addSignature(sig, callsMemo);
    sig = addSignature(sig, callsNoMemo);
    return sig;
}

// Prints the height map (if showHeights is true), flow map, and basin map.
void printMapGrids(int rows, int cols, long long heights[][maxGrid],
                   char flowMap[][maxGrid], char basinMap[][maxGrid],
                   bool showHeights)
{
    if (showHeights)
    {
        cout << "Height Map:" << endl;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++) cout << setw(4) << heights[i][j];
            cout << endl;
        }
    }
    cout << "Flow Map:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) cout << flowMap[i][j] << " ";
        cout << endl;
    }
    cout << "Basin Map:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) cout << basinMap[i][j] << " ";
        cout << endl;
    }
}

// Prints the basin summary table and recursive call counts with and without memory.
void printBasinTable(long long heights[][maxGrid], int cellType[][maxGrid],
                     int numBasins, int sinkR[], int sinkC[], char basinName[],
                     int basinCells[], long long basinWater[],
                     long long callsMemo, long long callsNoMemo)
{
    cout << setw(6) << "Basin" << setw(10) << "Sink" << setw(8) << "Height"
         << setw(10) << "Kind" << setw(7) << "Cells" << setw(12) << "Water(L)" << endl;
    for (int k = 0; k < numBasins; k++)
    {
        cout << setw(6) << basinName[k] << "  (" << setw(2) << sinkR[k] << ","
             << setw(2) << sinkC[k] << ")" << setw(8) << heights[sinkR[k]][sinkC[k]]
             << setw(10) << (cellType[sinkR[k]][sinkC[k]] == 1 ? "WELL" : "NATURAL")
             << setw(7) << basinCells[k] << setw(12) << basinWater[k] << endl;
    }
    cout << "Calls with memory: " << callsMemo
         << ", without memory: " << callsNoMemo << endl;
}

// Runs Part 4 for id, prints maps and basin table if doPrint is true, and returns P4 signature.
long long runPart4(long long id, bool doPrint)
{
    int rows, cols, cellType[maxGrid][maxGrid], numBasins;
    int sinkR[maxBasins], sinkC[maxBasins], basinCells[maxBasins];
    long long heights[maxGrid][maxGrid], basinWater[maxBasins], callsMemo, callsNoMemo;
    char flowMap[maxGrid][maxGrid], basinMap[maxGrid][maxGrid], basinName[maxBasins];
    buildPart4(id, rows, cols, heights, cellType, flowMap, basinMap, numBasins,
               sinkR, sinkC, basinName, basinCells, basinWater, callsMemo, callsNoMemo);
    long long sigP4 = calcP4Signature(rows, cols, heights, basinMap, numBasins, sinkR,
                                      sinkC, basinCells, basinWater, callsMemo, callsNoMemo);
    if (doPrint)
    {
        cout << "--- PART 4: MAP THE VALLEY ---" << endl;
        printMapGrids(rows, cols, heights, flowMap, basinMap, true);
        printBasinTable(heights, cellType, numBasins, sinkR, sinkC, basinName,
                        basinCells, basinWater, callsMemo, callsNoMemo);
        cout << "P4 SIGNATURE = " << sigP4 << endl;
    }
    return sigP4;
}

// =========================================================================
// Part 5
// =========================================================================

// Multiplies two nr x nr matrices modulo 1000003 into result and increments mulCount.
void matMultiply(int nr, long long mat1[][maxRes], long long mat2[][maxRes],
                 long long result[][maxRes], long long &mulCount)
{
    long long temp[maxRes][maxRes];
    mulCount++;
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++)
        {
            long long sum = 0;
            for (int k = 0; k < nr; k++)
            {
                sum = (sum + (mat1[i][k] * mat2[k][j]) % walkMod) % walkMod;
            }
            temp[i][j] = sum;
        }
    }
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < nr; j++) result[i][j] = temp[i][j];
}

// Recursively computes base^exp modulo 1000003 into result and counts multiplications in mulCount.
void matPower(int nr, long long base[][maxRes], long long exp,
              long long result[][maxRes], long long &mulCount)
{
    if (exp == 1)
    {
        for (int i = 0; i < nr; i++)
            for (int j = 0; j < nr; j++) result[i][j] = base[i][j];
        return;
    }
    long long half[maxRes][maxRes], prod[maxRes][maxRes];
    matPower(nr, base, exp / 2, half, mulCount);
    matMultiply(nr, half, half, prod, mulCount);
    if (exp % 2 == 1) matMultiply(nr, prod, base, prod, mulCount);
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < nr; j++) result[i][j] = prod[i][j];
}

// Recursively computes the determinant of a size x size matrix along row 0 and counts calls.
long long calcDet(long long mat[][maxRes], int size, long long &detCalls)
{
    detCalls++;
    if (size == 1) return mat[0][0];
    long long total = 0;
    long long sign = 1;
    long long sub[maxRes][maxRes];
    for (int col = 0; col < size; col++)
    {
        for (int i = 1; i < size; i++)
        {
            int subCol = 0;
            for (int j = 0; j < size; j++)
            {
                if (j == col) continue;
                sub[i - 1][subCol] = mat[i][j];
                subCol++;
            }
        }
        total = total + sign * mat[0][col] * calcDet(sub, size - 1, detCalls);
        sign = -sign;
    }
    return total;
}

// Recursively marks all reservoirs reachable from u in subAdj inside the visited array.
void visitReservoir(int u, int nr, int subAdj[][maxRes], int visited[])
{
    visited[u] = 1;
    for (int v = 0; v < nr; v++)
    {
        if (subAdj[u][v] == 1 && visited[v] == 0)
        {
            visitReservoir(v, nr, subAdj, visited);
        }
    }
}

// Recursively checks all combinations of need pipes and counts groupsChecked and plansFound.
void tryPipeGroups(int startIdx, int chosenCount, int need, int numPipes,
                   int nr, int pipeU[], int pipeV[], int chosen[],
                   long long &groupsChecked, long long &plansFound)
{
    if (chosenCount == need)
    {
        groupsChecked++;
        int subAdj[maxRes][maxRes], visited[maxRes];
        for (int i = 0; i < nr; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < nr; j++) subAdj[i][j] = 0;
        }
        for (int k = 0; k < need; k++)
        {
            int u = pipeU[chosen[k]], v = pipeV[chosen[k]];
            subAdj[u][v] = 1;
            subAdj[v][u] = 1;
        }
        visitReservoir(0, nr, subAdj, visited);
        bool allReached = true;
        for (int i = 0; i < nr; i++) if (visited[i] == 0) allReached = false;
        if (allReached) plansFound++;
        return;
    }
    for (int i = startIdx; i <= numPipes - (need - chosenCount); i++)
    {
        chosen[chosenCount] = i;
        tryPipeGroups(i + 1, chosenCount + 1, need, numPipes, nr,
                      pipeU, pipeV, chosen, groupsChecked, plansFound);
    }
}

// Counts valid pipe plans by Kirchhoff's determinant and by group checking, returning counts via refs.
void solvePipePlans(int nr, int numPipes, long long adj[][maxRes],
                    int pipeU[], int pipeV[], long long &plansDet,
                    long long &detCalls, long long &groupsChecked,
                    long long &plansMethod2)
{
    detCalls = 0;
    groupsChecked = 0;
    plansMethod2 = 0;
    if (nr <= 1) { plansDet = 1; groupsChecked = 1; plansMethod2 = 1; return; }
    long long lap[maxRes][maxRes];
    for (int i = 0; i < nr; i++)
    {
        long long deg = 0;
        for (int j = 0; j < nr; j++)
        {
            if (adj[i][j] == 1) deg++;
            lap[i][j] = (adj[i][j] == 1) ? -1 : 0;
        }
        lap[i][i] = deg;
    }
    plansDet = calcDet(lap, nr - 1, detCalls);
    int chosen[maxRes];
    tryPipeGroups(0, 0, nr - 1, numPipes, nr, pipeU, pipeV, chosen, groupsChecked, plansMethod2);
}

// Extracts all pipes from adjacency matrix adj into ordered arrays pipeU, pipeV, and numPipes.
void buildPipeList(int nr, long long adj[][maxRes], int pipeU[],
                   int pipeV[], int &numPipes)
{
    numPipes = 0;
    for (int u = 0; u < nr; u++)
    {
        for (int v = u + 1; v < nr; v++)
        {
            if (adj[u][v] == 1)
            {
                pipeU[numPipes] = u;
                pipeV[numPipes] = v;
                numPipes++;
            }
        }
    }
}

// Prints an nr x nr matrix with letter headers using column width.
void printMatrix(int nr, long long mat[][maxRes], int width)
{
    cout << "   ";
    for (int j = 0; j < nr; j++) cout << setw(width) << (char)('A' + j);
    cout << endl;
    for (int i = 0; i < nr; i++)
    {
        cout << " " << (char)('A' + i) << " ";
        for (int j = 0; j < nr; j++) cout << setw(width) << mat[i][j];
        cout << endl;
    }
}

// Calculates and returns the Part 5 signature from pipes, walks matrix, multiplications, and plans.
long long calcP5Signature(int nr, int numPipes, int pipeU[], int pipeV[],
                          long long walks[][maxRes], long long mul1,
                          long long mul2, long long plansDet, long long detCalls,
                          long long groupsChecked, long long plansMethod2)
{
    long long sig = addSignature(0, nr);
    sig = addSignature(sig, numPipes);
    for (int i = 0; i < numPipes; i++)
    {
        sig = addSignature(sig, pipeU[i]);
        sig = addSignature(sig, pipeV[i]);
    }
    for (int i = 0; i < nr; i++)
        for (int j = 0; j < nr; j++) sig = addSignature(sig, walks[i][j]);
    sig = addSignature(sig, mul1);
    sig = addSignature(sig, mul2);
    sig = addSignature(sig, plansDet);
    sig = addSignature(sig, detCalls);
    sig = addSignature(sig, groupsChecked);
    sig = addSignature(sig, plansMethod2);
    return sig;
}

// Prints Part 5 pipe list, matrices A and W, diagonal of A^2, plans, and sigP5.
void printPart5(int nr, int numPipes, int pipeU[], int pipeV[],
                long long adj[][maxRes], long long sqDiag[],
                long long walks[][maxRes], long long mul1, long long mul2,
                long long plansDet, long long detCalls, long long groupsChecked,
                long long plansMethod2, long long sigP5)
{
    cout << "--- PART 5: CONNECT THE RESERVOIRS ---" << endl;
    cout << "Pipes (" << numPipes << "):";
    for (int i = 0; i < numPipes; i++)
    {
        cout << " " << (char)('A' + pipeU[i]) << (char)('A' + pipeV[i]);
    }
    cout << endl << "Matrix A:" << endl;
    printMatrix(nr, adj, 3);
    cout << "Diagonal of A^2 (pipes per reservoir):";
    for (int i = 0; i < nr; i++) cout << " " << sqDiag[i];
    cout << endl << "Matrix W = A^K (mod 1000003):" << endl;
    printMatrix(nr, walks, 8);
    cout << "Matrix multiplications: Method 1 = " << mul1 << ", Method 2 = " << mul2 << endl;
    cout << "Pipe plans: Determinant = " << plansDet << " (det calls = " << detCalls
         << "), Group check = " << plansMethod2 << " (groups checked = " << groupsChecked << ")" << endl;
    cout << "P5 SIGNATURE = " << sigP5 << endl;
}

// Runs Part 5 for id, prints results if doPrint is true, and returns the P5 signature.
long long runPart5(long long id, bool doPrint)
{
    int nr = (int)(6 + (id / 7) % 3);
    long long walkLen = 20 + id % 11, state = 0;
    long long adj[maxRes][maxRes], w1[maxRes][maxRes], w2[maxRes][maxRes];
    long long a2[maxRes][maxRes], sqDiag[maxRes];
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) adj[i][j] = 0;
    startPart(state, id, 5);
    for (int u = 0; u < nr; u++)
        for (int v = u + 1; v < nr; v++)
            if (rnd(state, 1, 100) <= 40) { adj[u][v] = 1; adj[v][u] = 1; }
    for (int v = 1; v < nr; v++)
    {
        bool linked = false;
        for (int u = 0; u < v; u++) if (adj[u][v] == 1) linked = true;
        if (!linked) { adj[v - 1][v] = 1; adj[v][v - 1] = 1; }
    }
    int pipeU[maxPipes], pipeV[maxPipes], numPipes;
    buildPipeList(nr, adj, pipeU, pipeV, numPipes);
    long long mul1 = 0, mul2 = 0, dummyMul = 0;
    matMultiply(nr, adj, adj, a2, dummyMul);
    for (int i = 0; i < nr; i++) sqDiag[i] = a2[i][i];
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) w1[i][j] = adj[i][j];
    for (long long step = 1; step < walkLen; step++) matMultiply(nr, w1, adj, w1, mul1);
    matPower(nr, adj, walkLen, w2, mul2);
    long long plansDet, detCalls, groupsChecked, plansMethod2;
    solvePipePlans(nr, numPipes, adj, pipeU, pipeV, plansDet, detCalls, groupsChecked, plansMethod2);
    long long sigP5 = calcP5Signature(nr, numPipes, pipeU, pipeV, w2, mul1, mul2,
                                      plansDet, detCalls, groupsChecked, plansMethod2);
    if (doPrint)
    {
        printPart5(nr, numPipes, pipeU, pipeV, adj, sqDiag, w2, mul1, mul2,
                   plansDet, detCalls, groupsChecked, plansMethod2, sigP5);
    }
    return sigP5;
}

// =========================================================================
// Part 6
// =========================================================================

// Takes a char array text and returns its character count before the null terminator.
int strLength(const char text[])
{
    int len = 0;
    while (text[len] != '\0') len++;
    return len;
}

// Compares char arrays first and second, returning 0 if equal, <0 if first<second, >0 otherwise.
int strCompare(const char first[], const char second[])
{
    int i = 0;
    while (first[i] != '\0' && second[i] != '\0')
    {
        if (first[i] != second[i]) return (int)first[i] - (int)second[i];
        i++;
    }
    return (int)first[i] - (int)second[i];
}

// Copies all characters from src into dest including the null terminator.
void strCopy(char dest[], const char src[])
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Converts all lowercase letters in text to uppercase in place.
void toUpperText(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z') text[i] = (char)(text[i] - 'a' + 'A');
    }
}

// Splits line into space-separated tokens inside words (up to maxCount) and returns word count.
int splitWords(const char line[], char words[][maxLine], int maxCount)
{
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < maxCount)
    {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') i++;
        if (line[i] == '\0') break;
        int pos = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
        {
            if (pos < maxLine - 1) words[count][pos++] = line[i];
            i++;
        }
        words[count][pos] = '\0';
        count++;
    }
    return count;
}

// Converts a 1-to-9 digit text string into value and returns true, or false if invalid.
bool parseNumber(const char text[], long long &value)
{
    int len = strLength(text);
    if (len == 0 || len > 9) return false;
    value = 0;
    for (int i = 0; i < len; i++)
    {
        if (text[i] < '0' || text[i] > '9') return false;
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

// Writes the digits of a positive integer into dest starting at pos and advances pos.
void appendIntToText(char dest[], int &pos, int number)
{
    char digits[12];
    int digitCount = 0;
    while (number > 0)
    {
        digits[digitCount++] = (char)('0' + (number % 10));
        number /= 10;
    }
    for (int i = digitCount - 1; i >= 0; i--) dest[pos++] = digits[i];
}

// Run-length encodes basinMap into report and outputs reportLen, smsNeeded, and reportHash.
void encodeSmsReport(long long id, int rows, int cols, char basinMap[][maxGrid],
                     char report[], long long &reportLen,
                     long long &smsNeeded, long long &reportHash)
{
    strCopy(report, "KAREZ");
    int pos = 5;
    long long divisor = 100000;
    for (int i = 0; i < 6; i++)
    {
        report[pos++] = (char)('0' + (id / divisor) % 10);
        divisor /= 10;
    }
    report[pos++] = ':';
    for (int r = 0; r < rows; r++)
    {
        if (r > 0) report[pos++] = '/';
        int c = 0;
        while (c < cols)
        {
            char ch = basinMap[r][c];
            int runLen = 1;
            while (c + runLen < cols && basinMap[r][c + runLen] == ch) runLen++;
            if (runLen > 1) appendIntToText(report, pos, runLen);
            report[pos++] = ch;
            c += runLen;
        }
    }
    report[pos] = '\0';
    reportLen = pos;
    smsNeeded = (reportLen + 159) / 160;
    reportHash = 0;
    for (int i = 0; i < pos; i++)
    {
        reportHash = (reportHash * 131 + (long long)report[i]) % sigMod;
    }
}

// Decodes report back into a grid and returns true if every cell matches basinMap.
bool verifySmsRoundTrip(const char report[], int rows, int cols,
                        char basinMap[][maxGrid])
{
    char decoded[maxGrid][maxGrid];
    int i = 0;
    while (report[i] != '\0' && report[i] != ':') i++;
    if (report[i] != ':') return false;
    i++;
    int row = 0, col = 0;
    while (report[i] != '\0')
    {
        if (report[i] == '/')
        {
            if (col != cols) return false;
            row++; col = 0; i++;
            continue;
        }
        int count = 0;
        while (report[i] >= '0' && report[i] <= '9')
        {
            count = count * 10 + (report[i] - '0');
            i++;
        }
        if (count == 0) count = 1;
        if (report[i] == '\0') return false;
        char ch = report[i++];
        for (int k = 0; k < count; k++)
        {
            if (row >= rows || col >= cols) return false;
            decoded[row][col++] = ch;
        }
    }
    if (row != rows - 1 || col != cols) return false;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) if (decoded[r][c] != basinMap[r][c]) return false;
    return true;
}

// Maps each mohalla to its basin, shares basin water using Policy B when short, and outputs totals.
void computeBasinSupply(long long n, int rows, int cols, long long lrArray[],
                        long long lcArray[], long long demandArray[],
                        char basinMap[][maxGrid], int numBasins,
                        char basinName[], long long basinWater[],
                        char mohallaBasin[], long long supply[],
                        long long &delivered, long long &cutOffCount,
                        long long &waterLeft)
{
    delivered = 0; cutOffCount = 0; waterLeft = 0;
    for (int i = 0; i < n; i++)
    {
        int r = (int)(lrArray[i] * rows / 100);
        int c = (int)(lcArray[i] * cols / 100);
        mohallaBasin[i] = basinMap[r][c];
        supply[i] = 0;
        if (mohallaBasin[i] == '#') cutOffCount++;
    }
    for (int b = 0; b < numBasins; b++)
    {
        int idxList[maxMohalla], subCount = 0;
        long long subDemands[maxMohalla], subAlloc[maxMohalla], subSum = 0;
        for (int i = 0; i < n; i++)
        {
            if (mohallaBasin[i] == basinName[b])
            {
                idxList[subCount] = i;
                subDemands[subCount] = demandArray[i];
                subSum += demandArray[i];
                subCount++;
            }
        }
        if (subCount == 0) waterLeft += basinWater[b];
        else if (subSum <= basinWater[b])
        {
            for (int k = 0; k < subCount; k++) supply[idxList[k]] = subDemands[k];
            waterLeft += (basinWater[b] - subSum);
        }
        else
        {
            distributeB(subCount, basinWater[b], subSum, subDemands, subAlloc);
            for (int k = 0; k < subCount; k++) supply[idxList[k]] = subAlloc[k];
        }
    }
    for (int i = 0; i < n; i++) delivered += supply[i];
}

// Calculates and returns the Part 6 signature from SMS metrics, mohalla supplies, and totals.
long long calcP6Signature(long long n, long long reportLen, long long smsNeeded,
                          long long reportHash, char mohallaBasin[],
                          long long supply[], long long delivered,
                          long long waterLeft)
{
    long long sig = addSignature(0, reportLen);
    sig = addSignature(sig, smsNeeded);
    sig = addSignature(sig, reportHash);
    for (int i = 0; i < n; i++)
    {
        sig = addSignature(sig, (long long)mohallaBasin[i]);
        sig = addSignature(sig, supply[i]);
    }
    sig = addSignature(sig, delivered);
    sig = addSignature(sig, waterLeft);
    return sig;
}

// Prints Part 6 SMS report, round trip result, basin supply table, totals, and sigP6.
void printPart6(long long n, const char report[], long long reportLen,
                long long smsNeeded, long long reportHash, bool roundTripOk,
                char codes[][7], char mohallaBasin[], long long demandArray[],
                long long supply[], long long delivered, long long cutOffCount,
                long long waterLeft, long long sigP6)
{
    cout << "--- PART 6: SMS REPORT & BASIN SUPPLY ---" << endl;
    cout << "SMS Report: " << report << endl;
    cout << "Length = " << reportLen << ", SMS needed = " << smsNeeded
         << ", Hash = " << reportHash << endl;
    cout << "ROUND TRIP: " << (roundTripOk ? "OK" : "FAILED") << endl;
    cout << setw(4) << "No" << setw(9) << "Code" << setw(8) << "Basin"
         << setw(12) << "Demand" << setw(12) << "Received" << setw(8) << "Pct%" << endl;
    for (int i = 0; i < n; i++)
    {
        long long pct = supply[i] * 100 / demandArray[i];
        cout << setw(4) << (i + 1) << setw(9) << codes[i] << setw(8) << mohallaBasin[i]
             << setw(12) << demandArray[i] << setw(12) << supply[i] << setw(7) << pct << "%";
        if (mohallaBasin[i] == '#') cout << " CUT OFF";
        cout << endl;
    }
    cout << "Delivered = " << delivered << " L, Cut off = " << cutOffCount
         << ", Water left = " << waterLeft << " L" << endl;
    cout << "P6 SIGNATURE = " << sigP6 << endl;
}

// Runs Part 6 for id, prints results if doPrint is true, and returns the P6 signature.
long long runPart6(long long id, bool doPrint)
{
    long long n, sizeArray[maxMohalla], lrArray[maxMohalla], lcArray[maxMohalla];
    long long demandArray[maxMohalla], totalDemand, sigP1;
    char typeArray[maxMohalla], codes[maxMohalla][7];
    buildPart1(id, n, typeArray, sizeArray, codes, lrArray, lcArray, demandArray, totalDemand, sigP1);
    int rows, cols, cellType[maxGrid][maxGrid], numBasins;
    int sinkR[maxBasins], sinkC[maxBasins], basinCells[maxBasins];
    long long heights[maxGrid][maxGrid], basinWater[maxBasins], callsMemo, callsNoMemo;
    char flowMap[maxGrid][maxGrid], basinMap[maxGrid][maxGrid], basinName[maxBasins];
    buildPart4(id, rows, cols, heights, cellType, flowMap, basinMap, numBasins,
               sinkR, sinkC, basinName, basinCells, basinWater, callsMemo, callsNoMemo);
    char report[1000], mohallaBasin[maxMohalla];
    long long reportLen, smsNeeded, reportHash, supply[maxMohalla];
    long long delivered, cutOffCount, waterLeft;
    encodeSmsReport(id, rows, cols, basinMap, report, reportLen, smsNeeded, reportHash);
    bool roundTripOk = verifySmsRoundTrip(report, rows, cols, basinMap);
    computeBasinSupply(n, rows, cols, lrArray, lcArray, demandArray, basinMap, numBasins,
                       basinName, basinWater, mohallaBasin, supply, delivered, cutOffCount, waterLeft);
    long long sigP6 = calcP6Signature(n, reportLen, smsNeeded, reportHash,
                                      mohallaBasin, supply, delivered, waterLeft);
    if (doPrint)
    {
        printPart6(n, report, reportLen, smsNeeded, reportHash, roundTripOk, codes,
                   mohallaBasin, demandArray, supply, delivered, cutOffCount, waterLeft, sigP6);
    }
    return sigP6;
}

// Runs Parts 0 to 6 for id, optionally prints each part, and prints P0..P6 and FINAL signatures.
void runAllOrSign(long long id, bool showParts)
{
    long long sigs[7];
    sigs[0] = runPart0(id, showParts);
    sigs[1] = runPart1(id, showParts);
    sigs[2] = runPart2(id, showParts);
    sigs[3] = runPart3(id, showParts);
    sigs[4] = runPart4(id, showParts);
    sigs[5] = runPart5(id, showParts);
    sigs[6] = runPart6(id, showParts);
    long long finalSig = 0;
    for (int i = 0; i < 7; i++)
    {
        cout << "P" << i << " SIGNATURE = " << sigs[i] << endl;
        finalSig = addSignature(finalSig, sigs[i]);
    }
    cout << "FINAL = " << finalSig << endl;
}

// Prints all valid commands accepted by the KAREZ-26 control room.
void printHelp()
{
    cout << "Commands: ID n | PARAMS | PEOPLE | SHARE | TANKER | MAP | PIPES | REPORT" << endl;
    cout << "          FIND code | TESTMAP r c | TESTPIPES n m | ALL | SIGN | HELP | QUIT" << endl;
}

// Sorts mohalla codes for id and uses binary search to find rawCode, printing the result and comparisons.
void handleFind(long long id, const char rawCode[])
{
    long long n, sizeArray[maxMohalla], lrArray[maxMohalla], lcArray[maxMohalla];
    long long demandArray[maxMohalla], totalDemand, sigP1;
    char typeArray[maxMohalla], codes[maxMohalla][7], target[maxLine];
    buildPart1(id, n, typeArray, sizeArray, codes, lrArray, lcArray, demandArray, totalDemand, sigP1);
    strCopy(target, rawCode);
    toUpperText(target);
    int order[maxMohalla];
    for (int i = 0; i < n; i++) order[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (strCompare(codes[order[j]], codes[order[j + 1]]) > 0)
            {
                int temp = order[j]; order[j] = order[j + 1]; order[j + 1] = temp;
            }
    int low = 0, high = (int)n - 1, comps = 0, found = -1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        comps++;
        int cmp = strCompare(codes[order[mid]], target);
        if (cmp == 0) { found = order[mid]; break; }
        else if (cmp < 0) low = mid + 1;
        else high = mid - 1;
    }
    if (found != -1)
    {
        cout << "Found mohalla " << (found + 1) << ": " << codes[found] << ", type "
             << typeArray[found] << ", size " << sizeArray[found] << ", demand "
             << demandArray[found] << ", loc (" << lrArray[found] << ", "
             << lcArray[found] << ") in " << comps << " comparisons." << endl;
    }
    else cout << "Mohalla " << target << " not found (" << comps << " comparisons)." << endl;
}

// Reads a custom rows x cols height grid and prints Part 4 flow, basins, and call counts.
void handleTestMap(long long id, int rows, int cols)
{
    if (rows < 1 || rows > maxGrid || cols < 1 || cols > maxGrid)
    {
        cout << "ERROR: bad number" << endl;
        return;
    }
    long long heights[maxGrid][maxGrid], rain[maxGrid][maxGrid];
    int cellType[maxGrid][maxGrid], numBasins;
    char flowMap[maxGrid][maxGrid], basinMap[maxGrid][maxGrid];
    int sinkR[maxBasins], sinkC[maxBasins], basinCells[maxBasins];
    char basinName[maxBasins], rowLine[maxLine], rowWords[maxWords][maxLine];
    long long basinWater[maxBasins], callsMemo, callsNoMemo;
    for (int i = 0; i < rows; i++)
    {
        cin.getline(rowLine, maxLine);
        int wordCount = splitWords(rowLine, rowWords, maxWords);
        for (int j = 0; j < cols; j++)
        {
            long long val = 0;
            if (j < wordCount) parseNumber(rowWords[j], val);
            heights[i][j] = val;
            cellType[i][j] = 0;
            rain[i][j] = 0;
        }
    }
    solveMap(rows, cols, (int)(id % 8), heights, cellType, rain, flowMap, basinMap, numBasins,
             sinkR, sinkC, basinName, basinCells, basinWater, callsMemo, callsNoMemo);
    printMapGrids(rows, cols, heights, flowMap, basinMap, false);
    printBasinTable(heights, cellType, numBasins, sinkR, sinkC, basinName,
                    basinCells, basinWater, callsMemo, callsNoMemo);
}

// Reads n reservoirs and m pipes from input and prints pipe plans using both Part 5 methods.
void handleTestPipes(int n, int m)
{
    if (n < 1 || n > maxRes || m < 0 || m > maxPipes)
    {
        cout << "ERROR: bad number" << endl;
        return;
    }
    long long adj[maxRes][maxRes];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) adj[i][j] = 0;
    char pipeLine[maxLine], pipeWords[maxWords][maxLine];
    for (int i = 0; i < m; i++)
    {
        cin.getline(pipeLine, maxLine);
        if (splitWords(pipeLine, pipeWords, maxWords) >= 2)
        {
            toUpperText(pipeWords[0]);
            toUpperText(pipeWords[1]);
            int u = pipeWords[0][0] - 'A';
            int v = pipeWords[1][0] - 'A';
            if (u >= 0 && u < n && v >= 0 && v < n && u != v) { adj[u][v] = 1; adj[v][u] = 1; }
        }
    }
    int pipeU[maxPipes], pipeV[maxPipes], numPipes;
    long long plansDet, detCalls, groupsChecked, plansMethod2;
    buildPipeList(n, adj, pipeU, pipeV, numPipes);
    solvePipePlans(n, numPipes, adj, pipeU, pipeV, plansDet, detCalls, groupsChecked, plansMethod2);
    cout << "TESTPIPES (" << n << " reservoirs, " << numPipes << " pipes):" << endl;
    cout << "Plans by determinant = " << plansDet << " (det calls = " << detCalls << ")" << endl;
    cout << "Plans by group check = " << plansMethod2 << " (groups checked = " << groupsChecked << ")" << endl;
}

// Takes an uppercase command word cmd and returns its numeric ID (1 to 15), or 0 if unknown.
int getCommandId(const char cmd[])
{
    if (strCompare(cmd, "ID") == 0) return 1;
    if (strCompare(cmd, "PARAMS") == 0) return 2;
    if (strCompare(cmd, "PEOPLE") == 0) return 3;
    if (strCompare(cmd, "SHARE") == 0) return 4;
    if (strCompare(cmd, "TANKER") == 0) return 5;
    if (strCompare(cmd, "MAP") == 0) return 6;
    if (strCompare(cmd, "PIPES") == 0) return 7;
    if (strCompare(cmd, "REPORT") == 0) return 8;
    if (strCompare(cmd, "FIND") == 0) return 9;
    if (strCompare(cmd, "TESTMAP") == 0) return 10;
    if (strCompare(cmd, "TESTPIPES") == 0) return 11;
    if (strCompare(cmd, "ALL") == 0) return 12;
    if (strCompare(cmd, "SIGN") == 0) return 13;
    if (strCompare(cmd, "HELP") == 0) return 14;
    if (strCompare(cmd, "QUIT") == 0) return 15;
    return 0;
}

// Dispatches command cmdId using a switch statement and updates currentId, hasId, and running.
void handleCommand(int cmdId, char words[][maxLine], int wordCount,
                   long long &currentId, bool &hasId, bool &running)
{
    if (cmdId == 0) { cout << "ERROR: unknown command" << endl; return; }
    if (cmdId != 1 && cmdId != 14 && cmdId != 15 && !hasId)
    {
        cout << "ERROR: give ID first" << endl;
        return;
    }
    long long val1 = 0, val2 = 0;
    switch (cmdId)
    {
        case 1:
            if (wordCount < 2) cout << "ERROR: missing value" << endl;
            else if (!parseNumber(words[1], val1)) cout << "ERROR: bad number" << endl;
            else if (val1 > 999999) cout << "ERROR: ID must be from 0 to 999999" << endl;
            else { currentId = val1; hasId = true; runPart0(currentId, true); }
            break;
        case 2: runPart0(currentId, true); break;
        case 3: runPart1(currentId, true); break;
        case 4: runPart2(currentId, true); break;
        case 5: runPart3(currentId, true); break;
        case 6: runPart4(currentId, true); break;
        case 7: runPart5(currentId, true); break;
        case 8: runPart6(currentId, true); break;
        case 9:
            if (wordCount < 2) cout << "ERROR: missing value" << endl;
            else handleFind(currentId, words[1]);
            break;
        case 10:
            if (wordCount < 3) cout << "ERROR: missing value" << endl;
            else if (!parseNumber(words[1], val1) || !parseNumber(words[2], val2)) cout << "ERROR: bad number" << endl;
            else handleTestMap(currentId, (int)val1, (int)val2);
            break;
        case 11:
            if (wordCount < 3) cout << "ERROR: missing value" << endl;
            else if (!parseNumber(words[1], val1) || !parseNumber(words[2], val2)) cout << "ERROR: bad number" << endl;
            else handleTestPipes((int)val1, (int)val2);
            break;
        case 12: runAllOrSign(currentId, true); break;
        case 13: runAllOrSign(currentId, false); break;
        case 14: printHelp(); break;
        case 15: running = false; break;
    }
}

// Reads commands with cin.getline, echoes each line with >>, and runs handleCommand until QUIT or EOF.
void runControlRoom()
{
    char line[maxLine], words[maxWords][maxLine];
    long long currentId = 0;
    bool hasId = false;
    bool running = true;
    while (running && cin.getline(line, maxLine))
    {
        int len = strLength(line);
        if (len > 0 && line[len - 1] == '\r') line[len - 1] = '\0';
        cout << ">> " << line << endl;
        int wordCount = splitWords(line, words, maxWords);
        if (wordCount == 0) continue;
        toUpperText(words[0]);
        handleCommand(getCommandId(words[0]), words, wordCount, currentId, hasId, running);
    }
}

// Prints the required student header line and starts the KAREZ-26 control room.
int main()
{
    cout << "KAREZ-26 by Muhammad Haseeb Samee, CMS ID 620948." << endl;
    runControlRoom();
    return 0;
}
