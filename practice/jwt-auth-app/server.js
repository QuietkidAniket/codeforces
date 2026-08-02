const express = require('express');
const jwt = require('jsonwebtoken');

const app = express();
app.use(express.json()); // Middleware to parse JSON bodies

// In a real application, this should be a long, random string stored in a .env file
const SECRET_KEY = 'my_super_secret_key_123';

// Mock database user
const mockUser = {
    id: 1,
    username: 'admin',
    password: 'password123'
};

// --- 1. Login Route (Generates the JWT) ---
app.post('/api/login', (req, res) => {
    const { username, password } = req.body;

    // Verify user credentials
    if (username === mockUser.username && password === mockUser.password) {
        // Create the payload (data to store in the token)
        const payload = {
            userId: mockUser.id,
            username: mockUser.username
        };

        // Sign the token with a 1-hour expiration
        const token = jwt.sign(payload, SECRET_KEY, { expiresIn: '1h' });

        res.json({
            message: 'Login successful',
            token: token
        });
    } else {
        res.status(401).json({ message: 'Invalid credentials' });
    }
});

// --- 2. Middleware to Verify JWT ---
const authenticateToken = (req, res, next) => {
    // Get the token from the Authorization header (Format: "Bearer <token>")
    const authHeader = req.headers['authorization'];
    const token = authHeader && authHeader.split(' ')[1];

    if (!token) {
        return res.status(401).json({ message: 'Access Denied: No Token Provided' });
    }

    // Verify the token
    jwt.verify(token, SECRET_KEY, (err, user) => {
        if (err) {
            return res.status(403).json({ message: 'Invalid or Expired Token' });
        }
        
        // Attach the decoded user payload to the request object
        req.user = user; 
        next(); // Proceed to the protected route
    });
};

// --- 3. Protected Route (Requires a valid JWT) ---
app.get('/api/protected-data', authenticateToken, (req, res) => {
    res.json({
        message: 'Welcome to the protected route!',
        user: req.user, // Shows the data decoded from the token
        secretData: 'This data is only visible to authenticated users.'
    });
});

// --- Start the Server ---
const PORT = 3000;
app.listen(PORT, () => {
    console.log(`Server running on http://localhost:${PORT}`);
});