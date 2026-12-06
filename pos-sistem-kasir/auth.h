/*
 * ============================================================================
 * POS SISTEM KASIR & INVENTORI - HEADER AUTENTIKASI & RBAC
 * ============================================================================
 */

#ifndef AUTH_H
#define AUTH_H

#include "pos_types.h"

int muatUsersDariBinary(User **usersOut, const char *filename);
bool simpanUsersKeBinary(const User *users, int jumlah, const char *filename);

bool prosesLogin(User *userAktif);
void menuManajemenUser(const User *userAktif);

#endif /* AUTH_H */
