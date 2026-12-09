#ifndef SHOPCONFIG_H
#define SHOPCONFIG_H

#define SHOP_ITEM_NAME_LENGTH 10
#define SHOP_ITEM_SPACING 4
#define SHOP_PRICE_LENGTH 5
#define SHOP_BITS_LENGTH 4

// Start of the price
#define SHOP_PRICE_OFFSET (SHOP_ITEM_NAME_LENGTH + SHOP_ITEM_SPACING)
// Start of BITs
#define SHOP_BITS_OFFSET (SHOP_PRICE_OFFSET + SHOP_PRICE_LENGTH)
// Total length is the sum of the above lengths/spacing + 1 trailing spacing + terminator
// 25 by default
#define SHOP_TOTAL_STRING_LENGTH (SHOP_BITS_OFFSET + SHOP_BITS_LENGTH + 1 + 1)


#define PART_ITEM_NAME_LENGTH 15
// This should be <= PART_ITEM_NAME_LENGTH. Used for the empty ------ part entries
#define PART_EMPTY_NAME_LENGTH 10
#define PART_PRICE_LENGTH 5
// Adjust if bit string is changed. Does not include terminator
#define PART_BIT_LENGTH 3

#define PART_PRICE_OFFSET PART_ITEM_NAME_LENGTH
#define PART_BIT_OFFSET (PART_PRICE_OFFSET + PART_PRICE_LENGTH)
// Bit offset + bit length + terminator
#define PART_TOTAL_STRING_LENGTH (PART_BIT_OFFSET + PART_BIT_LENGTH + 1)
#endif