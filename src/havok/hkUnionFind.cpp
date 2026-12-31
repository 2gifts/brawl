#include <havok/hkUnionFind.h>

static inline int* parentData(hkArrayBase* a) {
    return (int*)a->m_data;
}

hkUnionFind::hkUnionFind(hkArrayBase& parents, int numElements) {
    m_parents = &parents;
    if ((parents.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) < numElements) {
        int doubled = (parents.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK) * 2;
        hkArrayUtil::_reserve(&parents, numElements < doubled ? doubled : numElements, 4);
    }
    parents.m_size = numElements;
    for (int i = 0; i < numElements; i++) {
        parentData(m_parents)[i] = -1;
    }
}

// Follows the parents of node up to its root.
static inline int findRoot(hkArrayBase* parents, int node) {
    int root = node;
    for (;;) {
        int p = parentData(parents)[root];
        if (p < 0) {
            break;
        }
        root = p;
    }
    return root;
}

static inline int& parentAt(hkArrayBase* parents, u32 node) {
    return parentData(parents)[node];
}

// HYPOTHESIS: by-value counterpart of parentAt, used where only the value is needed.
static inline int parentOf(hkArrayBase* parents, u32 node) {
    return parentData(parents)[node];
}

void hkUnionFind::addEdge(int a, int b) {
    if (a > b) {
        int t = a;
        a = b;
        b = t;
    }
    int ra = findRoot(m_parents, a);
    while (parentData(m_parents)[a] >= 0) {
        int next = parentData(m_parents)[a];
        parentData(m_parents)[a] = ra;
        a = next;
    }
    int rb = findRoot(m_parents, b);
    while (parentOf(m_parents, b) >= 0) {
        int next = parentAt(m_parents, b);
        parentAt(m_parents, b) = rb;
        b = next;
    }
    if (a == b) {
        return;
    }
    int sa = parentOf(m_parents, a);
    if (a < b) {
        parentAt(m_parents, a) = sa + parentAt(m_parents, b);
        parentAt(m_parents, b) = a;
    } else {
        parentAt(m_parents, b) = parentAt(m_parents, b) + sa;
        parentAt(m_parents, a) = b;
    }
}

// MATCH-ONLY: out-of-line call from assignGroups, and direct m_data access (no parentData helper inside the region).
#pragma dont_inline on
void hkUnionFind::collapseTree() {
    int* end;
    int* p;
    p = ((int*)m_parents->m_data);
    end = p + m_parents->m_size;
    for (; p != end; p++) {
        if (*p >= 0) {
            while (((int*)m_parents->m_data)[*p] >= 0) {
                *p = ((int*)m_parents->m_data)[*p];
            }
        }
    }
}
#pragma dont_inline reset

void hkUnionFind::assignGroups(hkArrayBase& groupSizes) {
    collapseTree();
    int numGroups = 0;
    for (int i = 0; i < m_parents->m_size; i++) {
        int p = parentData(m_parents)[i];
        if (p < 0) {
            int size = -p;
            int cap = groupSizes.m_capacityAndFlags & hkArrayBase::CAPACITY_MASK;
            if (groupSizes.m_size == cap) {
                hkArrayUtil::_reserveMore(&groupSizes, 4);
            }
            ((int*)groupSizes.m_data)[groupSizes.m_size++] = size;
            parentData(m_parents)[i] = numGroups;
            numGroups++;
        } else {
            int* data = parentData(m_parents);
            data[i] = data[p];
        }
    }
    int n = groupSizes.m_size;
    int largestSize = ((int*)groupSizes.m_data)[0];
    int largest = 0;
    for (int k = 1; k < n; k++) {
        if (((int*)groupSizes.m_data)[k] > largestSize) {
            largestSize = ((int*)groupSizes.m_data)[k];
            largest = k;
        }
    }
    if (largest != 0) {
        hkLocalBuffer<int> perm(n);
        for (int k = 0; k < n; k++) {
            perm[k] = k;
        }
        perm[0] = largest;
        perm[largest] = 0;
        ((int*)groupSizes.m_data)[largest] = ((int*)groupSizes.m_data)[0];
        ((int*)groupSizes.m_data)[0] = largestSize;
        for (int i = 0; i < m_parents->m_size; i++) {
            int* data = parentData(m_parents);
            data[i] = perm[data[i]];
        }
    }
}
