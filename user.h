/* user.h : User Management and Login System */

void registerUser(void)
{
    struct User u;

    if (userCount == MAX) {
        printf("User list is full.\n");
        return;
    }

    u.user_id = readInt("User ID (1-30000)");
    u.employee_id = readInt("Employee ID (1-30000)");

    if (u.user_id <= 0 || u.employee_id <= 0 ||
        findUser(u.user_id) >= 0 || findEmployee(u.employee_id) >= 0) {
        printf("Invalid or duplicate ID.\n");
        return;
    }

    readText("Name", u.name, 50);
    readText("Department", u.department, 30);
    readText("Email", u.email, 50);
    readText("Mobile number", u.mobile, 15);

    printf("2.IT Manager 3.IT Technician 4.Employee\n");
    u.role = readChoice("Role", 2, 4);

    readText("Set password", u.password, 20);

    users[userCount++] = u;
    saveAll();

    printf("User registered.\n");
}

void viewUsers(void)
{
    int i;
    for (i = 0; i < userCount; i++)
        printf("User %d | Emp %d | %s | %s | %s | %s | %s\n", users[i].user_id,
               users[i].employee_id, users[i].name, users[i].department,
               users[i].email, users[i].mobile, roles[users[i].role - 1]);
    if (userCount == 0) printf("No users.\n");
}
void login(void)
{
    int i, id;
    char pass[20];
    id = readInt("User ID");
    readText("Password", pass, 20);
    loginRole = 0;
    i = findUser(id);
    if (i >= 0 && strcmp(pass, users[i].password) == 0) loginRole = users[i].role;
    if (loginRole == 0) printf("Wrong ID or password.\n");
    else printf("Logged in as %s.\n", roles[loginRole - 1]);
}
int allowed(int highestRole)
{
    if (loginRole >= 1 && loginRole <= highestRole) return 1;
    printf("Access denied. Use option 18 to login with the correct role.\n");
    return 0;
}
