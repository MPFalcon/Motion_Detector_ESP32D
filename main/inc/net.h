/**
 * @file net.h
 * @brief Network utilities and definitions.
 */
#ifndef NET_H
#    define NET_H

#    include "common.h"

/**
 * @brief Enumeration for notification types.
 *
 * This enumeration defines the types of notifications that can be sent
 * over the network. Each type corresponds to a specific event or state.
 */
typedef enum notification_type
{
    MOTION_DETECTED = (uint8_t)0x01,
    NO_MOTION       = (uint8_t)0x02,
} noti_t;

/**
 * @brief Initialize the network interface.
 *
 * This function initializes the network interface, specifically setting up the
 * Wi-Fi in station mode. It configures the necessary parameters and prepares
 * the device for network communication.
 *
 * @return An integer status code indicating success or failure of the
 * initialization.
 */
int net_init(void);

/**
 * @brief Send a notification over the network.
 *
 * This function sends a notification message to a predefined destination.
 *
 * @param message A pointer to the message to be sent.
 * @param message_len The length of the message.
 * @return An integer status code indicating success or failure of the
 * operation.
 */
int send_notification(noti_t notification_type, size_t message_len);

#endif

// EOF
