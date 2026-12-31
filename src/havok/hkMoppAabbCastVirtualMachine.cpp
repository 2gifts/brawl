#include <havok/hkBase.h>

// Cache a successful product check across casts.
static hkBool s_productChecked(false);

#include <havok/hkMoppBvTreeShape.h>
#include <havok/hkCdBody.h>
#include <havok/hkMoppAabbCastVirtualMachine.h>
#include <havok/hkCollisionInput.h>
#include <havok/hkCollisionDispatcher.h>
#include <havok/hkShapeCollection.h>
#include <havok/hkCdPoint.h>
#include <havok/hkIostream.h>
#include <havok/hkError.h>
extern "C" bool fn_8029F0C8(int product);
namespace hkMoppAabbCast {
#pragma fp_contract on
// The tree query handed to fn_8032117C (map name queryRayOnTree). HYPOTHESIS: the names.
struct AabbCastQuery {
    hkVector4 m_offset;      // 0x00
    hkVector4 m_extents;     // 0x10
    hkReal m_extentSum;      // 0x20
    int unk24;               // 0x24
    hkReal m_scale;          // 0x28
    int unk2C;               // 0x2C
    int unk30;               // 0x30
};
// QRFN-BEGIN
typedef void (*AabbCastLinearCastFunc)(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, void*,
                                       void*);

// The cast of the shape against one terminal of the tree (inlined into fn_8032117C; HYPOTHESIS: a member of the
// machine in the original).
static inline void AabbCastVirtualMachine_addHit(AabbCastVirtualMachine* vm, u32 key) {
    const AabbCastInput* input = vm->m_input;
    const hkShapeCollection* collection = ((const hkBvTreeShape*)input->m_moppBody->m_shape)->getShapeCollection();
    if (input->m_collisionInput->m_filter->isCollisionEnabled(*input->m_collisionInput, *input->m_castBody,
                                                               *input->m_moppBody, *collection, key)) {
        hkShapeContainer::ShapeBuffer buffer;
        const hkShape* child = collection->getChildShape(key, buffer);
        hkCdBody body(vm->m_input->m_moppBody);
        body.m_shape = (hkShape*)child;
        body.m_shapeKey = key;
        int type = child->getType();
        ((AabbCastLinearCastFunc)vm->m_input->m_collisionInput->m_dispatcher->getLinearCastFunc(vm->m_castObjectType,
                                                                                           type))(
            *vm->m_input->m_castBody, body, *vm->m_input->m_collisionInput, vm->m_castCollector, vm->m_startCollector);
        vm->m_earlyOutHitFraction = ((hkCdPointCollector*)vm->m_castCollector)->m_earlyOutDistance;
    }
}

// fn_8032117C (map name queryRayOnTree): walks the MOPP code with the cast ray (two points in the code's integer
// space, clipped in place) and casts the shape against every terminal the swept box reaches; one side of a split
// that the ray crosses is walked recursively, the other in the loop.
// TODO: clean up: fn_ name, raw layouts of the machine and query (unk30 is the first word of the property array: the
// property commands index past it), statement orders that only follow the target's schedule (the split cases and the
// multi-byte terminal ids), the `end` references (they keep &ray[1] as a base as in the target).
extern "C" void fn_8032117C(AabbCastVirtualMachine* vm, const AabbCastQuery* query, const u8* PC, hkVector4* ray) {
    AabbCastQuery stackQuery;
    hkReal leftHi;
    hkReal rightLo;
    hkReal r1;
    hkReal r0;
    int axis;
    unsigned int offsetRight;
    // The left child's offset of a split; also holds the jump offsets and the terminal id.
    unsigned int offset;
    unsigned int part;
    for (;;) {
        unsigned int command = *PC;
        axis = 999;
        switch (command) {
        case 0x13: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(1) + query->m_extents(2));
            r0 = ray[0](1) + ray[0](2);
            r1 = ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x14: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(1) + query->m_extents(2));
            r0 = ray[0](1) - ray[0](2);
            r1 = ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x15: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(2));
            r0 = ray[0](0) + ray[0](2);
            r1 = ray[1](0) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x16: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(2));
            r0 = ray[0](0) - ray[0](2);
            r1 = ray[1](0) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x17: {
            leftHi = (hkReal)(int)(PC[1] * 2);
            rightLo = (hkReal)(int)(PC[2] * 2);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(1));
            r0 = ray[0](0) + ray[0](1);
            r1 = ray[1](0) + ray[1](1);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x18: {
            leftHi = (hkReal)(int)(PC[1] * 2 - 255);
            rightLo = (hkReal)(int)(PC[2] * 2 - 255);
            hkReal ext = 2.0f * (query->m_extents(0) + query->m_extents(1));
            r0 = ray[0](0) - ray[0](1);
            r1 = ray[1](0) - ray[1](1);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x19: {
            leftHi = (hkReal)(int)(PC[1] * 3);
            rightLo = (hkReal)(int)(PC[2] * 3);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) + ray[0](1) + ray[0](2);
            r1 = ray[1](0) + ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1A: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 255);
            rightLo = (hkReal)(int)(PC[2] * 3 - 255);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) + ray[0](1) - ray[0](2);
            r1 = ray[1](0) + ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1B: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 255);
            rightLo = (hkReal)(int)(PC[2] * 3 - 255);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) - ray[0](1) + ray[0](2);
            r1 = ray[1](0) - ray[1](1) + ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x1C: {
            leftHi = (hkReal)(int)(PC[1] * 3 - 510);
            rightLo = (hkReal)(int)(PC[2] * 3 - 510);
            hkReal ext = query->m_extentSum;
            r0 = ray[0](0) - ray[0](1) - ray[0](2);
            r1 = ray[1](0) - ray[1](1) - ray[1](2);
            leftHi += ext;
            rightLo -= ext;
            goto split4;
        }
        case 0x20:
        case 0x21:
        case 0x22: {
            axis = command - 0x20;
            unsigned int v = PC[1];
            offsetRight = PC[2];
            hkReal ext = query->m_extents(axis);
            offset = 0;
            rightLo = (hkReal)v;
            r0 = ray[0](axis);
            PC += 3;
            const hkVector4& end = ray[1];
            r1 = end(axis);
            leftHi = 1.0f + rightLo;
            rightLo -= ext;
            leftHi += ext;
            goto split;
        }
        case 0x23:
        case 0x24:
        case 0x25: {
            axis = command - 0x23;
            leftHi = (hkReal)(unsigned int)PC[1];
            rightLo = (hkReal)(unsigned int)PC[2];
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
            r0 = ray[0](axis);
            const hkVector4& end = ray[1];
            r1 = end(axis);
            offset = (PC[3] << 8) + PC[4];
            offsetRight = (PC[5] << 8) + PC[6];
            PC += 7;
            goto split;
        }
        case 0x10:
        case 0x11:
        case 0x12: {
            axis = command - 0x10;
            leftHi = (hkReal)(unsigned int)PC[1];
            rightLo = (hkReal)(unsigned int)PC[2];
            hkReal ext = query->m_extents(axis);
            r0 = ray[0](axis);
            const hkVector4& end = ray[1];
            r1 = end(axis);
            leftHi += ext;
            rightLo -= ext;
        }
        split4:
            offsetRight = PC[3];
            offset = 0;
            PC += 4;
        split:
            if (r1 < rightLo && r0 < rightLo) {
                PC += offset;
                continue;
            }
            PC += offsetRight;
            if (r0 > leftHi && r1 > leftHi) {
                continue;
            }
            {
                hkReal d0Hi = r0 - leftHi;
                hkReal d0Lo = r0 - rightLo;
                hkReal d1Hi = r1 - leftHi;
                hkReal d1Lo = r1 - rightLo;
                struct Ray {
                    hkVector4 m_p[2];
                    Ray() {}
                } r;
                r.m_p[0] = ray[0];
                r.m_p[1] = ray[1];
                if (d0Hi < d1Hi) {
                    if (d0Hi * d1Hi < 0.0f) {
                        hkReal t = d0Hi / (d0Hi - d1Hi);
                        r.m_p[1].setInterpolate4(ray[0], ray[1], t);
                    }
                    fn_8032117C(vm, query, PC - offsetRight + offset, r.m_p);
                    if (d0Lo * d1Lo < 0.0f) {
                        hkReal t = d0Lo / (d0Lo - d1Lo);
                        ray[0].setInterpolate4(ray[0], ray[1], t);
                    }
                    if (vm->m_earlyOutHitFraction < vm->m_hitFraction) {
                        hkReal f = vm->m_earlyOutHitFraction;
                        vm->m_hitFraction = f;
                        hkVector4 p;
                        p.setInterpolate4(vm->m_input->m_from, vm->m_input->m_to, f);
                        ray[1].setSub4(p, vm->m_code->m_info);
                        ray[1].mul4(query->m_scale);
                        ray[1].sub4(query->m_offset);
                        if (axis < 3) {
                            const hkVector4& end = ray[1];
                            if (end(axis) < rightLo) {
                                return;
                            }
                            continue;
                        }
                    }
                } else {
                    if (d0Lo * d1Lo < 0.0f) {
                        hkReal t = d0Lo / (d0Lo - d1Lo);
                        r.m_p[1].setInterpolate4(ray[0], ray[1], t);
                    }
                    fn_8032117C(vm, query, PC, r.m_p);
                    if (d0Hi * d1Hi < 0.0f) {
                        hkReal t = d0Hi / (d0Hi - d1Hi);
                        ray[0].setInterpolate4(ray[0], ray[1], t);
                    }
                    if (vm->m_earlyOutHitFraction < vm->m_hitFraction) {
                        hkReal f = vm->m_earlyOutHitFraction;
                        vm->m_hitFraction = f;
                        hkVector4 p;
                        p.setInterpolate4(vm->m_input->m_from, vm->m_input->m_to, f);
                        ray[1].setSub4(p, vm->m_code->m_info);
                        ray[1].mul4(query->m_scale);
                        ray[1].sub4(query->m_offset);
                        if (axis < 3) {
                            const hkVector4& end = ray[1];
                            if (end(axis) > leftHi) {
                                return;
                            }
                        }
                    }
                    PC = PC - offsetRight + offset;
                }
            }
            continue;
        case 0x29:
        case 0x2A:
        case 0x2B: {
            axis = command - 0x29;
            int lo = (PC[1] << 16) + (PC[2] << 8) + PC[3];
            int hi = (PC[4] << 16) + (PC[5] << 8) + PC[6];
            PC += 7;
            rightLo = vm->m_ItoFScale * (hkReal)lo;
            leftHi = vm->m_ItoFScale * (hkReal)hi;
            rightLo *= query->m_scale;
            leftHi *= query->m_scale;
            rightLo -= query->m_offset(axis);
            leftHi -= query->m_offset(axis);
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
            goto doubleCut;
        }
        case 0x26:
        case 0x27:
        case 0x28: {
            axis = command - 0x26;
            rightLo = (hkReal)(unsigned int)PC[1];
            leftHi = (hkReal)(unsigned int)PC[2];
            PC += 3;
            rightLo -= query->m_extents(axis);
            leftHi += query->m_extents(axis);
        }
        doubleCut: {
            r0 = ray[0](axis);
            r1 = ray[1](axis);
            hkVector4* end;
            int i;
            if (r0 < r1) {
                if (r1 < rightLo) {
                    return;
                }
                if (r0 > leftHi) {
                    return;
                }
                i = 0;
            } else {
                if (r0 < rightLo) {
                    return;
                }
                if (r1 > leftHi) {
                    return;
                }
                i = 1;
            }
            hkReal da = r0 - leftHi;
            hkReal db = r1 - leftHi;
            hkVector4 ray0 = ray[0];
            hkVector4 ray1 = ray[1];
            if (da * db < 0.0f) {
                hkReal t = da / (da - db);
                end = &ray[1 - i];
                end->setInterpolate4(ray0, ray1, t);
            }
            hkReal ea = r0 - rightLo;
            hkReal eb = r1 - rightLo;
            if (ea * eb < 0.0f) {
                hkReal t = ea / (ea - eb);
                ray[i].setInterpolate4(ray0, ray1, t);
            }
            continue;
        }
        case 0x05:
            offset = PC[1];
            PC += 2;
            PC += offset;
            continue;
        case 0x06: {
            part = PC[1];
            offset = PC[2];
            PC += 3;
            part <<= 8;
            PC = part + (PC + offset);
            continue;
        }
        case 0x07: {
            part = PC[1];
            unsigned int mid = PC[2];
            offset = PC[3];
            PC += 4;
            part <<= 16;
            mid <<= 8;
            part = offset + part;
            PC = part + (PC + mid);
            continue;
        }
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x04: {
            int shift = command;
            hkVector4 origin;
            origin.set((hkReal)(unsigned int)PC[1], (hkReal)(unsigned int)PC[2], (hkReal)(unsigned int)PC[3], 0.0f);
            hkReal scale = (hkReal)(1 << shift);
            hkVector4 scale4;
            scale4.setAll(scale);
            ray[0].sub4(origin);
            ray[1].sub4(origin);
            ray[0].setMul4(ray[0], scale4);
            ray[1].setMul4(ray[1], scale4);
            stackQuery.m_offset.setAdd4(query->m_offset, origin);
            stackQuery.m_offset.setMul4(stackQuery.m_offset, scale4);
            stackQuery.unk24 = query->unk24 + shift;
            stackQuery.m_scale = query->m_scale * scale;
            stackQuery.m_extents.setMul4(scale, query->m_extents);
            stackQuery.m_extentSum = query->m_extentSum * scale;
            stackQuery.unk30 = query->unk30;
            stackQuery.unk2C = query->unk2C;
            query = &stackQuery;
            PC += 4;
            continue;
        }
        case 0x50:
            offset = PC[1];
            goto terminal;
        case 0x51:
            offset = PC[2];
            part = PC[1];
            part <<= 8;
            offset += part;
            goto terminal;
        case 0x52:
            offset = PC[1];
            offset <<= 16;
            part = PC[2];
            part <<= 8;
            part += PC[3];
            offset += part;
            goto terminal;
        case 0x53:
            offset = PC[1];
            offset <<= 24;
            part = PC[2];
            part <<= 16;
            offset += part;
            offset += PC[4];
            part = PC[3];
            part <<= 8;
            offset += part;
            goto terminal;
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
            offset = command - 0x30;
        terminal:
            offset += query->unk2C;
            AabbCastVirtualMachine_addHit(vm, offset);
            return;
        case 0x09: {
            unsigned int v = PC[1];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            PC += 2;
            stackQuery.unk2C += v;
            continue;
        }
        case 0x0A: {
            unsigned int v = (PC[1] << 8) + PC[2];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            PC += 3;
            stackQuery.unk2C += v;
            continue;
        }
        case 0x0B: {
            unsigned int v = (PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4];
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            stackQuery.unk2C = v;
            PC += 5;
            continue;
        }
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
            (&stackQuery.unk30)[command - 0x60] = PC[1];
            PC += 2;
        propertyCopy: {
            int property = stackQuery.unk30;
            if (query != &stackQuery) {
                stackQuery = *query;
                query = &stackQuery;
            }
            stackQuery.unk30 = property;
            continue;
        }
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
            (&stackQuery.unk30)[command - 0x64] = (PC[1] << 8) + PC[2];
            PC += 3;
            goto propertyCopy;
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
            (&stackQuery.unk30)[command - 0x68] = (PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4];
            PC += 5;
            goto propertyCopy;
        default: {
            char buf[0x200];
            hkOstream os(buf, 0x200, hkBool(true));
            os << "Unknown command - This mopp data has been corrupted (check for memory trashing), or an "
                  "hkMoppBvTreeShape has been pointed at invalid mopp data.\n";
            hkError::getInstance().message(3, 0x1298FEDD, buf, "hkMoppAabbCastVirtualMachine.cpp", 455);
            continue;
        }
        case 0x00:
            return;
        }
    }
}
// QRFN-END

