# IT-140 Project Two
# Devin Moon

def game_instructions():  #Shows the player the story and objectives of the game.
    print("Welcome to 'The Seekers Truth'. I am Pip, your personal assistant AI drone.")
    print('The Ashen King wants to detonate the reactor core of vault DA-0708.')
    print('Find the 6 items, defeat the King, and escape the vault, or die.')
    print('Move commands: go North, go South, go East, go West, q to exit')
    print("Add to Inventory: get 'item name'\n")
    return

def show_status(current_room, player_inventory, vault_rooms):  #Displays the player's current status
    print(f'\nYou are in the {current_room}')
    print(f'Current Inventory: {player_inventory}')

    room_info = vault_rooms[current_room]
    if 'Item' in room_info:
        print(f'Item in this room: {room_info["Item"]}')
    else:
        print('No items here')

    moves = [key for key in room_info.keys() if key not in ('Item',)]
    print(f'Available moves: {', '.join(moves)}\n')


#function to get inputs from user and move them to new room
def get_new_state(current_room, vault_rooms, player_inventory):
    action = input('What will you do, Seeker?').strip().capitalize()

    # exit command
    if action == 'q':
        print('Thank you for playing')
        quit()

    # getting an item
    elif action.startswith('Get '):
        item_name = action[4:]
        room_info = vault_rooms[current_room]
        if 'Item' in room_info and room_info['Item'].lower() == item_name.lower():
            if item_name not in player_inventory:
                player_inventory.append(item_name)
                print(f'{item_name} added to inventory!')
                del vault_rooms[current_room]['Item']
            else:
                print('You already have that item, Vallus.')
        else:
            print('No such item here. Should I scan your head for abnormalities?')

    # moving between rooms
    elif action.startswith('Go '):
        direction = action[3:].capitalize()
        if direction in vault_rooms[current_room]:
            current_room = vault_rooms[current_room][direction]
            print(f'You move {direction} to the {current_room}')
        else:
            print('You can\'t go that way!')

    else:
        print('Invalid command. Try again.')

    return current_room, player_inventory


# noinspection PyTypeChecker
def main():  #Main gameplay loop
    vault_rooms = {
        'Atrium' : {'North': 'Library Wing', 'South': 'Restricted Sector', 'East': 'Laboratories', 'West': 'Records Wing', 'Item': None},
        'Library Wing' : {'South': 'Atrium', 'East': 'Logistics Sector', 'Item': 'Beta Clearance Card'},
        'Logistics Sector' : {'West': 'Library Wing', 'Item': 'Heavy Rifle'},
        'Records Wing' : {'East': 'Atrium', 'Item': 'Grapple Gun'},
        'Laboratories' : {'North': 'Waste Management', 'West': 'Atrium', 'Item': 'Alpha Clearance Card'},
        'Waste Management' : {'South': 'Laboratories', 'Item': 'Medical Injector'},
        'Restricted Sector' : {'North': 'Atrium', 'East': 'Reactor Core', 'Item': 'Polycarbide Blades'},
        'Reactor Core' : {'West': 'Restricted Sector', 'Item': 'The Ashen King'}  # villain
    }

    #start the player in the Atrium
    current_room = 'Atrium'
    player_inventory = []

    #show the player the game instructions
    game_instructions()

    while True:
        show_status(current_room, player_inventory, vault_rooms)

        # check win/loss conditions here
        if current_room == 'Reactor Core':
            if len(player_inventory) >= 5:
                print('You have defeated the Ashen King! Victory is ours!')
                print('We have learned that the Gods were really men with machines inside them.')
                print('Your victory is in the hope you now bring to your people.')
            else:
                print('You face the Ashen King unprepared! The God of War has smote you!')
            break

        current_room, player_inventory = get_new_state(current_room, vault_rooms, player_inventory)

if __name__ == '__main__':
    main()