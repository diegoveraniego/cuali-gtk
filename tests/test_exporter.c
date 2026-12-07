#include "database.h"
#include "exporter.h"
#include <glib.h>
#include <glib/gstdio.h>
#include <string.h>

static void
exec_sql (sqlite3 *conn, const char *sql)
{
    char *error = NULL;
    int status = sqlite3_exec (conn, sql, NULL, NULL, &error);
    g_assert_cmpint (status, ==, SQLITE_OK);
    sqlite3_free (error);
}

static void
test_exports_preserve_research_text (void)
{
    char *dir = g_dir_make_tmp ("cuali-export-test-XXXXXX", NULL);
    g_assert_nonnull (dir);
    char *db_path = g_build_filename (dir, "project.sqlite3", NULL);
    char *quotes_path = g_build_filename (dir, "quotes.csv", NULL);
    char *codes_path = g_build_filename (dir, "codes.csv", NULL);
    char *themes_path = g_build_filename (dir, "themes.html", NULL);

    g_assert_true (db_init (db_path));
    sqlite3 *conn = NULL;
    g_assert_cmpint (sqlite3_open (db_path, &conn), ==, SQLITE_OK);
    exec_sql (conn,
        "INSERT INTO projects(id,name) VALUES (1,'synthetic');"
        "INSERT INTO documents(id,project_id,name,contents) VALUES (1,1,'interview','text');"
        "INSERT INTO tags(id,project_id,path,description,color) VALUES "
        "(1,1,'tema/a<script>','nota <b> & más','#3584e4'),"
        "(2,1,'tema/b','otra nota','#3584e4'),"
        "(3,1,'solitario','sin subtema','#3584e4');"
        "INSERT INTO highlights(id,document_id,start_offset,end_offset,snippet) VALUES "
        "(1,1,0,4,'texto <literal> & otro'),"
        "(2,1,0,4,'otra cita');"
        "INSERT INTO highlight_tags(highlight_id,tag_id) VALUES (1,1),(1,2),(2,3);");

    g_assert_true (export_highlights_csv (1, quotes_path));
    g_assert_true (export_codebook_csv (1, codes_path));
    g_assert_true (export_thematic_table_html (1, themes_path));

    sqlite3_stmt *frequencies = db_get_theme_unique_frequencies (1);
    g_assert_nonnull (frequencies);
    int theme_count = 0;
    while (sqlite3_step (frequencies) == SQLITE_ROW) {
        const char *theme = (const char *)sqlite3_column_text (frequencies, 0);
        g_assert_true (g_strcmp0 (theme, "tema") == 0 ||
                       g_strcmp0 (theme, "solitario") == 0);
        g_assert_cmpint (sqlite3_column_int (frequencies, 1), ==, 1);
        theme_count++;
    }
    g_assert_cmpint (theme_count, ==, 2);
    sqlite3_finalize (frequencies);

    char *quotes = NULL, *codes = NULL, *themes = NULL;
    g_assert_true (g_file_get_contents (quotes_path, &quotes, NULL, NULL));
    g_assert_true (g_file_get_contents (codes_path, &codes, NULL, NULL));
    g_assert_true (g_file_get_contents (themes_path, &themes, NULL, NULL));

    g_assert_nonnull (strstr (quotes, "texto <literal> & otro"));
    g_assert_nonnull (strstr (codes, "nota <b> & más"));
    g_assert_nonnull (strstr (themes, "<!DOCTYPE html>"));
    g_assert_nonnull (strstr (themes, "a&lt;script&gt;"));
    g_assert_nonnull (strstr (themes, "nota &lt;b&gt; &amp; más"));
    g_assert_nonnull (strstr (themes, ">tema</td>"));
    g_assert_nonnull (strstr (themes, ">solitario</td>"));
    g_assert_nonnull (strstr (themes, "center;\">1</td>"));
    g_assert_null (strstr (themes, "<script>"));

    g_free (quotes);
    g_free (codes);
    g_free (themes);
    sqlite3_close (conn);
    db_close ();
    g_unlink (quotes_path);
    g_unlink (codes_path);
    g_unlink (themes_path);
    g_unlink (db_path);
    g_rmdir (dir);
    g_free (quotes_path);
    g_free (codes_path);
    g_free (themes_path);
    g_free (db_path);
    g_free (dir);
}

int
main (int argc, char **argv)
{
    g_test_init (&argc, &argv, NULL);
    g_test_add_func ("/export/preserves-research-text", test_exports_preserve_research_text);
    return g_test_run ();
}
