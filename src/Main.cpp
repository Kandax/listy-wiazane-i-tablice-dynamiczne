#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <numeric>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>


// ============================================================
// TESTY
// ============================================================

#define TEST_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            std::cerr << "[FAIL] " << __FUNCTION__ \
                      << " line " << __LINE__ \
                      << " -> " << #cond << "\n"; \
            std::exit(1); \
        } \
    } while(0)

#define RUN_TEST(fn) \
    do { \
        std::cout << "[TEST] " << #fn << "... "; \
        fn(); \
        std::cout << "OK\n"; \
    } while(0)



// ============================================================
//  TABLICA DYNAMICZNA
// ============================================================
class DynamicArray {
private:
    int* data;
    int  capacity;
    int  size;

    void resize() {
        capacity *= 2;
        int* newData = new int[capacity];
        for (int i = 0; i < size; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
    }

public:
    explicit DynamicArray(int initialCapacity = 8)
        : capacity(initialCapacity), size(0)
    {
        data = new int[capacity];
    }

    // Konstruktor kopiuj¹cy – potrzebny do "œwie¿ych kopii" w benchmarku
    DynamicArray(const DynamicArray& other)
        : capacity(other.capacity), size(other.size)
    {
        data = new int[capacity];
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }

    ~DynamicArray() { delete[] data; }

    // --- Dodawanie ---
    void addFront(int val) {
        if (size == capacity) resize();
        for (int i = size; i > 0; i--) data[i] = data[i - 1];
        data[0] = val;
        size++;
    }

    void addBack(int val) {
        if (size == capacity) resize();
        data[size++] = val;
    }

    void addAt(int index, int val) {
        if (index < 0 || index > size) throw std::out_of_range("Index out of range");
        if (size == capacity) resize();
        for (int i = size; i > index; i--) data[i] = data[i - 1];
        data[index] = val;
        size++;
    }

    // --- Usuwanie ---
    void removeFront() {
        if (size == 0) throw std::underflow_error("Array is empty");
        for (int i = 0; i < size - 1; i++) data[i] = data[i + 1];
        size--;
    }

    void removeBack() {
        if (size == 0) throw std::underflow_error("Array is empty");
        size--;
    }

    void removeAt(int index) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        for (int i = index; i < size - 1; i++) data[i] = data[i + 1];
        size--;
    }

    // --- Wyszukiwanie ---
    int find(int val) const {
        for (int i = 0; i < size; i++)
            if (data[i] == val) return i;
        return -1;
    }

    int getSize()     const { return size; }
    int getCapacity() const { return capacity; }
};

// ============================================================
//  CYKLICZNA LISTA JEDNOKIERUNKOWA
// ============================================================
struct Node {
    int   value;
    Node* next;
    explicit Node(int v) : value(v), next(nullptr) {}
};

class CircularLinkedList {
private:
    Node* tail;   // tail->next == head (wskaŸnik na ostatni wêze³)
    int   size;

public:
    CircularLinkedList() : tail(nullptr), size(0) {}

    // Konstruktor kopiuj¹cy
    CircularLinkedList(const CircularLinkedList& other) : tail(nullptr), size(0) {
        if (!other.tail) return;
        Node* cur = other.tail->next; // head orygina³u
        for (int i = 0; i < other.size; i++) {
            addBack(cur->value);
            cur = cur->next;
        }
    }

    ~CircularLinkedList() { clear(); }

