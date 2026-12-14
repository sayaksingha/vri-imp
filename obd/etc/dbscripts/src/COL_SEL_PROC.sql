--  @(#) $Id: COL_SEL_PROC.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
/*==============================================================*/
/* DBMS name:       MYSQL Version 5.5.8-log                     */
/*==============================================================*/

/*==============================================================*/
/* Procedure:           COL_SEL_PROC                            */
/*==============================================================*/
DELIMITER //
DROP PROCEDURE IF EXISTS COL_SEL_PROC;
//
CREATE PROCEDURE `COL_SEL_PROC`(IN  in_col           varchar(50),
                                    IN  in_index         numeric,
                                    IN  in_rp_id       numeric,
                                    OUT out_nxt_intrvl   numeric)
BEGIN
      DECLARE var_min   numeric DEFAULT 0;

      IF in_index < 5
      THEN
         SET in_index = in_index;
      ELSE
         SET in_index = 5;
      END IF;
      
      IF (in_col = 'NO_ANSWER_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
               SELECT NO_ANSWER_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE   RETRY_POLICY_ID = in_rp_id;
                
            WHEN 2
            THEN
               SELECT NO_ANSWER_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 3
            THEN
               SELECT NO_ANSWER_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 4
            THEN
               SELECT NO_ANSWER_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 5
            THEN
               SELECT NO_ANSWER_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
         END CASE;
      END IF;

      IF (in_col = 'NOT_REACH_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
               SELECT NOT_REACH_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 2
            THEN
               SELECT NOT_REACH_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 3
            THEN
               SELECT NOT_REACH_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 4
            THEN
               SELECT NOT_REACH_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 5
            THEN
               SELECT NOT_REACH_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
         END CASE;
      END IF;

      IF (in_col = 'SUBS_BUSY_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
               SELECT SUBS_BUSY_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 2
            THEN
               SELECT SUBS_BUSY_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 3
            THEN
               SELECT SUBS_BUSY_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 4
            THEN
               SELECT SUBS_BUSY_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 5
            THEN
               SELECT SUBS_BUSY_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
         END CASE;
      END IF;

      IF (in_col = 'SWITCH_OFF_AT')
      THEN
         CASE in_index
            WHEN 1
            THEN
               SELECT SWITCH_OFF_AT1
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 2
            THEN
               SELECT SWITCH_OFF_AT2
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 3
            THEN
               SELECT SWITCH_OFF_AT3
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 4
            THEN
               SELECT SWITCH_OFF_AT4
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
            WHEN 5
            THEN
               SELECT SWITCH_OFF_AT5
                 INTO out_nxt_intrvl
                 FROM OBD_RETRY_POLICY 
                WHERE RETRY_POLICY_ID = in_rp_id;
                      
                      
         END CASE;
      END IF;

   END;
//
