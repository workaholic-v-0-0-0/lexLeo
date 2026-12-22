

#ifndef LEXLEO_APP_CR_PLATFORM_H
#define LEXLEO_APP_CR_PLATFORM_H

bool lexleo_app_platform_resolve_default_config_path(
	char *out,
	size_t out_size);

bool lexleo_app_platform_ensure_parent_dir_exists(
	const char *file_path,
	const osal_file_ops_t *file_ops);

#endif /* LEXLEO_APP_CR_PLATFORM_H */
