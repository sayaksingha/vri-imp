

#!/bin/bash
source /opt/ivr/etc/scripts/ivr.env


PG_HOST=$(echo "$OBD_DB_NAME" | cut -d'@' -f1)
PG_DBNAME=$(echo "$OBD_DB_NAME" | cut -d'@' -f2)
PG_USER="$OBD_DB_USER"
PG_PASS="$OBD_DB_PASS" 
PG_TABLE="obd_client_mast" 

VT_HOST=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f1)
VT_DBNAME=$(echo "$MIS_OBD_DB_NAME" | cut -d'@' -f2)
VT_USER="$MIS_OBD_DB_USER"
VT_PASS="$MIS_OBD_DB_PASS"
VT_SCHEMA="$MIS_OBD_DB_Schema"
VT_TABLE="${VT_SCHEMA}.obd_client_mast"



PG_TABLE_EXISTS=$(PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -tAc "SELECT to_regclass('$PG_TABLE');")

if [ -z "$PG_TABLE_EXISTS" ]; then
    exit 1
else
    echo "PostgreSQL table '$PG_TABLE' found."
fi


VT_TABLE_EXISTS=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -tAc "SELECT '1' FROM v_catalog.tables WHERE table_schema || '.' || table_name = '${VT_TABLE}';")

if [ -z "$VT_TABLE_EXISTS" ]; then
#    echo "Error: Vertica table '$VT_TABLE' does not exist. Please create it first. Exiting."
    exit 1
else
   echo "Vertica table '$VT_TABLE' found."
fi


LAST_ID=$(/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -At -c "
    SELECT COALESCE(MAX(client_id), 0) FROM ${VT_TABLE};
")





COLUMNS="client_id, client_name, email_id, phone_num, quota_type, call_limit, allocated_quota, available_quota, add_to_current_quota, quota_reset_interval, creation_date, activation_date, expiry_date, renewal_flag, time_zone_flag, gmt_time_zone_flag, holiday_flag, retry_policy_flag, client_status, inactive_reason, priority, password, alert_events, alert_mode, alert_flag, limit_control, threshold_percentage, in_progress"

PGPASSWORD="$PG_PASS" psql -h "$PG_HOST" -d "$PG_DBNAME" -U "$PG_USER" -c "\COPY (
    SELECT ${COLUMNS}
    FROM ${PG_TABLE}
     WHERE client_id > ${LAST_ID}
) TO STDOUT WITH CSV HEADER" | \

	/opt/vertica/bin/vsql -h "$VT_HOST" -d "$VT_DBNAME" -U "$VT_USER" -w "$VT_PASS" -c "COPY ${VT_TABLE} (${COLUMNS}) FROM STDIN DELIMITER ',' ENCLOSED BY '\"' SKIP 1"




if [ $? -eq 0 ]; then
    echo "Data migration completed successfully."
else
    echo "Error: Data migration failed."
    exit 1
fi

echo "--- Data Migration Finished ---"