    void clear() {
        if (!tail) return;
        Node* head = tail->next;
        Node* cur  = head;
        for (int i = 0; i < size; i++) {
            Node* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        tail = nullptr;
        size = 0;
    }

    // --- Dodawanie ---
    void addFront(int val) {
        Node* node = new Node(val);
        if (!tail) {
            node->next = node;
            tail = node;
        } else {
            node->next = tail->next;
            tail->next = node;
        }
        size++;
    }

    void addBack(int val) {
        addFront(val);
        tail = tail->next; // nowy wêze³ staje siê ogonem
    }

    void addAt(int index, int val) {
        if (index < 0 || index > size) throw std::out_of_range("Index out of range");
        if (index == 0)    { addFront(val); return; }
        if (index == size) { addBack(val);  return; }

        Node* cur = tail->next; // head
        for (int i = 0; i < index - 1; i++) cur = cur->next;
        Node* node = new Node(val);
        node->next = cur->next;
        cur->next  = node;
        size++;
    }

    // --- Usuwanie ---
    void removeFront() {
        if (!tail) throw std::underflow_error("List is empty");
        Node* head = tail->next;
        if (size == 1) {
            delete head;
            tail = nullptr;
        } else {
            tail->next = head->next;
            delete head;
        }
        size--;
    }

    void removeBack() {
        if (!tail) throw std::underflow_error("List is empty");
        if (size == 1) { removeFront(); return; }

        Node* cur = tail->next; // head
        while (cur->next != tail) cur = cur->next;
        cur->next = tail->next;
        delete tail;
        tail = cur;
        size--;
    }

    void removeAt(int index) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        if (index == 0)        { removeFront(); return; }
        if (index == size - 1) { removeBack();  return; }

        Node* cur = tail->next; // head
        for (int i = 0; i < index - 1; i++) cur = cur->next;
        Node* toDelete = cur->next;
        cur->next = toDelete->next;
        delete toDelete;
        size--;
    }

    // --- Wyszukiwanie ---
    int find(int val) const {
        if (!tail) return -1;
        Node* cur = tail->next; // head
        for (int i = 0; i < size; i++) {
            if (cur->value == val) return i;
            cur = cur->next;
        }
        return -1;
    }

    int getSize() const { return size; }
};

// ============================================================
//  BENCHMARK
// ============================================================

// Trimmed mean: odrzuca trim_pct% z obu koñców
double trimmedMean(std::vector<double> samples, double trim_pct = 0.1) {
    std::sort(samples.begin(), samples.end());
    int n    = (int)samples.size();
    int cut  = (int)(n * trim_pct);
    double sum = 0;
    for (int i = cut; i < n - cut; i++) sum += samples[i];
    return sum / (n - 2 * cut);
}

// Zwraca czas w nanosekundach
using ns = std::chrono::nanoseconds;
using clk = std::chrono::high_resolution_clock;

const int REPEATS      = 100;   // liczba powtórzeñ ka¿dego pomiaru
const int INITIAL_SIZE = 1000;  // rozmiar struktury przed testem
const int TRIM_PCT_INT = 10;    // procent odrzucanych skrajnych wyników

// Wype³nia tablicê dynamiczn¹ INITIAL_SIZE losowymi elementami
DynamicArray makeArray() {
    DynamicArray arr(INITIAL_SIZE);
    for (int i = 0; i < INITIAL_SIZE; i++) arr.addBack(rand() % 10000);
    return arr;
}

// Wype³nia listê cykliczn¹ INITIAL_SIZE losowymi elementami
CircularLinkedList makeList() {
    CircularLinkedList lst;
    for (int i = 0; i < INITIAL_SIZE; i++) lst.addBack(rand() % 10000);
    return lst;
}

// ---- Benchmark tablicy ----
struct ArrayBench {
    double addFront, addBack, addMid;
    double removeFront, removeBack, removeMid;
    double find;
};

