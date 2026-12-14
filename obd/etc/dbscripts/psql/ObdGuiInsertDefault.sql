-- Insert into GUI_MODULE_MAST with conflict handling (assuming MODULE_ID is PRIMARY KEY or has UNIQUE constraint)
INSERT INTO gui_module_mast(module_id, module_name, flag)
VALUES (3, 'OBD', '')
ON CONFLICT (module_id) DO NOTHING;

-- Insert into GUI_SUBMODULE_MAST
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (100, 3, 'OBD_System Param', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (101, 3, 'OBD_Timezone', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (102, 3, 'OBD_Holiday List', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (103, 3, 'OBD_Alert Events', NULL, 1);
--INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (104, 3, 'OBD_Blacklist', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (105, 3, 'OBD_Client-Config', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (106, 3, 'OBD_Client-Blacklist', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (107, 3, 'OBD_Alert Mgmt - SMS', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (108, 3, 'OBD_Alert Mgmt - Email', NULL, 1);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (109, 3, 'OBD_Active Report', NULL, 0);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (110, 3, 'OBD_Completed Report', NULL, 0);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag, permission_display) VALUES (111, 3, 'OBD_File Report', NULL, 0);

-- Insert into GUI_USER_PERMISSIONS_DET
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 100, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 101, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 102, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 103, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 104, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 105, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 106, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 107, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 108, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 109, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 110, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission) VALUES (1, 111, 1);

-- Insert into PROCEDURE_EXC_TIME
INSERT INTO procedure_exc_time(proc_name, from_date)
VALUES ('MIS_OBD_COMPLETE_CUMULATIVE_PROC', CURRENT_TIMESTAMP);

