# Complaint Management System (CMS)

A console-based Complaint Management System written in C. The project is organized into separate modules for users, staff, managers, and administrators. CSV files are used for data storage.

## Requirements

- GCC compiler
- A terminal / command prompt

## Compile

Run this command from the project folder:

```bash
gcc main.c admin.c admin_complaint.c admin_department.c manager.c manager_complaint.c staff.c staff_complaint.c user.c user_complaint.c user_complaint_manage.c -o CMS
```

## Run

**Windows PowerShell:**

```powershell
.\CMS.exe
```

**Linux / macOS:**

```bash
./CMS
```

Keep `users.csv`, `complaints.csv`, and `notices.csv` in the same working directory as the program. The program reads and writes these files while running.

## Notes before publishing

- The CSV files in this repository contain only their column headers; no personal/test account records are included.
- Do not commit real user data or compiled `.exe` files.
- Review `main.c` and replace any demo or hardcoded administrator credentials before making the repository public.
- The authentication and password-hashing logic is a student-project implementation and should not be used as-is for a production service.
