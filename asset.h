/* asset.h : Asset Management */
void manageAssets(void)
{
    struct Asset a;
    int i;
    if (readChoice("1. Add asset  2. View assets", 1, 2) == 2) {
        for (i = 0; i < assetCount; i++)
            printf("%d | %s | %s | SN %s | Emp %d | %s | bought %s | warranty %s | %s\n",
                   assets[i].asset_id, assets[i].asset_name, assets[i].asset_type,
                   assets[i].serial_no, assets[i].employee_id, assets[i].department,
                   assets[i].purchase_date, assets[i].warranty, assets[i].status);
        if (assetCount == 0) printf("No assets.\n");
        return;
    }
    if (assetCount == MAX) { printf("Asset list is full.\n"); return; }
    a.asset_id = readInt("Asset ID");
    readText("Asset name", a.asset_name, 40);
    readText("Type (Laptop/Printer/Server...)", a.asset_type, 20);
    readText("Serial number", a.serial_no, 30);
    a.employee_id = readInt("Assigned employee ID");
    readText("Department", a.department, 30);
    readText("Purchase date", a.purchase_date, 12);
    readText("Warranty expiry", a.warranty, 12);
    readText("Asset status", a.status, 20);
    assets[assetCount++] = a;
    saveAll();
    printf("Asset added.\n");
}
