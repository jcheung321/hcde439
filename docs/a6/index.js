const BAUD_RATE = 9600; // This should match the baud rate in your Arduino sketch

// range for joystick X-dir
const minJoyX = 0;
const maxJoyX = 1023;

// range for joystick Y-dir
const minJoyY = 0;
const maxJoyY = 1023;

// range for potentiometer
const minPot = 8;
const maxPot = 1023;

let port, connectBtn; // Declare global variables
let rS, gS, bS; // color values, Screen
let rL, gL, bL; // color values, LED
let slideR, slideG, slideB; // create slider

function setup() {
  setupSerial(); // Run our serial setup function (below)

  // Create a canvas that is the size of our browser window.
  // windowWidth and windowHeight are p5 variables
  createCanvas(windowWidth, windowHeight);

  // create sliders, position them, and style them
  slideR = createSlider(0, 255, 0, 1); // min, max, default, interval
  slideG = createSlider(0, 255, 0, 1);
  slideB = createSlider(0, 255, 0, 1);

  slideR.position(100,50);
  slideR.style('width', '255px');

  slideG.position(100,75);
  slideG.style('width', '255px');

  slideB.position(100,100);
  slideB.style('width', '255px');

  // label sliders
  textSize(16);
  text('Red: ', 25, 65);
  text('Green: ', 25, 90);
  text('Blue: ', 25, 115);
}

function draw() {
  const portIsOpen = checkPort(); // Check whether the port is open (see checkPort function below)
  if (!portIsOpen) return; // If the port is not open, exit the draw loop

  // ----------------------------------------------------------------------------------------------
  // from joystick and potentiometer
  let str = port.readUntil("\n"); // Read from the port until the newline
  if (str.length == 0) return; // If we didn't read anything, return.

  let arr = str.trim().split(","); // Trim whitespace and split on commas
  
  rS = Number(arr[0]); // joystick; convert to number
  rS = map(rS, minJoyX, maxJoyX, 0, 255); // map to color values 0-255
  
  gS = Number(arr[1]); // joystick
  gS = map(gS, minJoyY, maxJoyY, 0, 255);

  bS = Number(arr[2]); // potentiometer
  bS = map(bS, minPot, maxPot, 0, 255);

  // change the background based on the reading
  background(rS, gS, bS);

  // label sliders
  textSize(16);
  text('Red: ', 25, 65);
  text('Green: ', 25, 90);
  text('Blue: ', 25, 115);

  // ----------------------------------------------------------------------------------------------
  // onscreen slider 
  rL = slideR.value();
  gL = slideG.value();
  bL = slideB.value();

  // write to Arduino as int,int,int newline
  port.write(rL + "," + gL + "," + bL + "\n");
}

// Three helper functions for managing the serial connection.

function setupSerial() {
  port = createSerial();

  // Check to see if there are any ports we have used previously
  let usedPorts = usedSerialPorts();
  if (usedPorts.length > 0) {
    // If there are ports we've used, open the first one
    port.open(usedPorts[0], BAUD_RATE);
  }

  // create a connect button
  connectBtn = createButton("Connect to Arduino");
  connectBtn.position(5, 5); // Position the button in the top left of the screen.
  connectBtn.mouseClicked(onConnectButtonClicked); // When the button is clicked, run the onConnectButtonClicked function
}

function checkPort() {
  if (!port.opened()) {
    // If the port is not open, change button text
    connectBtn.html("Connect to Arduino");
    return false;
  } else {
    // Otherwise we are connected
    connectBtn.html("Disconnect");
    return true;
  }
}

function onConnectButtonClicked() {
  // When the connect button is clicked
  if (!port.opened()) {
    // If the port is not opened, we open it
    port.open(BAUD_RATE);
  } else {
    // Otherwise, we close it!
    port.close();
  }
}
