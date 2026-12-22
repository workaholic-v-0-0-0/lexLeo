/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_stream_owner_opaque_type_opaque.h
 * @ingroup lexleo_app_common_api
 * @brief Forward declaration of the stream owner type for `lexleo_app`.
 */

#ifndef LEXLEO_APP_STREAM_OWNER_OPAQUE_TYPE_OPAQUE_H
#define LEXLEO_APP_STREAM_OWNER_OPAQUE_TYPE_OPAQUE_H

/**
 * @ingroup lexleo_app_common_api
 * @brief Opaque container for the stream factory and stream creators.
 *
 * The application handle owns the container and its resources.
 * The structure definition is private to `lexleo_app`.
 */
typedef struct lexleo_app_stream_owner_opaque_t
lexleo_app_stream_owner_opaque_t;

#endif /* LEXLEO_APP_STREAM_OWNER_OPAQUE_TYPE_OPAQUE_H */
