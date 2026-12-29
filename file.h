/* file.h : File Management */
void saveAll(void)
{
    FILE *fp;
    fp = fopen("users.dat", "wb");
    if (fp != NULL) {
        fwrite(users, sizeof(struct User), userCount, fp);
        fclose(fp);
    }
    fp = fopen("tickets.dat", "wb");
    if (fp != NULL) {
        fwrite(tickets, sizeof(struct Ticket), ticketCount, fp);
        fclose(fp);
    }
    fp = fopen("assets.dat", "wb");
    if (fp != NULL) {
        fwrite(assets, sizeof(struct Asset), assetCount, fp);
        fclose(fp);
    }
}
void loadAll(void)
{
    FILE *fp;
    fp = fopen("users.dat", "rb");
    if (fp != NULL) {
        userCount = fread(users, sizeof(struct User), MAX, fp);
        fclose(fp);
    }
    fp = fopen("tickets.dat", "rb");
    if (fp != NULL) {
        ticketCount = fread(tickets, sizeof(struct Ticket), MAX, fp);
        fclose(fp);
    }
    fp = fopen("assets.dat", "rb");
    if (fp != NULL) {
        assetCount = fread(assets, sizeof(struct Asset), MAX, fp);
        fclose(fp);
    }
}