ArrayBench benchArray() {
    std::vector<double> aF, aB, aM, rF, rB, rM, fi;
    DynamicArray base = makeArray();

    for (int r = 0; r < REPEATS; r++) {
        // Dodawanie – kopia bazowa przed ka¿dym pomiarem
        {
            DynamicArray arr(base);
            auto t0 = clk::now();
            arr.addFront(42);
            auto t1 = clk::now();
            aF.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            DynamicArray arr(base);
            auto t0 = clk::now();
            arr.addBack(42);
            auto t1 = clk::now();
            aB.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            DynamicArray arr(base);
            int mid = arr.getSize() / 2;
            auto t0 = clk::now();
            arr.addAt(mid, 42);
            auto t1 = clk::now();
            aM.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        // Usuwanie
        {
            DynamicArray arr(base);
            auto t0 = clk::now();
            arr.removeFront();
            auto t1 = clk::now();
            rF.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            DynamicArray arr(base);
            auto t0 = clk::now();
            arr.removeBack();
            auto t1 = clk::now();
            rB.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            DynamicArray arr(base);
            int mid = arr.getSize() / 2;
            auto t0 = clk::now();
            arr.removeAt(mid);
            auto t1 = clk::now();
            rM.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        // Wyszukiwanie (szukamy elementu którego nie ma – worst case)
        {
            DynamicArray arr(base);
            auto t0 = clk::now();
            arr.find(-1);
            auto t1 = clk::now();
            fi.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
    }

    double tp = TRIM_PCT_INT / 100.0;
    return { trimmedMean(aF, tp), trimmedMean(aB, tp), trimmedMean(aM, tp),
             trimmedMean(rF, tp), trimmedMean(rB, tp), trimmedMean(rM, tp),
             trimmedMean(fi,  tp) };
}

// ---- Benchmark listy ----
struct ListBench {
    double addFront, addBack, addMid;
    double removeFront, removeBack, removeMid;
    double find;
};

ListBench benchList() {
    std::vector<double> aF, aB, aM, rF, rB, rM, fi;
    CircularLinkedList base = makeList();

    for (int r = 0; r < REPEATS; r++) {
        {
            CircularLinkedList lst(base);
            auto t0 = clk::now();
            lst.addFront(42);
            auto t1 = clk::now();
            aF.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            auto t0 = clk::now();
            lst.addBack(42);
            auto t1 = clk::now();
            aB.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            int mid = lst.getSize() / 2;
            auto t0 = clk::now();
            lst.addAt(mid, 42);
            auto t1 = clk::now();
            aM.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            auto t0 = clk::now();
            lst.removeFront();
            auto t1 = clk::now();
            rF.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            auto t0 = clk::now();
            lst.removeBack();
            auto t1 = clk::now();
            rB.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            int mid = lst.getSize() / 2;
            auto t0 = clk::now();
            lst.removeAt(mid);
            auto t1 = clk::now();
            rM.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
        {
            CircularLinkedList lst(base);
            auto t0 = clk::now();
            lst.find(-1);
            auto t1 = clk::now();
            fi.push_back((double)std::chrono::duration_cast<ns>(t1 - t0).count());
        }
    }

    double tp = TRIM_PCT_INT / 100.0;
    return { trimmedMean(aF, tp), trimmedMean(aB, tp), trimmedMean(aM, tp),
             trimmedMean(rF, tp), trimmedMean(rB, tp), trimmedMean(rM, tp),
             trimmedMean(fi,  tp) };
}

// ============================================================
//  WYŒWIETLANIE WYNIKÓW
// ============================================================
void printRow(const std::string& op, double arr, double lst) {
    std::cout << std::left  << std::setw(28) << op
              << std::right << std::setw(14) << std::fixed << std::setprecision(1) << arr
              << std::setw(14) << lst
              << "\n";
}

// ============================================================
// TESTY 
// ============================================================

void testDynamicArray_basic() {
    DynamicArray arr(4);

    arr.addBack(10);
    arr.addBack(20);
    arr.addFront(5);

    TEST_ASSERT(arr.getSize() == 3);
    TEST_ASSERT(arr.find(5) == 0);
    TEST_ASSERT(arr.find(10) == 1);
    TEST_ASSERT(arr.find(20) == 2);
}

void testDynamicArray_addAt() {
    DynamicArray arr(2);

    arr.addBack(1);
    arr.addBack(2);
    arr.addAt(1, 99); // [1,99,2]

    TEST_ASSERT(arr.getSize() == 3);
    TEST_ASSERT(arr.find(99) == 1);
    TEST_ASSERT(arr.find(2) == 2);
}

void testDynamicArray_exceptions() {
    DynamicArray arr;

    try {
        arr.addAt(100, 1);
        TEST_ASSERT(false); // nie powinno dojœæ tutaj
    } catch (const std::out_of_range&) {
        TEST_ASSERT(true);
    }
}

void testList_basic() {
    CircularLinkedList lst;

    lst.addBack(10);
    lst.addBack(20);
    lst.addFront(5);

    TEST_ASSERT(lst.getSize() == 3);
    TEST_ASSERT(lst.find(5) == 0);
    TEST_ASSERT(lst.find(10) == 1);
    TEST_ASSERT(lst.find(20) == 2);
}

void testList_addAt() {
    CircularLinkedList lst;

    lst.addBack(1);
    lst.addBack(2);
    lst.addBack(3);

    lst.addAt(1, 99); // 1 99 2 3

    TEST_ASSERT(lst.find(99) == 1);
    TEST_ASSERT(lst.getSize() == 4);
}

void testList_removeAt() {
    CircularLinkedList lst;

    lst.addBack(1);
    lst.addBack(2);
    lst.addBack(3);

    lst.removeAt(1); // usuwa 2

    TEST_ASSERT(lst.find(2) == -1);
    TEST_ASSERT(lst.getSize() == 2);
}

void testList_circularIntegrity() {
    CircularLinkedList lst;

    for (int i = 0; i < 10; i++)
        lst.addBack(i);

    TEST_ASSERT(lst.find(0) == 0);
    TEST_ASSERT(lst.find(9) == 9);
    TEST_ASSERT(lst.getSize() == 10);
}

void runTests() {
    RUN_TEST(testDynamicArray_basic);
    RUN_TEST(testDynamicArray_addAt);
    RUN_TEST(testDynamicArray_exceptions);

    RUN_TEST(testList_basic);
    RUN_TEST(testList_addAt);
    RUN_TEST(testList_removeAt);
    RUN_TEST(testList_circularIntegrity);

    std::cout << "\n Wszystkie testy przeszly \n\n";
}











int main() {
    srand((unsigned)time(nullptr));

    runTests();


    std::cout << "\n=== BENCHMARK: Tablica dynamiczna vs Lista cykliczna ===\n";
    std::cout << "Rozmiar struktury: " << INITIAL_SIZE << " elementow\n";
    std::cout << "Liczba powtorzen : " << REPEATS << "\n";
    std::cout << "Odrzucane skrajne: " << TRIM_PCT_INT << "% z kazdej strony\n";
    std::cout << "Szukany element  : -1 (worst-case – nie istnieje)\n\n";

    std::cout << "Kompilowanie benchmarku tablicy...\n";
    ArrayBench ab = benchArray();
    std::cout << "Kompilowanie benchmarku listy...\n";
    ListBench  lb = benchList();

    std::cout << "\n";
    std::cout << std::left  << std::setw(28) << "Operacja"
              << std::right << std::setw(14) << "Tablica [ns]"
              << std::setw(14) << "Lista [ns]"
              << "\n";
    std::cout << std::string(56, '-') << "\n";

    printRow("Dodaj na poczatek",       ab.addFront,    lb.addFront);
    printRow("Dodaj na koniec",         ab.addBack,     lb.addBack);
    printRow("Dodaj na srodek (n/2)",   ab.addMid,      lb.addMid);
    printRow("Usun z poczatku",         ab.removeFront, lb.removeFront);
    printRow("Usun z konca",            ab.removeBack,  lb.removeBack);
    printRow("Usun ze srodka (n/2)",    ab.removeMid,   lb.removeMid);
    printRow("Wyszukiwanie (worst)",    ab.find,        lb.find);

    std::cout << std::string(56, '-') << "\n";
    std::cout << "\nWyniki w nanosekundach (srednia przycieta " << TRIM_PCT_INT << "%).\n";

    // Wydruk gotowy do skopiowania do Excela (CSV)
    std::cout << "\n--- CSV (do wklejenia w Excelu) ---\n";
    std::cout << "Operacja,Tablica [ns],Lista [ns]\n";
    std::cout << "Dodaj na poczatek,"     << ab.addFront    << "," << lb.addFront    << "\n";
    std::cout << "Dodaj na koniec,"       << ab.addBack     << "," << lb.addBack     << "\n";
    std::cout << "Dodaj na srodek,"       << ab.addMid      << "," << lb.addMid      << "\n";
    std::cout << "Usun z poczatku,"       << ab.removeFront << "," << lb.removeFront << "\n";
    std::cout << "Usun z konca,"          << ab.removeBack  << "," << lb.removeBack  << "\n";
    std::cout << "Usun ze srodka,"        << ab.removeMid   << "," << lb.removeMid   << "\n";
    std::cout << "Wyszukiwanie (worst),"  << ab.find        << "," << lb.find        << "\n";

    return 0;
}