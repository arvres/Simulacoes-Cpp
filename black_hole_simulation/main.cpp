// Black Hole Simulation with Stars and Gravitational Lensing
// Uses OpenGL and GLFW for visual rendering
// Implements general relativity approximations for light bending

#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <algorithm>

// ============================================================
// CONFIGURATION
// ============================================================
const int SCR_WIDTH = 1200;
const int SCR_HEIGHT = 800;
const float G = 6.67430e-11;  // Gravitational constant (scaled for simulation)
const float SPEED_OF_LIGHT = 1.0f;  // Normalized for simulation
const float BLACK_HOLE_MASS = 100.0f;
const float DT = 0.016f;  // Time step (~60 FPS)

// ============================================================
// STAR STRUCTURE
// ============================================================
struct Star {
    float x, y, z;        // Position (normalized units)
    float vx, vy, vz;     // Velocity
    float brightness;     // How bright the star is (0.0 to 1.0)
    float size;           // Visual size multiplier
};

// ============================================================
// BLACK HOLE STRUCTURE
// ============================================================
struct BlackHole {
    float x, y, z;        // Position
    float mass;           // Mass (affects gravity well depth)
    float radius;         // Visual radius (event horizon approx)
    float spin;           // Spin parameter for frame-dragging effect
};

// ============================================================
// GLOBAL STATE
// ============================================================
std::vector<Star> stars;
BlackHole bh;
float cameraAngleX = 0.0f;
float cameraAngleY = 0.0f;
float cameraDistance = 5.0f;
bool showInfo = true;

// ============================================================
// INITIALIZE STARS
// ============================================================
void initStars(int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-15.0, 15.0);
    std::uniform_real_distribution<> disBright(0.3, 1.0);
    std::uniform_real_distribution<> disSize(0.05, 0.2);

    for (int i = 0; i < count; i++) {
        Star s;
        // Distribute stars in a sphere around the black hole using spherical coordinates
        float theta = dis(gen);  // azimuthal angle [0, 2π]
        float phi = dis(gen);    // polar angle [0, π]
        float r = std::abs(dis(gen)) * 3.0f + 2.0f;  // 2-5 units from center

        // Spherical to Cartesian conversion
        s.x = r * std::cos(theta) * std::sin(phi);
        s.y = r * std::sin(theta) * std::sin(phi);
        s.z = r * std::cos(phi);

        // Initial velocity - circular orbit around black hole
        float distanceFromCenter = std::sqrt(s.x*s.x + s.y*s.y + s.z*s.z);
        
        // Circular orbital velocity: v = sqrt(GM/r) (Newtonian approximation)
        float orbitSpeed = std::sqrt(BLACK_HOLE_MASS / distanceFromCenter);

        // Tangential velocity vector (perpendicular to radius vector in XY plane)
        // For circular orbit: v is perpendicular to position vector
        float angle = std::atan2(s.y, s.x) + M_PI_2;  // Add 90° for tangential direction
        s.vx = -std::sin(angle) * orbitSpeed * 0.6f;  // Reduced speed for stability
        s.vy = std::cos(angle) * orbitSpeed * 0.6f;
        s.vz = (dis(gen) - 0.5f) * 0.2f;  // Small vertical component

        s.brightness = disBright(gen);
        s.size = disSize(gen);

        stars.push_back(s);
    }
}

// ============================================================
// INITIALIZE BLACK HOLE
// ============================================================
void initBlackHole() {
    bh.x = 0.0f;
    bh.y = 0.0f;
    bh.z = 0.0f;
    bh.mass = BLACK_HOLE_MASS;
    bh.radius = 0.5f;
    bh.spin = 0.9f;  // High spin for interesting frame-dragging visuals
}

