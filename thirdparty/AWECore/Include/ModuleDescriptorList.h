/*******************************************************************************
*
*				Audio Framework
*				---------------
*
********************************************************************************
*	  ModuleDescriptorList.h
********************************************************************************
*
*	  Description:	Public API - Module Descriptor List
*
*	  Copyright:	(c) 2007-2025 DSP Concepts, Inc. All rights reserved.
*					3235 Kifer Road
*					Santa Clara, CA 95054
*
*******************************************************************************/

/**
 * @defgroup ModuleDescriptorList Module Descriptor List
 * @ingroup AWECore
 * @brief Mutate the list of available module classes at runtime.
 */

/**
 * @file ModuleDescriptorList.h
 */

#ifndef _MODULEDESCRIPTORLIST_H
#define _MODULEDESCRIPTORLIST_H

#include <stddef.h>
#include <stdbool.h>

/**
 * @addtogroup ModuleDescriptorList
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Element of @ref _ModuleDescriptorList.
 *
 * Contains a pointer to an array of module descriptors (used by awe_moduleDescriptorList_* API functions).
 *
 * @see ModuleDescriptorList
 */
typedef struct _ModuleDescriptorListEntry
{
    size_t length; /**< Length of the descriptor array */
    const void * const * descriptors; /**< Pointer to an array of @ref ModClassModule structs. */
    struct _ModuleDescriptorListEntry *next; /**< Next entry in the linked list */
} ModuleDescriptorListEntry;

/**
 * @brief Linked list containing module descriptor entries.
 *
 * Should be initialized to zeros and manipulated with mutator functions.
 */
typedef struct _ModuleDescriptorList
{
    size_t length; /**< Number of entries in the list. */
    ModuleDescriptorListEntry *head; /**< Pointer to the first entry in the list. */
    ModuleDescriptorListEntry *last; /**< Pointer to the last entry in the list. */
} ModuleDescriptorList;

/**
 * @brief Insert an entry at the beginning of the list.
 *
 * @param[in] list      ModuleDescriptorList to mutate.
 * @param[in] entry     Entry to prepend. Note that the list does not take ownership of the entry.
 *                      If it was dynamically allocated, the caller is responsible for freeing it.
 * @return True if the operation was successful, false otherwise.
 * @public @memberof _ModuleDescriptorList
 */
bool awe_moduleDescriptorList_prepend(ModuleDescriptorList *list, ModuleDescriptorListEntry *entry);

/**
 * @brief Insert an entry at the end of the list.
 *
 * @param[in] list      ModuleDescriptorList to mutate.
 * @param[in] entry     Entry to append. Note that the list does not take ownership of the entry.
 *                      If it was dynamically allocated, the caller is responsible for freeing it.
 * @return True if the operation was successful, false otherwise.
 * @public @memberof _ModuleDescriptorList
 */
bool awe_moduleDescriptorList_append(ModuleDescriptorList *list, ModuleDescriptorListEntry *entry);

/**
 * @brief Remove the first entry of the module descriptor list.
 *
 * @param[in] list      ModuleDescriptorList to mutate.
 * @return              The entry which was removed, or NULL if the list is empty/invalid.
 *                      If the entry was dynamically allocated, then it is now safe to free it.
 * @public @memberof _ModuleDescriptorList
 */
ModuleDescriptorListEntry *awe_moduleDescriptorList_removeHead(ModuleDescriptorList *list);

#ifdef __cplusplus
} /* __cplusplus */
#endif

/**
 * @}
 */

#endif /* _MODULEDESCRIPTORLIST_H */
