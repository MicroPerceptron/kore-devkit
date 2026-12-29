/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_PCI_NAMES_H
#define KORE_PCI_NAMES_H

#ifdef __cplusplus
extern "C" {
#else

_Static_assert(sizeof(unsigned short) == 2 && sizeof(unsigned int) == 4,
               "<kore/pci_names.h> expects a 16-bit short and a 32-bit int");
#endif

/* UTF-8 with an explicit length. A missing name returns NULL and length 0.
 * Supply a valid out_len. Do not free or modify the returned bytes. */
const unsigned char *kore_pci_vendor_name(unsigned short vendor,
                                          unsigned int *out_len);

const unsigned char *kore_pci_device_name(unsigned short vendor,
                                          unsigned short device,
                                          unsigned int *out_len);

#ifdef __cplusplus
}
#endif

#endif
