/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   attack.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msturma <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 11:17:55 by msturma           #+#    #+#             */
/*   Updated: 2026/11/15 16:35:46 by msturma          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "attack.h"
#include "client.h"
#include "game.h"
#include "notification.h"
#include "json_parser.h"

int	parse_attack_response(const char *response, int *attacker_hp,
		int *target_hp, int *damage)
{
	if (extract_int(response, "\"attacker_hp\"", attacker_hp) < 0)
		return (-1);
	if (extract_int(response, "\"target_hp\"", target_hp) < 0)
		return (-1);
	if (extract_int(response, "\"damage\"", damage) < 0)
		return (-1);
	return (0);
}

static int	death(t_game *game, char *buf)
{
	if (strstr(buf, "You died"))
	{
		client_send(game->manager->client, "STATUS\n");
		game->state = GAME_WAIT_RESPAWN;
		show_notification(game, "You died, respawning at Village Square.");
		return (1);
	}
	return (0);
}

void	handle_damage(t_game *game, int attacker_hp, int target_hp, int damage)
{
	char	notification[256];

	game->hp = attacker_hp;
	snprintf(notification, sizeof(notification),
		"Dealt %d damage. Enemy HP: %d", damage, target_hp);
	show_notification(game, notification);
}

void	attack_state(t_game *game, char *buf)
{
	int		attacker_hp;
	int		target_hp;
	int		damage;

	game->npc_response[0] = '\0';
	if (strstr(buf, "dead"))
	{
		show_notification(game, "Target is dead.");
		if (client_send(game->manager->client, "LOOK\n") < 0)
			return ;
		game->state = GAME_WAIT_LOOK;
		return ;
	}
	if (parse_attack_response(buf, &attacker_hp, &target_hp, &damage) < 0)
	{
		show_notification(game, "Failed to attack.");
		game->state = GAME_IDLE;
		return ;
	}
	handle_damage(game, attacker_hp, target_hp, damage);
	if (!death(game, buf))
		game->state = GAME_IDLE;
}
