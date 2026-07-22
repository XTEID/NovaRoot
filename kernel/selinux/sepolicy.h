#ifndef __NOVA_H_SEPOLICY
#define __NOVA_H_SEPOLICY

#include <linux/types.h>

#include "ss/policydb.h"

struct selinux_policy *nova_dup_sepolicy(struct selinux_policy *old_pol);

void nova_destroy_sepolicy(struct selinux_policy *orig);

// Operation on types
bool nova_type(struct policydb *db, const char *name, const char *attr);
bool nova_attribute(struct policydb *db, const char *name);
bool nova_permissive(struct policydb *db, const char *type);
bool nova_enforce(struct policydb *db, const char *type);
bool nova_typeattribute(struct policydb *db, const char *type, const char *attr);
bool nova_exists(struct policydb *db, const char *type);

// Access vector rules
bool nova_allow(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *perm);
bool nova_deny(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *perm);
bool nova_auditallow(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *perm);
bool nova_dontaudit(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *perm);

// Extended permissions access vector rules
bool nova_allowxperm(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *range);
bool nova_auditallowxperm(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *range);
bool nova_dontauditxperm(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *range);

// Type rules
bool nova_type_transition(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *def,
                         const char *obj);
bool nova_type_change(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *def);
bool nova_type_member(struct policydb *db, const char *src, const char *tgt, const char *cls, const char *def);

// File system labeling
bool nova_genfscon(struct policydb *db, const char *fs_name, const char *path, const char *ctx);

#endif