// ============================================================
// GRAVITY FORCE CALCULATION
// Newtonian gravity approximation for star motion
// ============================================================
void applyGravity(Star& s) {
    // Vector from star to black hole
    float dx = bh.x - s.x;
    float dy = bh.y - s.y;
    float dz = bh.z - s.z;

    float distanceSqr = dx*dx + dy*dy + dz*dz;
    float distance = std::sqrt(distanceSqr);

    // Avoid division by zero - minimum distance
    float minDistance = 0.1f;
    if (distance < minDistance) distance = minDistance;

    // Newton's law: acceleration a = G*M/r²
    // Using scaled G for visual effect
    float forceMag = G * bh.mass / distanceSqr;

    // Direction vector (from star toward black hole)
    float invDist = 1.0f / distance;
    s.vx += forceMag * dx * invDist * DT;
    s.vy += forceMag * dy * invDist * DT;
    s.vz += forceMag * dz * invDist * DT;
}

// ============================================================
// GRAVITATIONAL LENSING - bend light rays
// Simulates how light bends around a massive object
// Using a simplified approach based on Einstein's theory
// ============================================================
void applyGravitationalLensing(const Star& s, float& lensX, float& lensY) {
    // Vector from black hole to star
    float dx = s.x - bh.x;
    float dy = s.y - bh.y;
    float dz = s.z - bh.z;

    float distanceSqr = dx*dx + dy*dy + dz*dz;
    float distance = std::sqrt(distanceSqr);
    
    // Minimum distance for lensing effect (avoid singularity)
    float minDist = 0.5f;
    if (distance < minDist) distance = minDist;

    // Gravitational deflection angle
    // For light grazing a mass M: θ = 4GM/(c²r)
    // Normalized for our simulation: θ ≈ mass / distance
    // The factor 0.3 controls the visual strength of the lensing
    float deflectionAngle = bh.mass / distance * 0.3f;

    // Direction toward the black hole center
    float towardsX = -dx / distance;
    float towardsY = -dy / distance;

    // Apply the bending - displace the apparent position of the star
    // The bend is stronger when the star passes close to the black hole
    float bendMagnitude = deflectionAngle * 0.4f;

    // Calculate displaced position (apparent position due to lensing)
    lensX = s.x + towardsX * bendMagnitude * (minDist / distance);
    lensY = s.y + towardsY * bendMagnitude * (minDist / distance);
    // Note: We only displace X and Y for the 2D screen projection,
    // but the Z component also contributes to the 3D lensing effect
}

// ============================================================
// RENDER STAR
// Renders a star at its (possibly lensed) position
// ============================================================
void renderStar(const Star& s, bool useLensing, float lensX, float lensY) {
    // If using lensing, render at displaced position
    float renderX = useLensing ? lensX : s.x;
    float renderY = useLensing ? lensY : s.y;
    float renderZ = s.z;

    // Simple perspective projection
    // Objects farther away (positive Z) appear smaller
    float perspective = 1.0f / (1.0f + renderZ * 0.3f);
    float screenX = renderX * perspective * 400.0f + SCR_WIDTH / 2.0f;
    float screenY = -renderY * perspective * 400.0f + SCR_HEIGHT / 2.0f;  // Y inverted for screen coords

    // Size based on distance and brightness
    float size = s.size * perspective * 3.5f;

    // Color based on brightness (white to yellowish-white)
    float brightness = s.brightness;
    float r = brightness;
    float g = brightness * 0.95f;
    float b = brightness * 0.9f;

    // Draw as point
    glPointSize(size > 0.1f ? size : 0.1f);  // Minimum size
    glBegin(GL_POINTS);
    glColor3f(r, g, b);
    glVertex2f(screenX, screenY);
    glEnd();
}

