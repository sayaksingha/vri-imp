#!/bin/bash
source /opt/ivr/etc/scripts/ivr.env


PG_HOST=$(echo "$OBD_DB_NAME" | cut -d'@' -f1)
PG_DBNAME=$(echo "$OBD_DB_NAME" | cut -d'@' -f2)
PG_USER="$OBD_DB_USER"
PG_PASS="$OBD_DB_PASS" 
PG_TABLE="obd_schedule" 

VT_HOST=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f1)
VT_DBNAME=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f2)
VT_USER="$MIS_OBD_DB_USER"
VT_PASS="$MIS_OBD_DB_PASS"
VT_SCHEMA="$MIS_OBD_DB_Schema"
VT_TABLE="${VT_SCHEMA}.obd_schedule"


PG_TABLE_EXISTS=$(PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -tAc "SELECT to_regclass('$PG_TABLE');")

if [ -z "$PG_TABLE_EXISTS" ]; then
    echo "Error: PostgreSQL table '$PG_TABLE' does not exist. Exiting."
    exit 1
else
    echo "PostgreSQL table '$PG_TABLE' found."
fi


VT_TABLE_EXISTS=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -tAc "SELECT '1' FROM v_catalog.tables WHERE table_schema || '.' || table_name = '${VT_TABLE}';")

if [ -z "$VT_TABLE_EXISTS" ]; then
    echo "Error: Vertica table '$VT_TABLE' does not exist. Please create it first. Exiting."
    exit 1
else
    echo "Vertica table '$VT_TABLE' found."
fi



LAST_ID=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -At -c "
    SELECT COALESCE(MAX(schedule_id), 0) FROM ${VT_TABLE};
")





COLUMNS="schedule_id, camp_id, schedule_mode, start_time, end_time, dispatch_time, call_attempts, caller_id, dial_number, param_1, param_2, param_3, param_4, param_5, schedule_status, error_id, call_duration, setup_duration, dtmf_rcvd, device_status"

PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -c "\COPY (
    SELECT ${COLUMNS}
    FROM ${PG_TABLE}
     WHERE schedule_id > ${LAST_ID}
) TO STDOUT WITH CSV HEADER" | \

        /opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -c "COPY ${VT_TABLE} (${COLUMNS}) FROM STDIN DELIMITER ',' ENCLOSED BY '\"' SKIP 1"




if [ $? -eq 0 ]; then
    echo "Data migration completed successfully."
else
    exit 1
fi



