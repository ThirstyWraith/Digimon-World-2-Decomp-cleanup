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

#endif