// fn_80322590 (map name aabbCast): checks the product key once, records the cast, then queries the MOPP tree with
// the ray from the cast's start to its end and the half extents, both in the code's integer space.
// TODO: clean up: fn_ names and the raw layouts of the machine, its input and the query; the castBody and w locals
// are match-only.
extern "C" void fn_80322590(AabbCastVirtualMachine* vm, const AabbCastInput& input, void* castCollector,
                            void* startCollector) {
    if (!(bool)s_productChecked) {
        s_productChecked = fn_8029F0C8(4);
        if (!(bool)s_productChecked) {
            return;
        }
    }
    vm->m_input = &input;
    const hkCdBody* castBody = input.m_castBody;
    vm->m_code = ((const hkMoppBvTreeShape*)input.m_moppBody->m_shape)->getMoppCode();
    vm->m_castCollector = castCollector;
    vm->m_startCollector = startCollector;
    vm->m_castObjectType = castBody->m_shape->getType();
    vm->m_earlyOutHitFraction = 1.0f;
    vm->m_hitFraction = 1.0f;
    const u8* code = (const u8*)vm->m_code->m_data.m_data;
    struct Ray {
        hkVector4 m_p[2];
        Ray() {}
    } r;
    AabbCastQuery query;
    query.m_offset.setZero4();
    hkReal w = vm->m_code->m_info.w;
    vm->m_ItoFScale = 1.0f / w;
    hkSimdReal scale = vm->m_code->m_info.w / 65536.0f;
    query.m_scale = scale;
    query.m_extents.setMul4(scale, input.m_halfExtents);
    hkReal sum = input.m_halfExtents.x + input.m_halfExtents.y + input.m_halfExtents.z;
    // MATCH-ONLY: the factor bound to a reference keeps the operand order of the multiply.
    const hkReal& three = 3.0f;
    query.m_extentSum = sum * three;
    r.m_p[0].setSub4(input.m_from, vm->m_code->m_info);
    r.m_p[1].setSub4(input.m_to, vm->m_code->m_info);
    r.m_p[0].mul4(scale);
    r.m_p[1].mul4(scale);
    query.unk2C = 0;
    query.unk24 = 0;
    query.unk30 = 0;
    fn_8032117C(vm, &query, code, r.m_p);
}
} // namespace hkMoppAabbCast
