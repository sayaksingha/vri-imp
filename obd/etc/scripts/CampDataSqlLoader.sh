#!/bin/bash
source /opt/ivr/etc/scripts/ivr.env

# PostgreSQL connection details
PG_HOST=$(echo "$OBD_DB_NAME" | cut -d'@' -f1)
PG_DBNAME=$(echo "$OBD_DB_NAME" | cut -d'@' -f2)
PG_USER="$OBD_DB_USER"
PG_PASS="$OBD_DB_PASS"
PG_TABLE="obd_campaign_mast"

# Vertica connection details (FIXED to use MIS_OBD_* variables)
VT_HOST=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f1)
VT_DBNAME=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f2)
VT_USER="$MIS_OBD_DB_USER"
VT_PASS="$MIS_OBD_DB_PASS"
VT_SCHEMA="$MIS_OBD_DB_Schema"
VT_TABLE="${VT_SCHEMA}.obd_campaign_mast"

# Check PostgreSQL table
PG_TABLE_EXISTS=$(PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -tAc "SELECT to_regclass('$PG_TABLE');")
if [ -z "$PG_TABLE_EXISTS" ]; then
    echo "PostgreSQL table '$PG_TABLE' not found!"
    exit 1
else
    echo "PostgreSQL table '$PG_TABLE' found."
fi

# Check Vertica table
VT_TABLE_EXISTS=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -tAc "SELECT '1' FROM v_catalog.tables WHERE table_schema || '.' || table_name = '${VT_TABLE}';")
if [ -z "$VT_TABLE_EXISTS" ]; then
    echo "Vertica table '$VT_TABLE' not found!"
    exit 1
else
    echo "Vertica table '$VT_TABLE' found."
fi

# Get last ID from Vertica
LAST_ID=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -At -c "SELECT COALESCE(MAX(camp_id), 0) FROM ${VT_TABLE};")
echo "Last camp_id in Vertica: $LAST_ID"

COLUMNS="client_id, camp_id, camp_name, camp_description, creation_date, last_update_date, camp_status, camp_type, camp_appl_id, caller_id, gmt_time_zone_flag, start_time, control_time, end_time, launch_time, rec_flag, rec_file_format, retry_policy_id, camp_quota, call_limit, used_quota, list_id, list_rec_count, dialled_count, first_attempt_count, success_count, failure_count, calls_in_progress, sequence, alert_events, alert_flag, disp_active"

# Count rows with status = 5
ROW_COUNT=$(PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -tAc "SELECT COUNT(*) FROM ${PG_TABLE} WHERE camp_id > ${LAST_ID} AND camp_status = 5;")
echo "Rows to copy from PostgreSQL (camp_status=5): $ROW_COUNT"

# Copy data where camp_status = 5
PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -c "\COPY (
    SELECT ${COLUMNS}
    FROM ${PG_TABLE}
    WHERE camp_id > ${LAST_ID}
      AND camp_status = 5
) TO STDOUT WITH CSV HEADER" | \
/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -c "COPY ${VT_TABLE} (${COLUMNS}) FROM STDIN DELIMITER ',' ENCLOSED BY '\"' SKIP 1"

if [ $? -eq 0 ]; then
    VT_COUNT=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -At -c "SELECT COUNT(*) FROM ${VT_TABLE};")
    echo "Vertica total rows after insert: $VT_COUNT"
else
    echo "Data copy failed!"
    exit 1
fi

