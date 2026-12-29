# IT Help Desk Management System

A menu-driven IT Help Desk Management System developed in C with MySQL integration. The project is designed to support the handling of employee IT support requests, ticket assignment and tracking, asset records, troubleshooting information, feedback, and service-level reporting.

## Features

The supplied project source is organized into modules for the following areas:

- User and employee-related operations
- Support ticket management
- Technician information and assignment
- Ticket priority and status handling
- Troubleshooting and resolution details
- IT asset management
- SLA-related information and reporting
- Ticket and employee-related reports
- Feedback and ratings

The exact options available depend on the menu and modules included in the project source.

## Technologies Used

- C
- MySQL
- MySQL C API
- MySQL Workbench
- File handling

## Concepts Demonstrated

- Modular C programming using header files
- Structures, arrays, and functions
- MySQL connectivity and SQL queries
- Reading and writing local data files
- Menu-driven program design
- Data management and reporting

## Database

The database setup script is provided as `helpdesk.mysql`.

- **Database:** `helpdesk`
- **Tables:** `users`, `technicians`, `tickets`, `ticket_history`, `troubleshooting`, `assets`, `sla`, and `feedback`

Run the SQL script in MySQL Workbench before starting the application.

## Project Structure

The project uses a main C source file and separate header modules for its functional areas. Keep the header files alongside `main.c` unless the include paths in the source are updated.

```text
IT-Help-Desk/
├── main.c
├── common.h
├── file.h
├── user.h
├── ticket.h
├── tech.h
├── assign.h
├── priority.h
├── trouble.h
├── asset.h
├── sla.h
├── reports.h
├── helpdesk.mysql
└── README.md
```

## Setup and Running

1. Install MySQL Server and a C compiler.
2. Install/configure the MySQL C development library so that `mysql.h` and the MySQL client library are available to the compiler.
3. Open MySQL Workbench and execute `helpdesk.mysql`.
4. Configure the connection settings in `main.c` for your local MySQL installation. Do not publish database passwords or credentials.
5. Compile `main.c` with the required MySQL include and library paths. Keep the required header files available to the compiler.
6. Run the compiled application.

## Important Notes

- The application expects the `helpdesk` database and its tables to be available.
- The project source includes local file-handling support as well as MySQL operations.
- Review any sample or local data files before publishing the repository. Do not commit credentials, private employee information, or other sensitive records.
