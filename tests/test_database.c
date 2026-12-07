#include "database.h"
#include <glib.h>
#include <glib/gstdio.h>
#include <unistd.h>

static gchar *
fixture_open (sqlite3 **observer)
{
    gchar *path = NULL;
    int fd = g_file_open_tmp ("cuali-db-test-XXXXXX", &path, NULL);
    g_assert_cmpint (fd, >=, 0);
    close (fd);
    g_assert_true (db_init (path));
    g_assert_cmpint (sqlite3_open (path, observer), ==, SQLITE_OK);
    return path;
}

static void
fixture_close (sqlite3 *observer, gchar *path)
{
    sqlite3_close (observer);
    db_close ();
    g_unlink (path);
    g_free (path);
}

static void
exec_sql (sqlite3 *conn, const char *sql)
{
    char *error = NULL;
    int rc = sqlite3_exec (conn, sql, NULL, NULL, &error);
    if (rc != SQLITE_OK)
        g_error ("SQLite setup failed: %s", error);
    sqlite3_free (error);
}

static int
count_rows (sqlite3 *conn, const char *table)
{
    gchar *sql = g_strdup_printf ("SELECT COUNT(*) FROM %s;", table);
    sqlite3_stmt *stmt = NULL;
    g_assert_cmpint (sqlite3_prepare_v2 (conn, sql, -1, &stmt, NULL), ==, SQLITE_OK);
    g_assert_cmpint (sqlite3_step (stmt), ==, SQLITE_ROW);
    int count = sqlite3_column_int (stmt, 0);
    sqlite3_finalize (stmt);
    g_free (sql);
    return count;
}

static void
seed_project (sqlite3 *conn)
{
    exec_sql (conn, "INSERT INTO projects(id,name) VALUES (1,'demo');"
                    "INSERT INTO documents(id,project_id,name,contents) VALUES (1,1,'interview','abc');"
                    "INSERT INTO tags(id,project_id,path) VALUES (1,1,'tema/a');"
                    "INSERT INTO highlights(id,document_id,start_offset,end_offset,snippet) VALUES (1,1,0,2,'ab');"
                    "INSERT INTO highlight_tags(highlight_id,tag_id) VALUES (1,1);");
}

static void
test_clear_rolls_back_and_removes_orphans (void)
{
    sqlite3 *conn;
    gchar *path = fixture_open (&conn);
    seed_project (conn);
    /* This link represents an old Taguette database with a deleted code. */
    exec_sql (conn, "INSERT INTO highlight_tags(highlight_id,tag_id) VALUES (1,999);"
                    "CREATE TRIGGER stop_tags BEFORE DELETE ON tags BEGIN SELECT RAISE(ABORT,'test'); END;");
    g_assert_false (db_project_clear_tags (1));
    g_assert_cmpint (count_rows (conn, "highlights"), ==, 1);
    g_assert_cmpint (count_rows (conn, "highlight_tags"), ==, 2);
    g_assert_cmpint (count_rows (conn, "tags"), ==, 1);

    exec_sql (conn, "DROP TRIGGER stop_tags;");
    g_assert_true (db_project_clear_tags (1));
    g_assert_cmpint (count_rows (conn, "documents"), ==, 1);
    g_assert_cmpint (count_rows (conn, "highlights"), ==, 0);
    g_assert_cmpint (count_rows (conn, "highlight_tags"), ==, 0);
    g_assert_cmpint (count_rows (conn, "tags"), ==, 0);
    fixture_close (conn, path);
}

static void
test_shift_rolls_back (void)
{
    sqlite3 *conn;
    gchar *path = fixture_open (&conn);
    seed_project (conn);
    exec_sql (conn, "UPDATE highlights SET end_offset=10 WHERE id=1;"
                    "INSERT INTO highlights(id,document_id,start_offset,end_offset,snippet) "
                    "VALUES (2,1,20,25,'later');"
                    "CREATE TRIGGER stop_contained BEFORE UPDATE ON highlights "
                    "WHEN OLD.start_offset < 5 BEGIN SELECT RAISE(ABORT,'test'); END;");
    g_assert_false (db_highlights_shift_offsets (1, 5, 1));
    sqlite3_stmt *stmt = NULL;
    g_assert_cmpint (sqlite3_prepare_v2 (conn, "SELECT start_offset,end_offset FROM highlights WHERE id=2", -1, &stmt, NULL), ==, SQLITE_OK);
    g_assert_cmpint (sqlite3_step (stmt), ==, SQLITE_ROW);
    g_assert_cmpint (sqlite3_column_int (stmt, 0), ==, 20);
    g_assert_cmpint (sqlite3_column_int (stmt, 1), ==, 25);
    sqlite3_finalize (stmt);
    fixture_close (conn, path);
}

