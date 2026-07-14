#pragma once

struct Bond {
    int id; // 1-based index
    int atom1Id; // ID of the first atom
    int atom2Id; // ID of the second atom
    int type; // 1 = single, 2 = double, 3 = triple, 4 = aromatic, etc.
    bool isRotatable;
    
    Bond(int _id, int _a1, int _a2, int _type, bool _rotatable = false)
        : id(_id), atom1Id(_a1), atom2Id(_a2), type(_type), isRotatable(_rotatable) {}
};
