/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Duncan Hare Copyright 2017
 */

/**
 * wget_start() - begin wget
 */
void wget_start(void);

enum wget_state {
	WGET_CLOSED,
	WGET_CONNECTING,
	WGET_CONNECTED,
	WGET_TRANSFERRING,
	WGET_TRANSFERRED
};

#define DEBUG_WGET		0	/* Set to 1 for debug messages */
/*
 * AID: 30 -> 2. This is a netbooted appliance, not an interactive session: a
 * failed fetch should reset and retry the whole boot quickly rather than nurse
 * one attempt for minutes.
 *
 * wget_timeout_handler() re-arms at wget_timeout + WGET_TIMEOUT * count, so the
 * upstream 30 costs 2+4+6+...+62s ~= 992s (16.5 min) before wget returns and the
 * caller can act. With 2 it is 2+4+6 = 12s.
 *
 * Note this is a budget of stall events across the WHOLE transfer, not just at
 * the start: wget_handler() re-arms the timeout on every received packet but
 * wget_timeout_count is only reset once per transfer, so two stalls anywhere
 * will abort it. That deliberately trades a possibly higher failure rate for
 * much cheaper failures, because openwrt-radio's boot.scr verifies the image
 * with crc32 and resets on any failure, so a retry costs one boot cycle.
 *
 * WGET_TIMEOUT is left at the upstream 2000ms: it is also the stall-detect
 * window, and 2s of silence on a gigabit link is already a real stall, so
 * shortening it would add sensitivity without buying much.
 */
#define WGET_RETRY_COUNT	2
#define WGET_TIMEOUT		2000UL