static void
assert_highlight_bounds (sqlite3 *conn, int id, int start, int end)
{
    sqlite3_stmt *stmt = NULL;
    g_assert_cmpint (sqlite3_prepare_v2 (conn,
        "SELECT start_offset,end_offset FROM highlights WHERE id=?", -1, &stmt, NULL), ==, SQLITE_OK);
    sqlite3_bind_int (stmt, 1, id);
    g_assert_cmpint (sqlite3_step (stmt), ==, SQLITE_ROW);
    g_assert_cmpint (sqlite3_column_int (stmt, 0), ==, start);
    g_assert_cmpint (sqlite3_column_int (stmt, 1), ==, end);
    sqlite3_finalize (stmt);
}

static void
test_delete_range_preserves_bounds (void)
{
    sqlite3 *conn;
    gchar *path = fixture_open (&conn);
    seed_project (conn);
    exec_sql (conn, "UPDATE highlights SET end_offset=3 WHERE id=1;"
                    "INSERT INTO highlights(id,document_id,start_offset,end_offset,snippet) VALUES "
                    "(2,1,0,12,'spans'),(3,1,6,12,'starts inside'),"
                    "(4,1,6,8,'removed'),(5,1,12,15,'after');");
    g_assert_true (db_highlights_shift_offsets (1, 5, -5));
    assert_highlight_bounds (conn, 1, 0, 3);
    assert_highlight_bounds (conn, 2, 0, 7);
    assert_highlight_bounds (conn, 3, 5, 7);
    assert_highlight_bounds (conn, 4, 5, 5);
    assert_highlight_bounds (conn, 5, 7, 10);
    fixture_close (conn, path);
}

static void
test_merge_rejects_other_project (void)
{
    sqlite3 *conn;
    gchar *path = fixture_open (&conn);
    seed_project (conn);
    exec_sql (conn, "INSERT INTO projects(id,name) VALUES (2,'other');"
                    "INSERT INTO tags(id,project_id,path) VALUES (2,2,'tema/b');");
    g_assert_false (db_tag_merge (1, 2));
    g_assert_cmpint (count_rows (conn, "tags"), ==, 2);
    g_assert_cmpint (count_rows (conn, "highlight_tags"), ==, 1);
    fixture_close (conn, path);
}

static void
test_reject_unrelated_database (void)
{
    gchar *path = NULL;
    int fd = g_file_open_tmp ("cuali-other-test-XXXXXX", &path, NULL);
    g_assert_cmpint (fd, >=, 0);
    close (fd);
    sqlite3 *conn = NULL;
    g_assert_cmpint (sqlite3_open (path, &conn), ==, SQLITE_OK);
    exec_sql (conn, "CREATE TABLE unrelated (id INTEGER);");
    sqlite3_close (conn);
    g_assert_false (db_init (path));
    g_assert_false (db_is_open ());
    g_assert_cmpint (sqlite3_open (path, &conn), ==, SQLITE_OK);
    g_assert_cmpint (count_rows (conn, "sqlite_master"), ==, 1);
    sqlite3_close (conn);
    g_unlink (path);
    g_free (path);
}

static void
test_failed_switch_keeps_current_project (void)
{
    sqlite3 *current;
    gchar *current_path = fixture_open (&current);
    seed_project (current);
    gchar *other_path = NULL;
    int fd = g_file_open_tmp ("cuali-other-test-XXXXXX", &other_path, NULL);
    g_assert_cmpint (fd, >=, 0);
    close (fd);
    sqlite3 *other = NULL;
    g_assert_cmpint (sqlite3_open (other_path, &other), ==, SQLITE_OK);
    exec_sql (other, "CREATE TABLE unrelated (id INTEGER);");
    sqlite3_close (other);

    g_assert_false (db_init (other_path));
    g_assert_true (db_is_open ());
    g_assert_cmpstr (db_get_path (), ==, current_path);
    g_assert_cmpint (count_rows (current, "projects"), ==, 1);
    g_unlink (other_path);
    g_free (other_path);
    fixture_close (current, current_path);
}

static void
test_new_orphan_link_rejected (void)
{
    sqlite3 *conn;
    gchar *path = fixture_open (&conn);
    seed_project (conn);
    g_assert_false (db_highlight_link_tag (1, 999));
    g_assert_cmpint (count_rows (conn, "highlight_tags"), ==, 1);
    fixture_close (conn, path);
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/database/clear-atomic-orphans", test_clear_rolls_back_and_removes_orphans);
    g_test_add_func ("/database/shift-atomic", test_shift_rolls_back);
    g_test_add_func ("/database/delete-range-bounds", test_delete_range_preserves_bounds);
    g_test_add_func ("/database/merge-project-boundary", test_merge_rejects_other_project);
    g_test_add_func ("/database/reject-unrelated", test_reject_unrelated_database);
    g_test_add_func ("/database/failed-switch-keeps-project", test_failed_switch_keeps_current_project);
    g_test_add_func ("/database/reject-new-orphan", test_new_orphan_link_rejected);
    return g_test_run ();
}
