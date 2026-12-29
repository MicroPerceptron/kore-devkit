/* SPDX-License-Identifier: MIT */
#ifndef PROBE_H
#define PROBE_H

/* Return zero if the running program can resolve this export. */
int probe_export(const char *symbol);

#endif