// ============================================================
// RENDER BLACK HOLE
// Draws the event horizon and accretion disk
// ============================================================
void renderBlackHole() {
    int segments = 120;  // High resolution for smooth circle
    float hRadius = bh.radius * 35.0f;  // Scale for screen coords

    // Draw event horizon (black circle - the "point of no return")
    glColor3f(0.0f, 0.0f, 0.0f);  // Black
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(SCR_WIDTH / 2.0f, SCR_HEIGHT / 2.0f);  // Center point
    
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * float(i) / float(segments);
        float x = cos(angle) * hRadius;
        float y = sin(angle) * hRadius;
        glVertex2f(SCR_WIDTH / 2.0f + x, SCR_HEIGHT / 2.0f + y);
    }
    glEnd();

    // Draw accretion disk (bright ring around the black hole)
    // The disk appears bright due to heated material spiraling in
    glColor3f(1.0f, 0.7f, 0.2f);  // Warm orange-yellow
    
    // Create a donut/torus effect for the accretion disk
    float innerRadius = hRadius * 0.35f;   // Inner edge (shadow region)
    float outerRadius = hRadius * 0.7f;    // Outer edge
    
    // Draw inner circle (shadow/void)
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(SCR_WIDTH / 2.0f, SCR_HEIGHT / 2.0f);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * float(i) / float(segments);
        float x = cos(angle) * innerRadius;
        float y = sin(angle) * innerRadius;
        glVertex2f(SCR_WIDTH / 2.0f + x, SCR_HEIGHT / 2.0f + y);
    }
    glEnd();

    // Draw outer accretion disk as a ring
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * M_PI * float(i) / float(segments);
        
        // Inner edge of the disk strip
        float xInner = cos(angle) * innerRadius;
        float yInner = sin(angle) * innerRadius;
        // Outer edge of the disk strip
        float xOuter = cos(angle) * outerRadius;
        float yOuter = sin(angle) * outerRadius;
        
        glVertex2f(SCR_WIDTH / 2.0f + xInner, SCR_HEIGHT / 2.0f + yInner);
        glVertex2f(SCR_WIDTH / 2.0f + xOuter, SCR_HEIGHT / 2.0f + yOuter);
    }
    glEnd();

    // Add some "hot spots" on the accretion disk for visual interest
    glColor3f(1.0f, 0.9f, 0.5f);  // Brighter hot spots
    glBegin(GL_POINTS);
    for (int i = 0; i < 5; i++) {
        float spotAngle = (float)i * 2.0f * M_PI / 5.0f + glfwGetTime() * 0.5f;
        float spotR = innerRadius + (outerRadius - innerRadius) * 0.7f;
        float x = cos(spotAngle) * spotR;
        float y = sin(spotAngle) * spotR;
        // Size varies with time for animation
        float spotSize = 2.0f + 1.0f * std::sin(glfwGetTime() * 2.0f + i);
        glPointSize(spotSize);
        glVertex2f(SCR_WIDTH / 2.0f + x, SCR_HEIGHT / 2.0f + y);
    }
    glEnd();
}

// ============================================================
// RENDER INFO PANEL
// ============================================================
void renderInfo() {
    if (!showInfo) return;

    // Since we don't have a font rendering system set up,
    // we'll output info to console on key press
    // The info is displayed via the key callback
}

