#include <iostream>


struct Node {
    int intdata;

    Node* next;
    Node(int data) : intdata(data), next(nullptr) {}
};

class Queue {
private:
    Node* frontNode;
    Node* rearNode;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr) {}

    ~Queue() {
        while (!isEmpty()) {

                pop();

        }
    }

    void push(int data) {
        Node* newNode = new Node(data);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
    }


    int pop() {
        if (!isEmpty()) {
            Node* temp = frontNode;
            int dequeuedData = temp->intdata;
            frontNode = frontNode->next;
            if (frontNode == nullptr) {
                rearNode = nullptr;
            }
            delete temp;
            return dequeuedData;
        } else {
            return -1;
        }
    }


    bool isEmpty() const {
        return frontNode == nullptr;
    }



};


void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;

    // Tworzenie dwóch pomocniczych tablic
    int* L = new int[n1];
    int* R = new int[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[low + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Scalanie dwóch pomocniczych tablic w jedną posortowaną
    int i = 0;
    int j = 0;
    int k = low;
    while (i < n1 && j < n2) {
        if (L[i] >= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Kopiowanie pozostałych elementów z L[], jeśli istnieją
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Kopiowanie pozostałych elementów z R[], jeśli istnieją
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    // Zwolnienie pamięci zaalokowanej dla tablic L i R
    delete[] L;
    delete[] R;
}

// Funkcja implementująca mergesort
void mergesort(int arr[], int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;

        // Sortowanie pierwszej i drugiej połowy
        mergesort(arr, low, mid);
        mergesort(arr, mid + 1, high);

        // Scalanie posortowanych połówek
        merge(arr, low, mid, high);
    }
}



void merge2(int arr[], int aux[], int low, int mid, int high) {
    int n1 = mid - low + 1;
    int n2 = high - mid;

    // Tworzenie dwóch pomocniczych tablic dla obu wejściowych tablic
    int* L = new int[n1];
    int* R = new int[n2];
    int* L_aux = new int[n1];
    int* R_aux = new int[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = arr[low + i];
        L_aux[i] = aux[low + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
        R_aux[j] = aux[mid + 1 + j];
    }

    // Scalanie dwóch pomocniczych tablic w jedną posortowaną
    int i = 0, j = 0, k = low;
    while (i < n1 && j < n2) {
        if (L[i] >= R[j]) {
            arr[k] = L[i];
            aux[k] = L_aux[i];
            i++;
        } else {
            arr[k] = R[j];
            aux[k] = R_aux[j];
            j++;
        }
        k++;
    }

    // Kopiowanie pozostałych elementów z L[], jeśli istnieją
    while (i < n1) {
        arr[k] = L[i];
        aux[k] = L_aux[i];
        i++;
        k++;
    }

    // Kopiowanie pozostałych elementów z R[], jeśli istnieją
    while (j < n2) {
        arr[k] = R[j];
        aux[k] = R_aux[j];
        j++;
        k++;
    }

    // Zwolnienie pamięci zaalokowanej dla tablic L i R
    delete[] L;
    delete[] R;
    delete[] L_aux;
    delete[] R_aux;
}

// Funkcja implementująca mergesort
void mergesort2(int arr[], int aux[], int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;

        // Sortowanie pierwszej i drugiej połowy
        mergesort2(arr, aux, low, mid);
        mergesort2(arr, aux, mid + 1, high);

        // Scalanie posortowanych połówek
        merge2(arr, aux, low, mid, high);
    }
}



long long int krawedzieDopelnienia(int tab[],long long int n) {
    long long int suma=0;
    for(int i = 0; i < n; i++) {
        suma += tab[i];
    }

    return n*(n-1)/2 - suma/2;
}

int liczbaSkladowychSpojnosci(int** graf,long long int n,int stopnie2[]) {

    int liczbaskladowychspojnosci =0;
    int x = n;
    bool *isVisited = new bool[x];
    for(int i =0; i < n; i++) {
        isVisited[i] = false;
    }
    Queue queue;
    for(int k =0;k<n;k++) {
        if(!isVisited[k]) {
            liczbaskladowychspojnosci++;
        }
        queue.push(k);
        isVisited[k] = true;
        while(!queue.isEmpty()) {
            int w = queue.pop();

            for(int neighbor =0;neighbor<stopnie2[w];neighbor++) {
                if(!isVisited[graf[w][neighbor]-1]) {
                    isVisited[graf[w][neighbor]-1] = true;
                    queue.push(graf[w][neighbor]-1);


                }
            }
        }
    }
    delete[] isVisited; // Zwolnienie pamięci
    return liczbaskladowychspojnosci;
}

bool dwudzielnosc(int** graf,long long int n,int stopnie2[]) {
    int *strona = new int[n];
    bool *isVisited = new bool[n];
    for(int i =0; i < n; i++) {
        strona[i] = 0;
        isVisited[i] = false;
    }
    Queue queue;
    for(int k =0;k<n;k++) {
        if(strona[k] == 0) {
            strona[k] = 1;
        }
        queue.push(k);
        isVisited[k] = true;
        while(!queue.isEmpty()) {
            int w = queue.pop();

            for(int neighbor =0;neighbor<stopnie2[w];neighbor++) {
                if(!isVisited[graf[w][neighbor]-1]) {
                    isVisited[graf[w][neighbor]-1] = true;
                    queue.push(graf[w][neighbor]-1);
                }
                if(strona[w] == strona[graf[w][neighbor]-1]) {
                    delete[] isVisited;
                    delete[] strona;
                    return false;
                }
                if(strona[w] == 1) {
                    strona[graf[w][neighbor]-1]=2;
                }
                else if (strona[w] == 2) {
                    strona[graf[w][neighbor]-1]=1;
                }
            }
        }
    }
    delete[] isVisited;
    delete[] strona; // Zwolnienie pamięci
    return true;
}

void odwrocTablice(int* tablica,  long long int rozmiar) {
    for (int i = 0; i < rozmiar / 2; i++) {
        int temp = tablica[i];
        tablica[i] = tablica[rozmiar - i - 1];
        tablica[rozmiar - i - 1] = temp;
    }
}


void koloryWierzcholkow(int** graf,long long int n, int tab[]){

    int *kolory = new int[n];
    int *neighborColor = new int[n];

    for(int i =0; i < n; i++) {
        kolory[i] = 0;
    }
    for(int i =0; i < n; i++){
        int m = tab[i];

        for(int j=0;j<m;j++) {
            neighborColor[j] = kolory[graf[i][j]-1];
        }
        mergesort(neighborColor,0,m-1);
        int max = neighborColor[0];
        odwrocTablice(neighborColor,m);
        int kolor = 1;
        for(int j = 0;j<m;j++){
            if(neighborColor[j]!=0 && kolor < neighborColor[j]){
                break;
            }
            if(neighborColor[j] == kolor){
                kolor++;
                if(kolor>max){
                    break;
                }
            }
        }
        kolory[i] = kolor;

    }

    for(int l =0; l < n; l++) {
        printf("%d ",kolory[l]);
    }
    delete[] kolory;
    delete[] neighborColor;

    printf("\n");
}

void koloryWierzcholkowB(int** graf,int wierzcholki[],int tab[],long long int n,int stopnie2[]){

    int *kolory = new int[n];
    int *neighborColor = new int[n];
    for(int i =0; i < n; i++) {
        kolory[i] = 0;
        neighborColor[i]=0;
    }
    for(int i =0; i < n; i++) {

        int m = stopnie2[wierzcholki[i]];

        for (int j = 0; j < m; j++) {
            neighborColor[j] = kolory[graf[wierzcholki[i]][j] - 1];
        }
        mergesort(neighborColor, 0, m - 1);
        int max = neighborColor[0];
        odwrocTablice(neighborColor, m);
        int kolor = 1;
        for (int j = 0; j < m; j++) {
            if(neighborColor[j]!=0 && kolor < neighborColor[j]){
                break;
            }
            if (neighborColor[j] == kolor) {
                kolor++;
                if(kolor>max){
                    break;
                }
            }
        }
        kolory[wierzcholki[i]] = kolor;
    }

    for(int l =0; l < n; l++) {
        printf("%d ",kolory[l]);
    }
    delete[] kolory;
    delete[] neighborColor;
    printf("\n");

}


int main() {

    int k;
    scanf("%d", &k);
    for (int i = 0; i < k; i++) {
        long long int n;
        scanf("%lld", &n);
        int **graf = new int*[n+1];
        int *stopnie = new int[n+1];
        int *stopnie2 = new int[n+1];
        int *wierzcholki = new int[n+1];
        for (int i = 0; i < n; i++) {
            wierzcholki[i] = i;
            graf[i] = nullptr; // Inicjalizacja wskaźników jako nullptr
        }
        for (int j = 0; j < n; j++) {
            int m;
            scanf("%d", &m);
            stopnie[j] = m;
            stopnie2[j] =m;
            graf[j] = new int[m];
            for (int l = 0; l < m; l++) {
                int val;
                scanf("%d", &val);
                graf[j][l] = val;
            }
        }

        mergesort2(stopnie, wierzcholki, 0, n - 1);

        for (int p = 0; p < n; p++) {
            printf("%d ", stopnie[p]);
        }
        printf("\n%d\n", liczbaSkladowychSpojnosci(graf, n,stopnie2));
        if (dwudzielnosc(graf, n,stopnie2 )) {
            printf("T\n");
        } else {
            printf("F\n");
        }
//        printf("?\n");
        printf("?\n");
        printf("?\n");
        koloryWierzcholkow(graf, n,stopnie2);
        koloryWierzcholkowB(graf, wierzcholki, stopnie, n,stopnie2);
        printf("?\n");
        printf("?\n");
        printf("%lld\n", krawedzieDopelnienia(stopnie, n));

        // Zwolnienie pamięci
        for (int i = 0; i < n; i++) {
            delete[] graf[i];
        }
        delete[] graf;
        delete[] stopnie;
        delete[] wierzcholki;
        delete[] stopnie2;
    }

    return 0;
}