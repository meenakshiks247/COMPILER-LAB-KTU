#include <stdio.h>
#include <stdbool.h>

#define MAX 20
#define MAX_SYMBOLS 5

int n_states, n_symbols;
int dfa[MAX][MAX_SYMBOLS];       // DFA transitions
int start_state, accept[MAX], n_accept;
char symbols[100];
// Table for marking distinguishable pairs
bool marked[MAX][MAX];           // only upper triangle used

// Check if a state is accepting
bool is_accepting(int state) {
    for(int i=0;i<n_accept;i++)
        if(accept[i]==state) return true;
    return false;
}

// Find representative after merging
int find_rep(int rep[], int x) {
    if(rep[x]==x) return x;
    return rep[x] = find_rep(rep, rep[x]);
}

int main() {
    printf("Enter number of DFA states: ");
    scanf("%d",&n_states);
    printf("Enter number of input symbols: ");
    scanf("%d",&n_symbols);
    printf("Enter the input symbols: ");
    for (int i = 0; i < n_symbols; i++) scanf(" %c", &symbols[i]);
    printf("Enter DFA transitions (state0 state1 ... stateN-1 for each state):\n");
    for(int i=0;i<n_states;i++)
        for(int s=0;s<n_symbols;s++)
            scanf("%d",&dfa[i][s]);

    printf("Enter start state: ");
    scanf("%d",&start_state);
    printf("Enter number of accepting states: ");
    scanf("%d",&n_accept);
    printf("Enter accepting states:\n");
    for(int i=0;i<n_accept;i++)
        scanf("%d",&accept[i]);

    // Step 1: initialize table
    for(int i=0;i<n_states;i++)
        for(int j=i+1;j<n_states;j++)
            marked[i][j] = (is_accepting(i) != is_accepting(j)); // mark if one accepts and other doesn't

    // Step 2: iterative marking
    bool changed = true;
    while(changed) {
        changed = false;
        for(int i=0;i<n_states;i++) {
            for(int j=i+1;j<n_states;j++) {
                if(marked[i][j]) continue; // already marked
                for(int s=0;s<n_symbols;s++) {
                    int t1 = dfa[i][s];
                    int t2 = dfa[j][s];
                    if(t1>t2){ int tmp=t1;t1=t2;t2=tmp;} // normalize
                    if(t1!=t2 && marked[t1][t2]) {
                        marked[i][j]=true;
                        changed=true;
                        break;
                    }
                }
            }
        }
    }

    // Step 3: merge equivalent states
    int rep[MAX]; // representative of each state
    for(int i=0;i<n_states;i++) rep[i]=i;

    for(int i=0;i<n_states;i++)
        for(int j=i+1;j<n_states;j++)
            if(!marked[i][j])
                rep[j]=i; // merge j into i

    printf("\nMinimized DFA states and transitions:\n");
    printf("State\t\t\t ");
    for (int k = 0; k< n_symbols;++k){
      printf("%c\t", symbols[k]);
    }
    printf("\n");
    for(int i=0;i<n_states;i++) {
        if(rep[i]==i) { // print only representatives
            printf("State %d ( ", i);
            for(int j=0;j<n_states;j++)
                if(rep[j]==i) printf("%d ",j);
            printf(")\t\t");
            for(int s=0;s<n_symbols;s++)
                printf("S%d\t",rep[dfa[i][s]]);
              printf("\n");
       }
    }
    // New start state
    printf("New start state: %d\n", rep[start_state]);

    // New accepting states
    printf("New accepting states: ");
    for(int i=0;i<n_states;i++)
        if(rep[i]==i && is_accepting(i))
            printf("%d ",i);
    printf("\n");

    return 0;
}