// ============================================================
// MAIN RENDER FUNCTION
// ============================================================
void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT);  // GL_DEPTH_BUFFER_BIT not needed for 2D orthographic

    // Set up simple orthographic projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-SCR_WIDTH / 2.0, SCR_WIDTH / 2.0, 
            -SCR_HEIGHT / 2.0, SCR_HEIGHT / 2.0, 
            -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Apply camera orbit control
    glRotatef(cameraAngleX, 0.0f, 1.0f, 0.0f);
    glRotatef(cameraAngleY, 1.0f, 0.0f, 0.0f);

    // Calculate lensing positions for all stars
    std::vector<std::pair<float, float>> lensPositions(stars.size());
    bool anyLensing = false;

    for (size_t i = 0; i < stars.size(); i++) {
        float lensX, lensY;
        applyGravitationalLensing(stars[i], lensX, lensY);
        lensPositions[i] = {lensX, lensY};

        // Check if star is in the lensing zone (near the black hole)
        float dx = lensX - SCR_WIDTH / 2.0f;
        float dy = lensY - SCR_HEIGHT / 2.0f;
        float distFromCenter = std::sqrt(dx*dx + dy*dy);
        if (distFromCenter < 350.0f) {  // Lens zone radius
            anyLensing = true;
        }
    }

    // Render black hole at center (always drawn first so stars are on top)
    renderBlackHole();

    // Render stars with optional gravitational lensing
    for (size_t i = 0; i < stars.size(); i++) {
        renderStar(stars[i], anyLensing, lensPositions[i].first, lensPositions[i].second);
    }

    // Render simple UI info
    if (showInfo) {
        glColor3f(1.0f, 1.0f, 1.0f);
        glRasterPos2f(-SCR_WIDTH / 2 + 20, SCR_HEIGHT / 2 - 20);
        // Simple text rendering - in a full app would use a font library
        // For now, just output to console
    }
}

// ============================================================
// UPDATE LOGIC
// ============================================================
void update(float deltaTime) {
    // Update star positions based on velocity
    for (auto& s : stars) {
        s.x += s.vx * deltaTime;
        s.y += s.vy * deltaTime;
        s.z += s.vz * deltaTime;

        // Apply gravitational force from black hole
        applyGravity(s);

        // Keep stars in reasonable bounds - prevent escape
        float distance = std::sqrt(s.x*s.x + s.y*s.y + s.z*s.z);
        if (distance > 20.0f) {
            // Slowly pull back toward center
            float scale = 20.0f / distance;
            s.x *= scale;
            s.y *= scale;
            s.z *= scale;
            // Energy loss to simulate dynamical friction
            s.vx *= 0.995f;
            s.vy *= 0.995f;
            s.vz *= 0.995f;
        }
    }

    // Black hole stays at center (could be made to move/merge later)
    // Could add frame-dragging effect based on spin
}

// ============================================================
// KEY CALLBACK
// ============================================================
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_W: 
                cameraAngleY += 2.0f; 
                break;
            case GLFW_KEY_S: 
                cameraAngleY -= 2.0f; 
                break;
            case GLFW_KEY_A: 
                cameraAngleX += 2.0f; 
                break;
            case GLFW_KEY_D: 
                cameraAngleX -= 2.0f; 
                break;
            case GLFW_KEY_UP: 
                cameraDistance -= 0.1f; 
                if (cameraDistance < 1.0f) cameraDistance = 1.0f;
                break;
            case GLFW_KEY_DOWN: 
                cameraDistance += 0.1f; 
                break;
            case GLFW_KEY_SPACE: 
                showInfo = !showInfo; 
                break;
            case GLFW_KEY_R: 
                // Reset simulation with new random stars
                stars.clear();
                initStars(200);
                break;
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
        }
    }
}

// ============================================================
// MAIN
// ============================================================
int main() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Create window with OpenGL context
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, 
                                          "Black Hole Simulation - Gravitational Lensing", 
                                          nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);

    // Initialize OpenGL state
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glClearColor(0.02f, 0.02f, 0.05f, 1.0f);  // Very dark almost-black background
    glEnable(GL_POINT_SMOOTH);
    glPointSize(2.0f);
    
    // Set up reasonable defaults
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-SCR_WIDTH / 2.0, SCR_WIDTH / 2.0, 
            -SCR_HEIGHT / 2.0, SCR_HEIGHT / 2.0, 
            -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Initialize simulation
    initBlackHole();
    initStars(300);  // 300 stars for a nice galaxy-like field

    // Main loop
    float previousFrame = 0.0f;
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - previousFrame;
        previousFrame = currentFrame;
        
        // Cap delta time to prevent large jumps
        if (deltaTime > 0.1f) deltaTime = 0.1f;
        
        // Update simulation physics
        update(deltaTime);

        // Render scene
        renderScene();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}