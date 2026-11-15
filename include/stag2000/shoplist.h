#ifndef STAG2000_SHOPLIST_H
#define STAG2000_SHOPLIST_H

/* Functions src/stag2000/shoplist.c defines. */
void Stg20_LoadShopSellList(Actor *a);
void Stg20_ShopListUpdate(Actor *a);
int Stg20_ByteListHas(u_char *s, int c);
int Stg20_IsPartInstalled(int id);
int Stg20_GetPartFitMsg(int id);
int Stg20_CountOwnedItem(int id);
void Stg20_FormatPrice(u_char *out, int v);
void Stg20_LoadShopBuyList(Actor *a, int id);
void Stg20_ShopListRefresh(Actor *a);
void Stg20_ShopListDestroy(Actor *a);
void Stg20_ShopListDraw(Actor *a);

#endif /* STAG2000_SHOPLIST_H */
