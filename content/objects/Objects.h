#pragma once

// The object library: ready-made Objects, each built by a function in content/objects/<name>/<name>.cpp from its
// shape (shapes/<name>.slang beside it) and its materials, which the function adds to the scene. Textures are in the
// object's textures/ folder. Build an Object once and place it many times with At; a builder called again adds its
// materials again. Each is built around its own origin, as its comment says.
//
// A shape file anywhere can import an object's shape file by name, for its parts (import fluted_column;).

#include "core/MaterialBuilders.h"
#include "core/Paths.h"
#include "core/Scene.h"

#include <string>
#include <vector>

namespace Objects {

// The shape in content/objects/<name>/shapes/<name>.slang, for the builders: the .seal file beside it when there is
// one (Shape::Load), with values for its defconsts.
inline Shape LoadShape(const std::string& name, const ShapeConstants& constants = {}) {
    return Shape::Load(ContentPath("content/objects/" + name + "/shapes/" + name + ".slang"), constants);
}

// How bright the bulbs of the lamps glow: warm by default.
constexpr float3 kWarmBulb = {4.0f, 3.4f, 2.4f};
constexpr float3 kCoolBulb = {1.2f, 2.08f, 4.16f};

// A red rounded box with a stone ball of the given radius melted into its top by blend, its origin on the floor.
Object Blob(Scene& scene, float radius = 0.6f, float blend = 0.2f);

// A green slime 3.8 m across the arms and 2 m tall: a bell-shaped body on stubby legs, arms curling out to its sides
// (X), and two oval eyes on +Z that glow eyes (color times intensity), glance about and blink. It wobbles as the Param
// time (seconds) runs: set params["time"] each frame. Dynamic. Origin on the floor under its middle.
Object Slime(Scene& scene, float3 color = {0.25f, 0.75f, 0.12f}, float3 eyes = {2.0f, 3.0f, 1.6f});

// Five slimes hanging around close together, 1 m to 0.4 m tall, in a group about 3.2 m across and 2 m deep, each on
// its own clock; a part per slime. The slime's materials and Param time. Dynamic. Origin on the floor under the largest.
Object Slime5(Scene& scene, float3 color = {0.25f, 0.75f, 0.12f}, float3 eyes = {2.0f, 3.0f, 1.6f});

// Twenty-five slimes milling about on a jittered 5 x 5 grid, 0.36 m to 0.82 m tall, in a crowd about 5.5 m across and
// 5 m deep, each on its own clock; a part per slime. The slime's materials and Param time. Dynamic. Origin on the floor
// at the crowd's middle.
Object Slime25(Scene& scene, float3 color = {0.25f, 0.75f, 0.12f}, float3 eyes = {2.0f, 3.0f, 1.6f});

// A hundred and twenty-five slimes milling about on a jittered 12 x 11 grid, 0.24 m to 0.66 m tall, in a crowd about
// 10 m across and 9 m deep, each on its own clock; a part per slime. The slime's materials and Param time. Dynamic.
// Origin on the floor at the crowd's middle.
Object Slime125(Scene& scene, float3 color = {0.25f, 0.75f, 0.12f}, float3 eyes = {2.0f, 3.0f, 1.6f});

// A small table, 1.2 x 0.7 m: a red top on dark metal legs. Origin on the floor under its middle.
Object Table(Scene& scene);

// A 1.6 x 1.0 m wooden dining table, top surface at 0.78 m. Origin on the floor under its center.
Object DiningTable(Scene& scene);

// A wooden dining chair, seat at 0.49 m. Origin on the floor under the seat; the backrest is on +Z.
Object Chair(Scene& scene);

// The Celestial Sanctuary: a clockwork observatory about 97 m tall and 90 m across, standing on the floor at its center.
Object CelestialSanctuary(Scene& scene);

// A board of the shape library's newer primitives, profiles, operations and modifiers, each on a plinth of its own:
// rows along X about 6 m long, 1.2 m apart in Z, standing on the floor at their center.
Object Specimens(Scene& scene);

// A ceramic coffee mug 9 cm across and 10 cm tall, coffee in it, its handle on +X, standing on the floor.
Object Mug(Scene& scene);

// A porcelain dinner plate 26 cm across with a blue band round its rim, lying on the floor.
Object Plate(Scene& scene);

// A steel stock pot 24 cm across and 19 cm tall with its lid on, a loop handle on each side along X,
// standing on the floor.
Object CookingPot(Scene& scene);

// A cast-iron frying pan 28 cm across, its wooden handle along +X (52 cm long in all), resting on the floor.
Object FryingPan(Scene& scene);

// A red enamel kettle 21 cm across and 20 cm tall, its spout on +X, standing on the floor.
Object Kettle(Scene& scene);

// A green glass wine bottle 31 cm tall with a paper label and a cork, standing on the floor.
Object WineBottle(Scene& scene);

// A clear wine glass 20 cm tall, standing on the floor.
Object WineGlass(Scene& scene);

// A wooden cutting board 40 x 25 x 2 cm, long along X, a juice groove round its top and a hole at +X, lying on
// the floor.
Object CuttingBoard(Scene& scene);

// A knife, a fork and a spoon lying on the floor side by side along Z, 5 cm apart, each about 20 cm long
// along X, handles toward -X.
Object Cutlery(Scene& scene);

// A carrot 20 cm long with its leafy top, lying on the floor along X, its tip toward -X.
Object Carrot(Scene& scene);

// A ribbed orange pumpkin 30 cm across and 25 cm tall to the top of its twisted stem, standing on the floor.
Object Pumpkin(Scene& scene);

// A ripe tomato 9 cm across with its green calyx, standing on the floor.
Object Tomato(Scene& scene);

// A glossy eggplant 19 cm tall and 9 cm across, standing on the floor.
Object Eggplant(Scene& scene);

// A brown onion 10 cm across and 14 cm tall to its dry neck, standing on the floor on its roots.
Object OnionBulb(Scene& scene);

// A fly agaric 11 cm tall: a white stem under a red cap with white spots, standing on the floor.
Object Mushroom(Scene& scene);

// A lumpy potato 10 cm long along X, lying on the floor.
Object Potato(Scene& scene);

// A pear 8 cm across and 14 cm tall to its stem, with a leaf, standing on the floor.
Object Pear(Scene& scene);

// A red apple 8.4 cm across and 10 cm tall to its stem, with a leaf, standing on the floor.
Object Apple(Scene& scene);

// A ripe banana 21 cm long lying on the floor, curving in the floor's plane, its stem toward +X.
Object Banana(Scene& scene);

// A claw hammer 33 cm long lying on its side on the floor, its handle along Z and its head across X at +Z.
Object Hammer(Scene& scene);

// A flat screwdriver 23 cm long with a fluted red handle, lying on the floor along X, its tip toward +X.
Object Screwdriver(Scene& scene);

// A combination wrench 21 cm long lying flat on the floor along X: an open jaw at +X, a ring at -X.
Object Wrench(Scene& scene);

// A hand saw 52 cm long lying flat on the floor, its blade along X toward +X and its teeth toward -Z.
Object HandSaw(Scene& scene);

// A felling axe 75 cm long lying on its side on the floor: its handle along X, its head at +X, its blade
// toward -Z.
Object Axe(Scene& scene);

// A garden spade 1.1 m long lying on the floor along X, its D-grip at -X and its blade at +X.
Object Shovel(Scene& scene);

// A galvanized bucket 26 cm across and 25 cm tall, its bail and wooden grip up to 39 cm, standing on the floor.
Object Bucket(Scene& scene);

// A green watering can 18 cm across and 28 cm tall to its handle, its spout reaching out along +X, standing
// on the floor.
Object WateringCan(Scene& scene);

// A red steel toolbox 45 cm long along X, 20 cm deep and 22 cm tall to its handle, standing on the floor.
Object Toolbox(Scene& scene);

// A flat paintbrush 23 cm long lying on the floor along X, its bristles toward +X, their tips blue with paint.
Object Paintbrush(Scene& scene);

// A three-legged wooden stool 47 cm tall with a round seat 34 cm across, standing on the floor.
Object Stool(Scene& scene);

// A wooden bench 1.4 m long along X, 35 cm deep and 45 cm tall, standing on the floor.
Object Bench(Scene& scene);

// A writing desk 1.2 m wide along X, 60 cm deep and 76 cm tall, drawers on the left, its front toward +Z,
// standing on the floor.
Object Desk(Scene& scene);

// A made single bed 1 m wide and 2 m long along Z, its headboard at -Z, standing on the floor.
Object Bed(Scene& scene);

// A three-seat sofa 2.2 m wide along X, 90 cm deep and 85 cm tall, facing +Z, standing on the floor.
Object Sofa(Scene& scene);

// A two-door wardrobe 1 m wide along X, 60 cm deep and 2.06 m tall, its doors toward +Z, standing on the floor.
Object Wardrobe(Scene& scene);

// A nightstand 45 cm wide along X, 38 cm deep and 58 cm tall, its drawer toward +Z, standing on the floor.
Object Nightstand(Scene& scene);

// A wooden rocking chair 60 cm wide along X and 1.05 m tall, facing +Z, its rockers along Z, on the floor.
Object RockingChair(Scene& scene);

// An oval coffee table 1.2 m long along X, 60 cm wide and 42 cm tall with a glass shelf, standing on the floor.
Object CoffeeTable(Scene& scene);

// A floor lamp 1.6 m tall with a fabric drum shade 46 cm across over a glowing bulb, standing on the floor.
Object FloorLamp(Scene& scene);

// A lit wax candle in a brass holder, 21 cm tall to the tip of its flame, standing on the floor.
Object Candle(Scene& scene);

// A stack of four hardback books about 24 x 17 cm and 16 cm tall, their spines toward -X, on the floor.
Object BookStack(Scene& scene);

// A desk globe 45 cm tall on a wooden stand, tilted 23.5 degrees in a brass meridian, standing on the floor.
Object Globe(Scene& scene);

// A wooden mantel clock 30 cm wide and 32 cm tall showing ten past ten, its face toward +Z, standing on the
// floor.
Object MantelClock(Scene& scene);

// A blue glazed vase of five pink flowers on curved stems, 52 cm tall to the highest bloom, standing on the
// floor.
Object FlowerVase(Scene& scene);

// A spider plant in a terracotta pot 24 cm across and 22 cm tall, its leaves arching out to about 70 cm
// across, standing on the floor.
Object PottedPlant(Scene& scene);

// An acoustic guitar 1.1 m long lying on its back on the floor, its body at +Z and its neck toward -Z.
Object Guitar(Scene& scene);

// An aluminium step ladder 1.2 m tall and 50 cm wide along X, opened into an A, its steps toward +Z, standing
// on the floor.
Object StepLadder(Scene& scene);

// An open red umbrella 95 cm across, resting on its crook handle on the floor, its tip 1.03 m up.
Object Umbrella(Scene& scene);

// A lit hurricane lantern 30 cm tall to its handle, a red tank under a glass globe, standing on the floor.
Object HurricaneLantern(Scene& scene);

// A broadleaf tree about 6 m tall with a lumpy crown 5 m across, standing on the floor.
Object OakTree(Scene& scene);

// A pine 6.5 m tall with five tiers of boughs, 3 m across the lowest, standing on the floor.
Object PineTree(Scene& scene);

// A weathered boulder about 1.2 m long along X and 70 cm tall, mossy on top, resting on the floor.
Object Rock(Scene& scene);

// A white picket fence section 2.4 m long along X and 1.1 m tall to its posts, its pickets toward +Z,
// standing on the floor.
Object PicketFence(Scene& scene);

// A rural mailbox on a wooden post 1.3 m tall, its door toward +Z and its red flag up, standing on the floor.
Object Mailbox(Scene& scene);

// An orange traffic cone 70 cm tall with two white bands, on a black base 38 cm square, on the floor.
Object TrafficCone(Scene& scene);

// A wooden picnic table 1.8 m long along X with a bench on each side, 1.5 m across in all, standing on the
// floor.
Object PicnicTable(Scene& scene);

// A birdhouse on a pole 1.75 m tall, its entrance toward +Z, standing on the floor.
Object Birdhouse(Scene& scene);

// A campfire burning in a ring of stones 1 m across: leaning logs, glowing embers and flames, on the floor.
Object Campfire(Scene& scene);

// A red fire hydrant 80 cm tall, its pumper nozzle toward +Z, standing on the floor.
Object FireHydrant(Scene& scene);

// An open laptop 32 cm wide along X, its screen glowing and tilted back at the -Z edge, on the floor.
Object Laptop(Scene& scene);

// An articulated desk lamp 45 cm tall, its shade reaching out toward +X over a glowing bulb, standing on the
// floor.
Object DeskLamp(Scene& scene);

// A swivel office chair 1.05 m tall on five castors, facing +Z, standing on the floor.
Object OfficeChair(Scene& scene);

// A computer monitor 61 cm wide along X and 46 cm tall on its stand, its glowing screen toward +Z, standing on
// the floor.
Object Monitor(Scene& scene);

// A computer keyboard 44 cm wide along X with its cable, the space bar toward +Z, lying on the floor.
Object Keyboard(Scene& scene);

// Over-ear headphones 19 cm tall standing on their ear cups on the floor, the headband arching along X.
Object Headphones(Scene& scene);

// A smartphone 7.2 x 15 cm lying face up on the floor, its screen glowing, its length along Z.
Object Smartphone(Scene& scene);

// A grey steel filing cabinet of four drawers, 47 cm wide, 62 cm deep and 1.32 m tall, its drawers toward +Z,
// standing on the floor.
Object FilingCabinet(Scene& scene);

// A wire mesh wastebasket 28 cm across and 32 cm tall with a crumpled ball of paper in it, on the floor.
Object Wastebasket(Scene& scene);

// A perforated steel pencil cup 8 cm across holding four yellow pencils, standing on the floor.
Object PencilCup(Scene& scene);

// An orange basketball 24 cm across with black seams, resting on the floor.
Object Basketball(Scene& scene);

// A hexagonal dumbbell 30 cm long along X, lying on the floor on two faces of its rubber heads.
Object Dumbbell(Scene& scene);

// A skateboard 80 cm long along X with kicktails, standing on its four wheels on the floor.
Object Skateboard(Scene& scene);

// A bicycle 1.7 m long along X, its front wheel at +X, about 1 m tall to its handlebar, standing upright on
// the floor.
Object Bicycle(Scene& scene);

// A boxwood chess pawn 6.5 cm tall, standing on the floor.
Object ChessPawn(Scene& scene);

// A boxwood chess king 10 cm tall with a cross on its crown, standing on the floor.
Object ChessKing(Scene& scene);

// A yellow rubber duck 11 cm long, facing +X, sitting on the floor.
Object RubberDuck(Scene& scene);

// A strung tennis racket 68 cm long lying flat on the floor, its head toward +X.
Object TennisRacket(Scene& scene);

// A red snare drum 36 cm across and 16 cm tall with chrome hoops, two drumsticks across its head, standing on
// the floor.
Object SnareDrum(Scene& scene);

// A brown teddy bear 30 cm tall sitting on the floor, facing +Z.
Object TeddyBear(Scene& scene);

// A white clawfoot bathtub 1.5 m long along X and 75 cm tall at its rim, on four brass feet, standing on the
// floor.
Object Bathtub(Scene& scene);

// A pedestal sink 55 cm wide along X and 85 cm tall with a chrome tap, its front toward +Z, standing on the
// floor.
Object PedestalSink(Scene& scene);

// A toilet 40 cm wide and 78 cm tall to its cistern, its seat down and lid up, facing +Z, standing on the floor.
Object Toilet(Scene& scene);

// A standing cheval mirror 62 cm wide and 1.4 m tall, an oval frame on pivots, facing +Z, on the floor.
Object ChevalMirror(Scene& scene);

// A chrome towel stand 60 cm wide along X and 85 cm tall with two towels folded over its bars, on the floor.
Object TowelStand(Scene& scene);

// A ceramic cup 7 cm across with two toothbrushes and a tube of toothpaste in it, standing on the floor.
Object ToothbrushCup(Scene& scene);

// A glass soap dispenser 8 cm across and 18 cm tall, full of green soap, its spout toward +X, on the floor.
Object SoapDispenser(Scene& scene);

// A wicker laundry basket 45 cm across and 50 cm tall, its domed lid ajar, standing on the floor.
Object LaundryBasket(Scene& scene);

// A sink plunger 60 cm tall with a red rubber cup and a wooden handle, standing on the floor.
Object Plunger(Scene& scene);

// A glass bathroom scale 30 cm square and 2.5 cm tall, its glowing display toward +Z, on the floor.
Object BathroomScale(Scene& scene);

// A slatted wooden crate 50 cm long along X and 30 cm tall, heaped with red apples, standing on the floor.
Object AppleCrate(Scene& scene);

// A green cabbage 24 cm across with loose outer leaves, sitting on the floor.
Object Cabbage(Scene& scene);

// A haystack 2.6 m across and 2.4 m tall with a pitchfork stuck in it, standing on the floor.
Object Haystack(Scene& scene);

// A white box beehive of three boxes on a stand, 1.05 m tall to its roof, its entrance toward +Z, standing on
// the floor.
Object Beehive(Scene& scene);

// A pile of firewood 1.2 m long along X in three rows, the log ends toward Z, lying on the floor.
Object LogPile(Scene& scene);

// A patch of cobblestones 2 m square set in a bed of earth, their tops 6 cm above the floor.
Object CobblestonePatch(Scene& scene);

// A raised wooden flower bed 1.6 m long along X and 60 cm wide, planted with sixty red tulips, on the floor.
Object FlowerBed(Scene& scene);

// A scarecrow 1.9 m tall with its arms out along X, facing +Z, its post standing on the floor.
Object Scarecrow(Scene& scene);

// A green wheelbarrow 1.45 m long along X, its wheel at +X, standing on its wheel and legs on the floor.
Object Wheelbarrow(Scene& scene);

// A steel milk churn 32 cm across and 70 cm tall to its lid, standing on the floor.
Object MilkChurn(Scene& scene);

// A white fridge-freezer 70 cm wide, 70 cm deep and 1.8 m tall, its doors toward +Z, standing on the floor.
Object Refrigerator(Scene& scene);

// A gas cooker 60 cm square and 90 cm tall with four burners and an oven, its door toward +Z, on the floor.
Object Stove(Scene& scene);

// A microwave oven 50 cm wide and 29 cm tall with a glowing display, its door toward +Z, on the floor.
Object Microwave(Scene& scene);

// A chrome two-slice toaster 28 cm long along X with two slices of toast in it, standing on the floor.
Object Toaster(Scene& scene);

// A countertop blender 42 cm tall, its glass jug half full of smoothie, its handle toward +X, on the floor.
Object Blender(Scene& scene);

// A drip coffee maker 36 cm tall with a glass jug of coffee on its hot plate, the jug toward +Z, on the floor.
Object CoffeeMaker(Scene& scene);

// A porcelain teapot 26 cm from spout to handle along X and 17 cm tall, a blue band round it, on the floor.
Object Teapot(Scene& scene);

// A wooden spice rack 42 cm wide and 34 cm tall with two shelves of glass spice jars, facing +Z, on the floor.
Object SpiceRack(Scene& scene);

// A glass jar of honey 13 cm tall, a cloth tied over its mouth and a dipper leaning on it, on the floor.
Object HoneyJar(Scene& scene);

// A floury loaf of crusty bread 28 cm long along X on a small wooden board, lying on the floor.
Object BreadLoaf(Scene& scene);

// A green first aid case 30 cm wide and 24 cm tall to its handle, a white cross on its front toward +Z, on the
// floor.
Object FirstAidKit(Scene& scene);

// A yellow diamond warning sign 2.4 m tall on its post, its face toward +Z, standing on the floor.
Object WarningSign(Scene& scene);

// An open heart-shaped box of chocolates 26 cm across, its bowed lid lying beside it at +X, on the floor.
Object ChocolateBox(Scene& scene);

// A glowing crescent moon night light 30 cm tall on a wooden base, facing +Z, standing on the floor.
Object MoonLamp(Scene& scene);

// A gold trophy cup 34 cm tall on a black stepped base, its handles along X, standing on the floor.
Object Trophy(Scene& scene);

// A wooden hourglass 26 cm tall, its sand half run through, standing on the floor.
Object Hourglass(Scene& scene);

// An iron ship's anchor 1.2 m tall standing upright on its crown, its arms along X, on the floor.
Object Anchor(Scene& scene);

// A brass padlock 8 cm tall with a steel shackle, its keyhole toward +Z, standing on the floor.
Object Padlock(Scene& scene);

// An old iron skeleton key 11 cm long lying flat on the floor along X, its bow at -X.
Object OldKey(Scene& scene);

// A wooden treasure chest bound in iron, 70 cm long along X and 57 cm tall, gold coins spilling from under
// its lid at the front (+Z), standing on the floor.
Object TreasureChest(Scene& scene);

// A wooden rowboat 3 m long along X with two oars laid in it, resting on its keel on the floor.
Object Rowboat(Scene& scene);

// A green canoe 4.8 m long along X with a paddle in it, resting on the floor.
Object Canoe(Scene& scene);

// A sailing dinghy 4 m long along X, its bow at +X, its mast 5.6 m up, resting upright on its keel on the
// floor.
Object Sailboat(Scene& scene);

// A hot air balloon 15 m across and 22 m tall, red and yellow, its basket resting on the floor, its burner lit.
Object HotAirBalloon(Scene& scene);

// A wire shopping cart 90 cm long along X and 1 m tall to its red handle at -X, on four castors on the floor.
Object ShoppingCart(Scene& scene);

// A kick scooter 80 cm long along X and 85 cm tall to its handlebar, its front at +X, standing on the floor.
Object KickScooter(Scene& scene);

// A white and red toy rocket 60 cm tall, a short flame under it, standing on its three fins on the floor.
Object ToyRocket(Scene& scene);

// A blue four-door car 4.5 m long along X, its front at +X, 1.45 m tall, standing on its wheels on the floor.
Object Sedan(Scene& scene);

// A wire coat hanger 42 cm wide along X, lying flat on the floor, its hook toward +Z.
Object CoatHanger(Scene& scene);

// A bentwood coat stand 1.8 m tall on four curved feet, a hat and a scarf hung on it, standing on the floor.
Object CoatRack(Scene& scene);

// A wooden studio easel 1.75 m tall holding a painted landscape canvas facing +Z, standing on the floor.
Object Easel(Scene& scene);

// A black wire music stand 1.2 m tall with sheet music on its tilted desk, facing +Z, standing on the floor.
Object MusicStand(Scene& scene);

// A domed brass birdcage 35 cm across and 55 cm tall with a yellow bird on its perch, standing on the floor.
Object Birdcage(Scene& scene);

// A green metal bistro chair 45 cm wide and 85 cm tall, facing +Z, standing on the floor.
Object BistroChair(Scene& scene);

// A desk fan 45 cm tall in a wire guard, its blades facing +Z, standing on the floor.
Object DeskFan(Scene& scene);

// An ironing board 1.3 m long along X and 85 cm tall, a steam iron standing on its rest, on the floor.
Object IroningBoard(Scene& scene);

// A rolling clothes rail 1.2 m long along X and 1.6 m tall with five shirts hanging on it, on the floor.
Object ClothesRack(Scene& scene);

// A wedge of watermelon 30 cm across its rind, lying flat on the floor, its point toward -Z.
Object WatermelonSlice(Scene& scene);

// A lemon 9 cm long along X, lying on the floor.
Object Lemon(Scene& scene);

// A strawberry 4.5 cm long lying on its side on the floor, its point toward +X.
Object Strawberry(Scene& scene);

// A bunch of purple grapes 17 cm long lying on its side on the floor, its stem toward -X.
Object Grapes(Scene& scene);

// A pineapple 32 cm tall to the tips of its crown, standing on the floor.
Object Pineapple(Scene& scene);

// An orange 8 cm across with a leaf at its stem, resting on the floor.
Object Orange(Scene& scene);

// A pepperoni pizza 32 cm across with one slice taken, lying on the floor.
Object Pizza(Scene& scene);

// A donut 10 cm across with pink icing and sprinkles, resting on the floor.
Object Donut(Scene& scene);

// A cupcake 10 cm tall in a pleated paper case, a swirl of frosting and a cherry on top, on the floor.
Object Cupcake(Scene& scene);

// An ice cream cone of two scoops, 20 cm tall, standing in a little wire holder on the floor.
Object IceCreamCone(Scene& scene);

// A black upright piano 1.5 m wide and 1.25 m tall, its keys toward +Z, its bench in front, on the floor.
Object UprightPiano(Scene& scene);

// A violin 60 cm long lying on its back on the floor, its scroll toward -Z, its bow beside it at +X.
Object Violin(Scene& scene);

// A brass trumpet 48 cm long along X, its bell toward +X, lying on its side on the floor.
Object Trumpet(Scene& scene);

// A toy xylophone of eight colored bars 50 cm long along X, two mallets on it, resting on the floor.
Object Xylophone(Scene& scene);

// A wooden floor harp 1.7 m tall with gold strings in the XY plane, standing on the floor.
Object Harp(Scene& scene);

// A tambourine 25 cm across with brass jingles, lying flat on the floor, its head up.
Object Tambourine(Scene& scene);

// A pair of painted maracas 25 cm long, one red and one green, lying crossed on the floor.
Object Maracas(Scene& scene);

// A pyramid metronome 22 cm tall, its face toward +Z, its pendulum swinging with the time Param, on the floor.
Object Metronome(Scene& scene);

// A canvas ridge tent 2.2 m long along Z and 1.2 m tall, its door open toward +Z, pitched on the floor.
Object Tent(Scene& scene);

// A hiking backpack 50 cm tall with a sleeping mat strapped under it, its pocket toward +Z, on the floor.
Object Backpack(Scene& scene);

// A blue picnic cooler 55 cm long along X and 40 cm tall to its handle, standing on the floor.
Object Cooler(Scene& scene);

// A folding camp chair 60 cm wide and 90 cm tall with a cup holder, facing +Z, standing on the floor.
Object CampChair(Scene& scene);

// A stone bird bath 60 cm across and 75 cm tall with water in it and a bird on its rim, standing on the floor.
Object BirdBath(Scene& scene);

// A garden gnome 45 cm tall in a red pointed hat, facing +Z, standing on the floor.
Object GardenGnome(Scene& scene);

// A garden sundial 1 m tall on a stone pedestal, its gnomon pointing toward +Z, standing on the floor.
Object Sundial(Scene& scene);

// A round stone well 1.6 m across and 2.6 m tall under a shingle roof, its crank on +X, on the floor.
Object StoneWell(Scene& scene);

// A wooden fingerpost 2.3 m tall with three arrow boards pointing different ways, standing on the floor.
Object Signpost(Scene& scene);

// A wooden dog kennel 1 m long and 85 cm tall, its arched door toward +Z, a food bowl in front, on the floor.
Object Kennel(Scene& scene);

// A wooden workbench 1.8 m long along X and 90 cm tall with a shelf and a pegboard of tools, its front
// toward +Z, standing on the floor.
Object Workbench(Scene& scene);

// A blue bench vise 30 cm long along X, its jaws toward +X, standing on its swivel base on the floor.
Object BenchVise(Scene& scene);

// A blacksmith's anvil 60 cm long along X on a wooden stump, 80 cm tall in all, its horn toward +X, on the
// floor.
Object Anvil(Scene& scene);

// A red steel oil drum 58 cm across and 88 cm tall with a white band, standing on the floor.
Object OilDrum(Scene& scene);

// A green gas cylinder 22 cm across and 1.15 m tall with a brass valve, standing on the floor.
Object GasCylinder(Scene& scene);

// A wooden shipping pallet 1.2 m long along X, 80 cm wide and 14 cm tall, lying on the floor.
Object Pallet(Scene& scene);

// A red and white road works barrier 1.5 m long and 1 m tall with an amber lamp, facing +Z, on the floor.
Object RoadBarrier(Scene& scene);

// A wooden ladder 3 m long and 45 cm wide lying on its side on the floor, along Z.
Object Ladder(Scene& scene);

// A pair of sawhorses 1 m long and 75 cm tall, 80 cm apart along Z, a plank across them, on the floor.
Object Sawhorse(Scene& scene);

// A coil of thick rope 50 cm across lying on the floor, its loose end trailing toward +X.
Object RopeCoil(Scene& scene);

// An upholstered wing armchair 85 cm wide and 95 cm tall, facing +Z, standing on the floor.
Object Armchair(Scene& scene);

// A table lamp 55 cm tall with a ceramic base and a pleated shade over a glowing bulb, on the floor.
Object TableLamp(Scene& scene);

// A gilt-framed seascape 60 cm wide leaning back on its stand, facing +Z, standing on the floor.
Object PictureFrame(Scene& scene);

// A brick fireplace 1.6 m wide and 1.25 m tall with a fire burning and two candles on its mantel, its
// opening toward +Z, standing on the floor.
Object Fireplace(Scene& scene);

// A red patterned rug 2 m long along X and 1.4 m wide with fringed ends, lying on the floor.
Object Rug(Scene& scene);

// A square cushion 45 cm across with piping and a button, lying on the floor.
Object Cushion(Scene& scene);

// A pair of folded curtains 2.2 m tall tied back on a brass pole, in a free-standing frame on the floor.
Object Curtains(Scene& scene);

// A ceiling fan 1.2 m across its blades on a floor stand, its blades 2 m up, turning with the time Param.
Object CeilingFan(Scene& scene);

// A monstera plant 1.1 m tall in a white pot, its split leaves spreading 90 cm across, on the floor.
Object Monstera(Scene& scene);

// A round side table 50 cm across and 55 cm tall with a book and a mug on it, standing on the floor.
Object SideTable(Scene& scene);

// A white wooden baby crib 1.3 m long along X and 1 m tall with a mattress and a blanket, on the floor.
Object Crib(Scene& scene);

// A wooden rocking horse 1.1 m long along X and 85 cm tall, facing +X, on its rockers on the floor.
Object RockingHorse(Scene& scene);

// A pile of seven painted wooden toy blocks 6 cm across with raised symbols, standing on the floor.
Object ToyBlocks(Scene& scene);

// A stacking ring toy 25 cm tall with six rings of shrinking size, standing on the floor.
Object StackingRings(Scene& scene);

// An open box of eight crayons 9 cm wide and 12 cm tall, one crayon lying in front, on the floor.
Object CrayonBox(Scene& scene);

// A wooden spinning top 10 cm tall standing on its point on the floor, spinning with the time Param.
Object SpinningTop(Scene& scene);

// A wooden toy train 60 cm long along X, its engine at +X pulling two wagons, standing on the floor.
Object ToyTrain(Scene& scene);

// A child's abacus 30 cm wide and 30 cm tall with ten rows of colored beads, facing +Z, on the floor.
Object Abacus(Scene& scene);

// A longsword 1 m long lying flat on the floor along X, its point toward +X.
Object Sword(Scene& scene);

// A round shield 70 cm across painted red and cream in quarters, lying face up on the floor.
Object RoundShield(Scene& scene);

// A round glass potion flask 20 cm tall, full of a glowing green brew, stoppered, standing on the floor.
Object PotionBottle(Scene& scene);

// A parchment scroll 30 cm wide along X, half unrolled toward +Z, with a wax seal, lying on the floor.
Object Scroll(Scene& scene);

// An iron cauldron 60 cm across on three legs over a small fire, a glowing green brew bubbling in it, on the
// floor.
Object Cauldron(Scene& scene);

// A gilded throne 1.9 m tall with a red velvet cushion on a stone dais, facing +Z, standing on the floor.
Object Throne(Scene& scene);

// A cluster of glowing violet crystals 55 cm tall growing out of a rock on the floor.
Object CrystalCluster(Scene& scene);

// A brass candelabra of five lit candles, 55 cm tall to the flames, its arms along X, standing on the floor.
Object Candelabra(Scene& scene);

// A thick leather spellbook lying open on the floor, glowing runes on its pages, its spine along Z.
Object Spellbook(Scene& scene);

// A longbow 1.4 m long lying on the floor along X, and a leather quiver of five arrows beside it toward +Z.
Object BowQuiver(Scene& scene);

// A red and white striped beach umbrella 1.8 m across and 2.2 m tall in a mound of sand on the floor.
Object BeachUmbrella(Scene& scene);

// An inflatable beach ball 40 cm across in red, yellow and blue gores, resting on the floor.
Object BeachBall(Scene& scene);

// A sandcastle 60 cm across and 40 cm tall with four towers, a keep, a flag and a moat, on the floor.
Object Sandcastle(Scene& scene);

// A red and white ring lifebuoy 75 cm across with a grab rope, lying on the floor.
Object Lifebuoy(Scene& scene);

// A spiral seashell 12 cm long lying on its side on the floor, its opening toward +X.
Object Seashell(Scene& scene);

// An orange starfish 20 cm across lying on the floor.
Object Starfish(Scene& scene);

// A white surfboard 2.1 m long along X with a stripe and three fins, its nose toward +X, on the floor.
Object Surfboard(Scene& scene);

// A folding wooden deck chair 60 cm wide and 95 cm tall with a striped canvas sling, facing +Z, on the floor.
Object DeckChair(Scene& scene);

// A child's yellow sand pail 18 cm across with a red spade in it, standing on the floor.
Object SandPail(Scene& scene);

// A red and white lighthouse 14 m tall on a rocky base, its lamp glowing, standing on the floor.
Object Lighthouse(Scene& scene);

// An ear of corn 22 cm long with its husk peeled back, lying on the floor along X.
Object CornCob(Scene& scene);

// A head of broccoli 15 cm tall standing on its stem on the floor.
Object Broccoli(Scene& scene);

// A bulb of garlic 6 cm across with one loose clove beside it, on the floor.
Object Garlic(Scene& scene);

// A red bell pepper 9 cm across and 11 cm tall to its stem, standing on the floor.
Object BellPepper(Scene& scene);

// A cucumber 24 cm long lying on the floor along X, two slices cut from it beside it.
Object Cucumber(Scene& scene);

// A bunch of three radishes with their leaves, tied with string, lying on the floor along X.
Object Radish(Scene& scene);

// An open pea pod 10 cm long with six peas in it, lying on the floor along X.
Object PeaPod(Scene& scene);

// An avocado cut in half, one half with its stone cut side up and the other skin side up, on the floor.
Object Avocado(Scene& scene);

// A pair of dark red cherries joined at their stems with a leaf, lying on the floor.
Object Cherries(Scene& scene);

// A whole hairy coconut 12 cm across and the half shell of another showing its flesh, on the floor.
Object Coconut(Scene& scene);

// A panelled blue front door 1 m wide and 2.2 m tall in its frame with a step, its face toward +Z, on the floor.
Object Door(Scene& scene);

// A sash window in a section of plastered wall 1.8 m wide and 2.6 m tall, a flower box under it, facing +Z,
// standing on the floor.
Object Window(Scene& scene);

// A wooden flight of twelve stairs 1 m wide rising 2.4 m toward -Z with a banister on +X, on the floor.
Object Staircase(Scene& scene);

// A black iron spiral staircase 1.6 m across and 3 m tall to its landing, standing on the floor.
Object SpiralStaircase(Scene& scene);

// A stone archway 3 m wide along X and 3.6 m tall, 60 cm deep, standing on the floor.
Object StoneArch(Scene& scene);

// A brick chimney stack 80 cm square and 2 m tall to its two clay pots, standing on the floor.
Object BrickChimney(Scene& scene);

// A wrought iron garden gate 1.2 m wide and 1.6 m tall between two stone posts, standing on the floor.
Object GardenGate(Scene& scene);

// A stone balcony 2 m wide jutting 80 cm toward +Z from a section of wall, its floor 2.5 m up, on the floor.
Object Balcony(Scene& scene);

// A black cast-iron street bollard 1 m tall with a reflective band, standing on the floor.
Object Bollard(Scene& scene);

// A stylized ginger cat sitting 30 cm tall to its ears, facing +Z, its tail round its paws, on the floor.
Object Cat(Scene& scene);

// A stylized brown dog standing on all fours, 50 cm long with its head toward +X, a red collar, on the floor.
Object Dog(Scene& scene);

// An empty round glass fishbowl 26 cm across, standing on the floor; goldfish holds its contents.
Object Fishbowl(Scene& scene);

// The contents of a fishbowl: gravel, weed and a goldfish; place it at the fishbowl's origin.
Object Goldfish(Scene& scene);

// A tablet 25 cm wide propped on a folding stand, its screen toward +Z, on the floor.
Object Tablet(Scene& scene);

// A dark grey game controller 16 cm wide lying on the floor, buttons up, its triggers toward -Z.
Object GameController(Scene& scene);

// A flat television with a 1.2 m screen on a low wooden media console, its screen toward +Z, on the floor.
Object Television(Scene& scene);

// A wooden tabletop valve radio 40 cm wide with an arched top, its front toward +Z, on the floor.
Object RetroRadio(Scene& scene);

// A black mirrorless camera 13 cm wide with its lens toward +Z, on the floor.
Object Camera(Scene& scene);

// A black television remote 18 cm long lying on the floor along Z, its buttons up.
Object RemoteControl(Scene& scene);

// A wooden bookshelf loudspeaker 33 cm tall with its drivers toward +Z, on the floor.
Object Speaker(Scene& scene);

// A white power strip of four sockets 30 cm long lying on the floor along X, its cord trailing to -X.
Object PowerStrip(Scene& scene);

// A wooden rolling pin 45 cm long with turned handles, lying on the floor along X.
Object RollingPin(Scene& scene);

// A steel balloon whisk 30 cm long lying on the floor along X, its wires toward +X.
Object Whisk(Scene& scene);

// A steel soup ladle 32 cm long lying on the floor, its handle toward -X.
Object Ladle(Scene& scene);

// A four-sided steel box grater 23 cm tall with a black handle, standing on the floor.
Object BoxGrater(Scene& scene);

// A turned wooden pepper mill 22 cm tall and a salt shaker beside it, on the floor.
Object PepperMill(Scene& scene);

// A white china teacup on its saucer with tea in it and a gold rim, on the floor.
Object Teacup(Scene& scene);

// An open cardboard carton of six cups with four brown eggs in it, its lid open toward -Z, on the floor.
Object EggCarton(Scene& scene);

// A blue ceramic mixing bowl 28 cm across with batter and a wooden spoon in it, on the floor.
Object MixingBowl(Scene& scene);

// A garden rake 1.6 m long with a steel head of twelve tines, lying on the floor along X.
Object Rake(Scene& scene);

// A three-tined hay pitchfork 1.5 m tall standing upright on its tines on the floor.
Object Pitchfork(Scene& scene);

// A draw hoe 1.5 m long lying on the floor along X, its blade at +X.
Object Hoe(Scene& scene);

// A green garden hose reel 50 cm tall on its stand, a length of hose trailing to a nozzle, on the floor.
Object HoseReel(Scene& scene);

// A red petrol push lawn mower 55 cm wide with a grass bag, its handle rising toward -Z, on the floor.
Object LawnMower(Scene& scene);

// A pair of steel pruning shears with red grips, 21 cm long, lying on the floor along X.
Object PruningShears(Scene& scene);

// A cluster of terracotta flower pots, three stacked, one on its side and one with a seedling, on the floor.
Object TerracottaPots(Scene& scene);

// A black desk stapler 17 cm long lying closed on the floor along X.
Object Stapler(Scene& scene);

// A black weighted tape dispenser 15 cm long with a roll of clear tape, on the floor.
Object TapeDispenser(Scene& scene);

// A pair of office scissors 21 cm long with blue grips, lying open on the floor, blades toward +X.
Object Scissors(Scene& scene);

// A red spiral-bound notebook 21 by 15 cm lying closed on the floor with a pencil on it.
Object SpiralNotebook(Scene& scene);

// A grey desk calculator 16 cm long lying on the floor, its display toward -Z.
Object Calculator(Scene& scene);

// A grey two-hole paper punch 13 cm wide standing on the floor, its paper slot toward +Z.
Object HolePunch(Scene& scene);

// A framed cork notice board 90 by 60 cm with pinned notes and a photo, on a section of wall on the floor.
Object CorkBoard(Scene& scene);

// A black and white soccer ball 22 cm across resting on the floor.
Object SoccerBall(Scene& scene);

// A wooden baseball bat 84 cm long with a taped handle, and a baseball, lying on the floor along X.
Object BaseballBat(Scene& scene);

// Three white bowling pins with red stripes, one toppled, and a bowling ball, on the floor.
Object BowlingPins(Scene& scene);

// An ice hockey stick 1.5 m long with a taped blade, and a puck, lying on the floor along X.
Object HockeyStick(Scene& scene);

// A red boxing glove 30 cm long lying on its side on the floor, its fist toward +X.
Object BoxingGlove(Scene& scene);

// A black cast-iron kettlebell 28 cm tall with a yellow weight band, on the floor.
Object Kettlebell(Scene& scene);

// A purple yoga mat 1.8 m long, partly unrolled along X on the floor, its roll strapped.
Object YogaMat(Scene& scene);

// A table-tennis paddle 26 cm long with red rubber and an orange ball, lying on the floor.
Object PingPongPaddle(Scene& scene);

// A red twin-bell wind-up alarm clock 16 cm tall, its face toward +Z, on the floor.
Object AlarmClock(Scene& scene);

// A pink hair dryer 25 cm long lying on its side on the floor, its nozzle toward +X.
Object HairDryer(Scene& scene);

// A faceted pink glass perfume bottle 12 cm tall with a gold pump and atomizer bulb, on the floor.
Object PerfumeBottle(Scene& scene);

// An open wooden jewelry box 22 cm wide with a mirror in its lid and a pearl necklace, on the floor.
Object JewelryBox(Scene& scene);

// A pair of fluffy pink slippers 27 cm long side by side on the floor, toes toward +Z.
Object Slippers(Scene& scene);

// An oval silver hand mirror 32 cm long lying face up on the floor, its handle toward -X.
Object HandMirror(Scene& scene);

// A tortoiseshell comb 18 cm long lying flat on the floor along X.
Object Comb(Scene& scene);

// A bus stop shelter 3 m wide and 2.5 m tall with a curved roof, glass back, bench and sign, on the floor.
Object BusStop(Scene& scene);

// A blue coin-operated newspaper box 1.1 m tall on its pedestal, its door toward +Z, on the floor.
Object NewspaperStand(Scene& scene);

// A grey coin parking meter 1.4 m tall on its post, its dial toward +Z, on the floor.
Object ParkingMeter(Scene& scene);

// A red public phone booth 1 m square and 2.4 m tall, open toward +Z, its phone on the back wall, on the floor.
Object PhoneBooth(Scene& scene);

// A black cast-iron fluted street litter bin 95 cm tall with a gold band, on the floor.
Object StreetBin(Scene& scene);

// A row of three steel hoop bike racks 2 m long along X, 85 cm tall, on the floor.
Object BikeRack(Scene& scene);

// A cast-iron manhole cover 70 cm across in its frame, set in a 1.2 m patch of paving on the floor.
Object ManholeCover(Scene& scene);

// A stylized grey rabbit crouching 30 cm long with its head toward +X, long ears up, on the floor.
Object Rabbit(Scene& scene);

// A garden snail 10 cm long crawling toward +X with its coiled shell, on the floor.
Object Snail(Scene& scene);

// A stylized green frog sitting 12 cm long facing +X, bulging eyes on top of its head, on the floor.
Object Frog(Scene& scene);

// A tortoise 30 cm long walking toward +X, its domed shell patterned with hexagonal scutes, on the floor.
Object Turtle(Scene& scene);

// A stylized brown owl 30 cm tall perched on a short branch lying on the floor, facing +Z.
Object Owl(Scene& scene);

// A human head and neck bust about 37 cm tall, standing on the floor and facing +Z, with hair unless the with-hair
// defconst is false; its Params brow-furrow and smile shape the brows and the mouth's corners.
Object Face(Scene& scene);

// A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with books. Origin on the floor at the center
// of its footprint; the back panel is on -X, so it stands against a wall facing +X. The seed picks the books'
// sizes, gaps and covers: 1, 2, 3 or 8, the seeds bookshelf/books.py wrote bookshelf.seal for; any other is 1's.
Object Bookshelf(Scene& scene, uint32_t seed);

// A concrete classical column: square base and capital, and a shaft with flutes grooves carved around it. Origin on
// the floor at its center; height includes base and capital.
Object FlutedColumn(Scene& scene, float radius, float height, uint32_t flutes = 16);

// A brick wall along Z with a doorway through its middle (arched: topped by a half cylinder). Origin on the floor
// at the center of the wall.
Object WallWithDoorway(Scene& scene, float length, float height, float thickness, float doorWidth, float doorHeight, bool arched = false);

// A wooden crate size wide, with plank seams grooved into its sides and top, its wood darkened by tint. Origin at
// its center.
Object Crate(Scene& scene, float size = 0.7f, float tint = 1.0f);

// A wooden barrel 0.9 m tall with three iron hoops, its wood darkened by tint. Origin on the floor at its center.
Object Barrel(Scene& scene, float tint = 1.0f);

// A bulb on a cord going straight up cordLength meters. Origin at the bulb's center.
constexpr float kHangingLampBulbRadius = 0.1f;
Object HangingLamp(Scene& scene, float cordLength, float3 bulb = kWarmBulb);

// A 2.6 m metal lamp post with the bulb at (0, kLampPostBulbHeight, 0). Origin on the floor.
constexpr float kLampPostBulbRadius = 0.12f;
constexpr float kLampPostBulbHeight = 2.55f;
Object LampPost(Scene& scene, float3 bulb = kWarmBulb);

// A metal bracket with a bulb, for a wall facing +X. Origin on the wall face; the bulb's center is at
// (kWallLightBulbOffset, 0, 0).
constexpr float kWallLightBulbRadius = 0.08f;
constexpr float kWallLightBulbOffset = 0.26f;
Object WallLight(Scene& scene, float3 bulb = kWarmBulb);

// A wooden torch in an iron bracket, for a wall facing +Z, 0.8 m tall, leaning out of the wall with a flame on top.
// Origin on the wall face; the flame's center is at kWallTorchFlame. Light it with a point light there. The flame
// crackles (wall_torch/sounds/torch_fire.ogg, heard within 18 m).
constexpr float3 kTorchFlame = {6.0f, 2.6f, 0.7f};
constexpr float3 kWallTorchFlame = {0, 0.43f, 0.3f};
constexpr float kWallTorchFlameRadius = 0.06f;
Object WallTorch(Scene& scene, float3 flame = kTorchFlame);

// A stone urn 0.75 m tall with a bush of flowers rising out of it, 1.25 m tall in all. Origin on the floor under
// its center.
Object Urn(Scene& scene);

// A yellow mid-engine sports car 4.8 m long, 2.15 m wide at the mirrors and 1.44 m tall at the rear wing, with an
// interior behind open windows. Origin on the ground under the middle of the car; the nose is on +Z, the driver on +X.
Object YellowSportsCar(Scene& scene);

// A knight in steel plate with brass trim and a blue tabard, 1.85 m tall and 0.72 m wide at the pauldrons. Origin on
// the floor between the feet; the knight faces +Z.
Object Knight(Scene& scene);

// The knight rigged, with the knight's materials: dynamic, each Bone of its shape bound to the Mixamo joint it
// follows. Give it a Rig of WalkingKnightRig() to move it; without one it stands as the knight. Origin and facing
// as the knight's.
Object WalkingKnight(Scene& scene);

// The walking knight's rig (walking_knight/Armature.glb), scaled to the knight. Its clips, by name (FindClip):
// idle, unarmed_idle, move (a run, its feet pushing back at about 4.5 m/s), light_attack, heavy_attack,
// ranged_attack, catalyst_attack and unarmed_attack. Throws std::runtime_error when the file cannot be read.
RigAsset WalkingKnightRig();

// A step of the walking knight in chainmail (walking_knight/sounds/step_<variant>.ogg, variant 0 to
// kWalkingKnightSteps - 1). Play it at a foot as it lands (Footfalls in core/Rig.h).
constexpr uint32_t kWalkingKnightSteps = 5;
Sound WalkingKnightStep(uint32_t variant);

// A wooden rack 2 m long with seven spears and two round shields painted paint, 2.4 m tall at the spear tips. Origin
// on the floor under its middle; its back is on -Z, so it stands against a wall facing +Z.
Object WeaponRack(Scene& scene, float3 paint = {0.55f, 0.1f, 0.08f});

// A banner on a pole 5.1 m tall: a cloth 1.1 x 2.3 m with a diamond emblem hanging from a crossbar 4.7 m up. Origin on
// the floor at the pole's foot; the cloth faces +Z.
Object Banner(Scene& scene, float3 cloth = {0.5f, 0.06f, 0.05f}, float3 emblem = {0.85f, 0.65f, 0.2f});

// An object of the library as the viewer (examples/viewer) shows it: a name for the command line, how to build it
// (with example arguments), where its origin stands (lift: some are built around their center) and how far away the
// camera orbits it, looking at a point look meters up.
struct LibraryEntry {
    const char* name;
    Object (*build)(Scene& scene);
    float lift;
    float distance;
    float look;
};

// Every object of the library, in Objects.cpp: a new object adds its entry there.
const std::vector<LibraryEntry>& Library();

}  // namespace Objects
